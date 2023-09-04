/*
 * Copyright (C) 2022 Alexandre Bailon <abailon@baylibre.com>
 *
 * This library is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Lesser General Public License as published by the
 * Free Software Foundation; version 2.1.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

#include <errno.h>
#include <stdarg.h>
#include <string.h>

#include <unistd.h>

#include <api/DefaultAPI.h>
#include <zlog.h>

#include <ha.h>
#include <apiClient.h>
#include <model/state.h>
#include <model/status.h>

/* TODO: move this to yaml */
static const char *domains[] = {
	"climate",
	"switch",
	"light",
	"sensor",
	"media_player",
	"binary_sensor",
	"sun",
	"zone",
	"scene",
	"update",
	"person",
	"input_boolean",
	NULL,
};

static int ha_init_logger(struct homeassistant *ha)
{
	int ret;

	/*
	 * Use stdout by default
	 * Note: During test, we call zlog_init more than once which fails.
	 *       In this situation, call zlog_reload.
	 */
	ret = zlog_init(NULL);
	if (ret && zlog_reload(NULL)) {
		printf("Failed to init zlog\n");
		return ret;
	}
	ha->zc = zlog_get_category("libha");
	if (!ha->zc) {
		printf("Failed to get category\n");
		zlog_fini();

		return -ENOENT;
	}

	/* Try to load a local conf file other wise fallback to system one */
	ret = zlog_reload("zlog_ha.conf");
	if (ret) {
		zlog_debug(ha->zc, "Failed to load zlog_ha.conf, trying /etc/zlog_ha.conf");
		ret = zlog_reload("/etc/zlog_ha.conf");
		if (ret)
			zlog_debug(ha->zc, "Failed to load /etc/zlog_ha.conf, using stdout output");
	}

	return 0;
}

struct homeassistant *ha_init(const char *url, int port, const char *token)
{
	struct homeassistant *ha;
	int url_len;
	char *url_port;
	int ret;

	if (!url || !port || !token)
		return NULL;

	url_len = strlen(url) + 6;
	url_port = malloc(url_len + 1);
	if (!url_port)
		return NULL;
	if (port && port != 80)
		snprintf(url_port, url_len, "%s:%d", url, port);
	else
		strcpy(url_port, url);

	ha = malloc(sizeof(*ha));
	if (!ha) {
		free(url_port);
		return NULL;
	}

	ha->client = apiClient_create_with_base_path(url_port, NULL);
	if (!ha->client) {
		free(url_port);
		free(ha);
		return NULL;
	}
	free(url_port);

	ha->client->token = strdup(token);
	if (!ha->client->token) {
		ha_exit(ha);
		return NULL;
	}

	ret = ha_init_logger(ha);
	if (ret) {
		ha_exit(ha);
		return NULL;
	}

	ha->loop = 1;

	if (ha_check(ha)) {
		zlog_error(ha->zc, "Failed to connect to homeassistant\n");
		ha_exit(ha);
		return NULL;
	}

	return ha;
}

static int ha_register_entity(struct homeassistant *ha, struct ha_callbacks *cb,
			      state_t *state)
{
	if (!cb || !cb->register_entity)
		return 0;

	if (!ha)
		return -EINVAL;

	return cb->register_entity(ha, state);
}

static int ha_update_entity(struct homeassistant *ha, struct ha_callbacks *cb,
			    state_t *state)
{
	if (!cb || !cb->register_entity)
		return 0;

	if (!ha)
		return -EINVAL;

	return cb->update_entity(ha, state);
}

static list_t *ha_get_states_update(struct homeassistant *ha,
				    list_t *old_states, struct ha_callbacks *cb)
{
	list_t *states;
	listEntry_t *entry, *old_entry;
	state_t *state, *old_state;

	states = ha_get_states(ha);

	list_ForEach(entry, states) {
		state = entry->data;
		list_ForEach(old_entry, old_states) {
			old_state = old_entry->data;
			if (strcmp(state->entity_id, old_state->entity_id) == 0) {
				zlog_debug(ha->zc, "Updating state of %s\n", state->entity_id);
				ha_update_entity(ha, cb, state);
				break;
			}
		}

		if (old_entry == NULL) {
			zlog_debug(ha->zc, "Adding a new entity: %s\n", state->entity_id);
			ha_register_entity(ha, cb, state);
		}
	}

	return states;
}

void ha_loop(struct homeassistant *ha, long delay, struct ha_callbacks *cb)
{
	list_t *states = NULL;
	list_t *old_states = NULL;

	if (!ha)
		return;

	while (ha->loop) {
		usleep(delay);

		states = ha_get_states_update(ha, old_states, cb);
		status_free_list(old_states);
		if (states == NULL)
			zlog_error(ha->zc, "connection lost!\n");
		else
			old_states = states;
	}
	state_free_list(states);
}

void ha_stop(struct homeassistant *ha)
{
	if (!ha)
		return;

	ha->loop = 0;
}

void ha_exit(struct homeassistant *ha)
{
	if (!ha)
		return;

	zlog_fini();

	if (ha->client)
		apiClient_free(ha->client);

	free(ha);
}

int ha_check(struct homeassistant *ha)
{
	int ret = 0;
	status_t *status;
	const char *expected_message = "API running.";

	if (!ha)
		return -EINVAL;

	status = DefaultAPI_hassStatus(ha->client);
	if (!status)
		return -EINVAL;

	if (!status->message || strcmp(status->message, expected_message))
		ret = -EINVAL;

	status_free(status);

	return ret;
}

list_t *ha_get_states(struct homeassistant *ha)
{
	if (!ha)
		return NULL;

	return DefaultAPI_hassStates(ha->client);
}

state_t *ha_get_state(struct homeassistant *ha, const char *entity_id)
{
	state_t *state;

	if (!ha || !entity_id)
		return NULL;

	state = DefaultAPI_hassState(ha->client, (char *)entity_id);
	if (!state)
		return NULL;

	if (!state->state) {
		if (state->message)
			zlog_error(ha->zc, "%s\n", state->message);
		state_free(state);
		return NULL;
	}

	return state;
}

const char *ha_entity_id_to_domain(const char *entity_id)
{
	int i = 0;

	if (!entity_id)
		return NULL;

	while (domains[i]) {
		if (!strncmp(domains[i], entity_id, strlen(domains[i])))
			return domains[i];
		i++;
	}

	return NULL;
}

int ha_service(struct homeassistant *ha, const char *domain,
	       const char *service, const char *entity_id, int nargs, ...)
{
	int ret;
	list_t *services;
	listEntry_t *entry;
	services_request_t *req;

	if (!ha || !domain || !service || !entity_id)
		return -EINVAL;

	req = services_request_create(strdup(entity_id));
	services = DefaultAPI_services(ha->client, (char *)domain, (char *)service, req);

	/* Check the executed services */
	ret = services == NULL ? -ENOENT : 0;
	services_request_free(req);
	state_free_list(services);

	return ret;
}
