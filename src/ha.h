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

#ifndef __HA_H__
#define __HA_H__

#include <zlog.h>

#include <apiClient.h>

#include <model/state.h>
#include <model/status.h>

struct homeassistant;


typedef int (*register_entity_cb)(struct homeassistant *ha, state_t *state);
typedef int (*update_entity_cb)(struct homeassistant *ha, state_t *state);

struct ha_callbacks {
	register_entity_cb	register_entity;
	update_entity_cb	update_entity;
};

struct homeassistant {
	apiClient_t *		client;
	int			loop;

	zlog_category_t *	zc;
};

/**
 * \brief Allocate and initialized homeassistant instence
 * \arg url the url of homeassistant server to connect to
 * \arg port the to use
 * \arg token the authentication token (please refer to homeassistant documentation for more details)
 * \return a pointer to homeassistant or NULL in case of error
 */
struct homeassistant *ha_init(const char *url, int port, const char *token);

/**
 * \brief Release homeassistant resources
 * \arg ha pointer to homeassistant
 */
void ha_exit(struct homeassistant *ha);

/**
 * \brief Check if we are connected and can use home assistant API.
 * \arg ha pointer to homeassistant
 * \return 0 or a negative value in case of error
 */
int ha_check(struct homeassistant *ha);

/**
 * \brief Get state of all entities
 * This get state of all entities and return return json text to be parsed.
 * \arg ha pointer to homeassistant
 * \return entities state in json format or NULL in case of error
 */
list_t *ha_get_states(struct homeassistant *ha);

/**
 * \brief Get of a entity
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \return the entity state or NULL in case of error
 */
state_t *ha_get_state(struct homeassistant *ha, const char *entity_id);

/**
 * \brief Run a home assistant service
 * \arg ha pointer to homeassistant
 * \arg domain the name of service domain (please refer to homeassistant documentation for more details)
 * \arg service the name of service to run (please refer to homeassistant documentation for more details)
 * \arg entity_id name of entity to control using the service
 * \arg nargs number of additional arguments
 * \arg ... additional strings. A pair of string is expecting (the key and the value).
 *          The strings are used complete the json service.
 *          See ha_climate_set_fan_mode() to have an example.
 * \return 0 or a negative value in case of error
 */
int ha_service(struct homeassistant *ha, const char *domain, const char *service, const char *entity_id, int nargs, ...);

/**
 * \brief Poll the state of all the entities and invoke callback
 * \arg ha pointer to homeassistant
 * \arg delay delay to before to update state
 * \arg cb pointer to ha_callbacks
 */

void ha_loop(struct homeassistant *ha, long delay, struct ha_callbacks *cb);
/**
 * \brief Stop the ha_loop
 * \arg ha pointer to homeassistant
 */
void ha_stop(struct homeassistant *ha);

/**
 * \brief get the domain of the entity
 * \arg jobj the entity object
 * \return the entity domain or NULL in case of error
 **/
const char *ha_entity_id_to_domain(const char *entity_id);

#endif /* __HA_H__ */
