/*
 * Copyright (C) 2022 Alexandre Bailon <abailon@baylibre.com>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; version 2.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
 */

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <confuse.h>
#include <json-c/json.h>

#include <ha.h>
#include <climate.h>
#include <light.h>
#include <switch.h>
#include <utils.h>

#include "munit/munit.h"

#define FNAME_MAX_SIZE  (256)

struct ha_config {
	char *	url;
	int	port;
	char *	token;
};

static struct homeassistant *g_ha;
attribute_t *test_attribute;
state_t *test_state;

static void abortHandler(int signal)
{
	ha_stop(g_ha);
}

static int load_config(struct ha_config *config)
{
	struct stat st;
	cfg_t *cfg;

	if (stat("ha_client.conf", &st)) {
		printf("ha_client.conf is missing!\n");
		return ENOENT;
	}

	cfg_opt_t opts[] = {
		CFG_STR("url",	 "",  CFGF_NONE),
		CFG_INT("port",	 443, CFGF_NONE),
		CFG_STR("token", "",  CFGF_NONE),
		CFG_END()
	};

	cfg = cfg_init(opts, CFGF_NONE);
	if (cfg_parse(cfg, "ha_client.conf") == CFG_PARSE_ERROR)
		return 1;

	config->url = strdup(cfg_getstr(cfg, "url"));
	config->port = cfg_getint(cfg, "port");
	config->token = strdup(cfg_getstr(cfg, "token"));

	cfg_free(cfg);

	return 0;
}

static void release_config(struct ha_config *config)
{
	free(config->url);
	free(config->token);
}

void expired(union sigval timer_data)
{
	struct homeassistant *ha = timer_data.sival_ptr;
	static int i;

	if (i == 0)
		ha_switch_turn_on(g_ha, "switch.test_switch");
	else if (i == 1)
		ha_switch_turn_off(g_ha, "switch.test_switch");
	else
		ha_stop(ha);
	i += 1;
}

int ha_test_timer(struct homeassistant *ha)
{
	int res = 0;
	timer_t timerId = 0;

	/*  sigevent specifies behaviour on expiration  */
	struct sigevent sev = { 0 };

	/* specify start delay and interval
	 * it_value and it_interval must not be zero */

	struct itimerspec its = {
		.it_value.tv_sec	= 1,
		.it_value.tv_nsec	= 0,
		.it_interval.tv_sec	= 1,
		.it_interval.tv_nsec	= 0
	};

	sev.sigev_notify = SIGEV_THREAD;
	sev.sigev_notify_function = &expired;
	sev.sigev_value.sival_ptr = ha;

	/* create timer */
	res = timer_create(CLOCK_REALTIME, &sev, &timerId);
	if (res != 0) {
		fprintf(stderr, "Error timer_create: %s\n", strerror(errno));
		exit(-1);
	}

	/* start timer */
	res = timer_settime(timerId, 0, &its, NULL);
	if (res != 0) {
		fprintf(stderr, "Error timer_settime: %s\n", strerror(errno));
		exit(-1);
	}

	return 0;
}

MunitResult ha_init_test(const MunitParameter params[], void *user_data_or_fixture)
{
	struct homeassistant *ha;
	struct ha_config config;
	int ret;

	ret = load_config(&config);
	munit_assert_int(ret, ==, 0);

	ha = ha_init(NULL, 0, NULL);
	munit_assert_null(ha);

	ha = ha_init(config.url, 0, NULL);
	munit_assert_null(ha);

	ha = ha_init(config.url, config.port, NULL);
	munit_assert_null(ha);

	ha = ha_init(config.url, config.port, config.token);
	munit_assert_not_null(ha);

	ha_stop(ha);
	ha_exit(ha);

	ha = ha_init(config.url, config.port, "bad token");
	munit_assert_null(ha);

	ha = ha_init("http://bad-url.bad", config.port, config.token);
	munit_assert_null(ha);

	ha = ha_init("https://www.google.com", 443, config.token);
	munit_assert_null(ha);

	ha_exit(ha);

	release_config(&config);

	return MUNIT_OK;
}

MunitResult my_test(const MunitParameter params[], void *user_data_or_fixture)
{
	state_t *res;

	res = ha_get_state(NULL, "binary_sensor.always_invalid_sensor");
	munit_assert_null(res);

	res = ha_get_state(g_ha, NULL);
	munit_assert_null(res);

	res = ha_get_state(g_ha, "binary_sensor.always_on_sensor");
	munit_assert_not_null(res);
	munit_assert_string_equal(res->state, "on");
	state_free(res);

	res = ha_get_state(g_ha, "binary_sensor.always_off_sensor");
	munit_assert_not_null(res);
	munit_assert_string_equal(res->state, "off");
	state_free(res);

	res = ha_get_state(g_ha, "binary_sensor.always_invalid_sensor");
	munit_assert_null(res);

	return MUNIT_OK;
}

MunitResult ha_get_states_test(const MunitParameter params[], void *user_data_or_fixture)
{
//	const char *res;
	list_t *states;
	listEntry_t *entry;

	states = ha_get_states(NULL);
	munit_assert_null(states);

	states = ha_get_states(g_ha);
	munit_assert_not_null(states);
	munit_assert_int(states->count, !=, 0);

	list_ForEach(entry, states) {
		state_free(entry->data);
	}
	list_freeList(states);

	return MUNIT_OK;
}

MunitResult ha_light_turn_on_test(const MunitParameter params[], void *user_data_or_fixture)
{
	int ret;
	state_t *value;

	ret = ha_light_turn_on(NULL, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_light_turn_on(g_ha, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_light_turn_on(g_ha, "light.test_lights");
	munit_assert_int(ret, ==, 0);

	value = ha_get_state(g_ha, "light.test_lights");
	munit_assert_not_null(value);
	munit_assert_string_equal(value->state, "on");
	state_free(value);

	ret = ha_light_turn_on(NULL, "light.test_lights");
	munit_assert_int(ret, !=, 0);

	return MUNIT_OK;
}


MunitResult ha_light_turn_off_test(const MunitParameter params[], void *user_data_or_fixture)
{
	int ret;
	state_t *value;

	ret = ha_light_turn_off(NULL, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_light_turn_off(g_ha, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_light_turn_off(g_ha, "light.test_lights");
	munit_assert_int(ret, ==, 0);

	value = ha_get_state(g_ha, "light.test_lights");
	munit_assert_not_null(value);
	munit_assert_string_equal(value->state, "off");
	state_free(value);

	ret = ha_light_turn_off(NULL, "light.test_lights");
	munit_assert_int(ret, !=, 0);

	return MUNIT_OK;
}

MunitResult ha_switch_turn_on_test(const MunitParameter params[], void *user_data_or_fixture)
{
	int ret;
	state_t *value;

	ret = ha_switch_turn_on(NULL, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_switch_turn_on(g_ha, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_switch_turn_on(g_ha, "switch.test_switch");
	munit_assert_int(ret, ==, 0);

	value = ha_get_state(g_ha, "switch.test_switch");
	munit_assert_not_null(value);
	munit_assert_string_equal(value->state, "on");
	state_free(value);

	ret = ha_switch_turn_on(NULL, "switch.test_switch");
	munit_assert_int(ret, !=, 0);

	return MUNIT_OK;
}

MunitResult ha_switch_turn_off_test(const MunitParameter params[], void *user_data_or_fixture)
{
	int ret;
	state_t *value;

	ret = ha_switch_turn_off(NULL, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_switch_turn_off(g_ha, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_switch_turn_off(g_ha, "switch.test_switch");
	munit_assert_int(ret, ==, 0);

	value = ha_get_state(g_ha, "switch.test_switch");
	munit_assert_not_null(value);
	munit_assert_string_equal(value->state, "off");
	state_free(value);

	ret = ha_switch_turn_off(NULL, "switch.test_switch");
	munit_assert_int(ret, !=, 0);

	return MUNIT_OK;
}

MunitResult ha_climate_turn_on_test(const MunitParameter params[], void *user_data_or_fixture)
{
	int ret;

	ret = ha_climate_turn_on(NULL, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_climate_turn_on(g_ha, NULL);
	munit_assert_int(ret, ==, 0);

	ret = ha_climate_turn_on(g_ha, "climate.test_climate");
	munit_assert_int(ret, ==, 0);

	ret = ha_climate_turn_on(NULL, "climate.test_climate");
	munit_assert_int(ret, !=, 0);

	return MUNIT_OK;
}

MunitResult ha_climate_turn_off_test(const MunitParameter params[], void *user_data_or_fixture)
{
	int ret;

	ret = ha_climate_turn_off(NULL, NULL);
	munit_assert_int(ret, !=, 0);

	ret = ha_climate_turn_off(g_ha, NULL);
	munit_assert_int(ret, ==, 0);

	ret = ha_climate_turn_off(g_ha, "climate.test_climate");
	munit_assert_int(ret, ==, 0);

	ret = ha_climate_turn_off(NULL, "climate.test_climate");
	munit_assert_int(ret, !=, 0);

	return MUNIT_OK;
}

MunitResult ha_climate_set_humidity_test(const MunitParameter params[], void *user_data_or_fixture)
{
	int ret;

	ret = ha_climate_set_humidity(NULL, NULL, 0);
	munit_assert_int(ret, !=, 0);

	ret = ha_climate_set_humidity(g_ha, NULL, 0);
	munit_assert_int(ret, ==, 0);

	ret = ha_climate_set_humidity(g_ha, "climate.test_climate", 60);
	munit_assert_int(ret, ==, 0);

	ret = ha_climate_set_humidity(NULL, "climate.test_climate", 60);
	munit_assert_int(ret, !=, 0);

	return MUNIT_OK;
}

MunitResult ha_entity_id_to_domain_test(const MunitParameter params[], void *user_data_or_fixture)
{
	const char *domain;

	domain = ha_entity_id_to_domain(NULL);
	munit_assert_null(domain);

	domain = ha_entity_id_to_domain("invalid.domain.entity_id");
	munit_assert_null(domain);

	domain = ha_entity_id_to_domain("switch.entity_id");
	munit_assert_not_null(domain);
	munit_assert_string_equal(domain, "switch");

	return MUNIT_OK;
}

MunitResult ha_get_friendly_name_test(const MunitParameter params[], void *user_data_or_fixture)
{
	const char *name;

	name = ha_get_friendly_name(test_state);
	munit_assert_not_null(name);
	munit_assert_string_equal(name, "A sensor always on");


	return MUNIT_OK;
}

MunitResult ha_get_entity_id_test(const MunitParameter params[], void *user_data_or_fixture)
{
	const char *name;

	name = ha_get_entity_id(test_state);
	munit_assert_not_null(name);
	munit_assert_string_equal(name, "binary_sensor.always_on_sensor");

	return MUNIT_OK;
}

MunitResult ha_get_entity_state_test(const MunitParameter params[], void *user_data_or_fixture)
{
	const char *state;

	state = ha_get_entity_state(test_state);
	munit_assert_not_null(state);
	munit_assert_string_equal(state, "on");

	return MUNIT_OK;
}

static int test_register_entity(struct homeassistant *ha, state_t *state)
{
	return 0;
}

static int test_update_entity(struct homeassistant *ha, state_t *state)
{
	return 0;
}

static struct ha_callbacks ha_test_callbacks = {
	.register_entity	= test_register_entity,
	.update_entity		= test_update_entity,
};

MunitResult ha_loop_test(const MunitParameter params[], void *user_data_or_fixture)
{
	ha_test_timer(g_ha);
	ha_loop(g_ha, 100, &ha_test_callbacks);

	return MUNIT_OK;
}

MunitResult ha_exit_test(const MunitParameter params[], void *user_data_or_fixture)
{
	struct homeassistant *ha;
	struct ha_config config;
	int ret;

	ret = load_config(&config);
	munit_assert_int(ret, ==, 0);

	ha_exit(NULL);

	ha = ha_init("https://www.google.com", 443, config.token);
	munit_assert_null(ha);

	ha_exit(ha);
	release_config(&config);

	return MUNIT_OK;
}

MunitTest tests[] = {
	{
		".ha_init",             /* name */
		ha_init_test,           /* test */
		NULL,                   /* setup */
		NULL,                   /* tear_down */
		MUNIT_TEST_OPTION_NONE, /* options */
		NULL                    /* parameters */
	},
	{
		".ha_get_state",        /* name */
		my_test,                /* test */
		NULL,                   /* setup */
		NULL,                   /* tear_down */
		MUNIT_TEST_OPTION_NONE, /* options */
		NULL                    /* parameters */
	},
	{
		".ha_get_states",       /* name */
		ha_get_states_test,     /* test */
		NULL,                   /* setup */
		NULL,                   /* tear_down */
		MUNIT_TEST_OPTION_NONE, /* options */
		NULL                    /* parameters */
	},
	{
		".ha_light_turn_on_test",       /* name */
		ha_light_turn_on_test,          /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_light_turn_off_test",      /* name */
		ha_light_turn_off_test,         /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_switch_turn_on_test",      /* name */
		ha_switch_turn_on_test,         /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_switch_turn_off_test",     /* name */
		ha_switch_turn_off_test,        /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_climate_turn_on_test",     /* name */
		ha_climate_turn_on_test,        /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_climate_turn_off_test",    /* name */
		ha_climate_turn_off_test,       /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_climate_set_humidity_test",        /* name */
		ha_climate_set_humidity_test,           /* test */
		NULL,                                   /* setup */
		NULL,                                   /* tear_down */
		MUNIT_TEST_OPTION_NONE,                 /* options */
		NULL                                    /* parameters */
	},
	{
		".ha_entity_id_to_domain_test", /* name */
		ha_entity_id_to_domain_test,    /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_get_friendly_name_test",   /* name */
		ha_get_friendly_name_test,      /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_get_entity_id_test",       /* name */
		ha_get_entity_id_test,          /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_get_entity_state_test",    /* name */
		ha_get_entity_state_test,       /* test */
		NULL,                           /* setup */
		NULL,                           /* tear_down */
		MUNIT_TEST_OPTION_NONE,         /* options */
		NULL                            /* parameters */
	},
	{
		".ha_loop_test",        /* name */
		ha_loop_test,           /* test */
		NULL,                   /* setup */
		NULL,                   /* tear_down */
		MUNIT_TEST_OPTION_NONE, /* options */
		NULL                    /* parameters */
	},
	{
		".ha_exit",             /* name */
		ha_exit_test,           /* test */
		NULL,                   /* setup */
		NULL,                   /* tear_down */
		MUNIT_TEST_OPTION_NONE, /* options */
		NULL                    /* parameters */
	},
	{ NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL }
};

static const MunitSuite suite = {
	"tests",                /* name */
	tests,                  /* tests */
	NULL,                   /* suites */
	1,                      /* iterations */
	MUNIT_SUITE_OPTION_NONE /* options */
};

int main(int argc, char *argv[])
{
	struct ha_config config;
	int ret;
	int i;

	ret = load_config(&config);
	if (ret)
		return ret;

	test_attribute = attribute_create(strdup("A sensor always on"));
	test_state = state_create(strdup("binary_sensor.always_on_sensor"), strdup("on"), test_attribute, NULL);

	g_ha = ha_init(config.url, config.port, config.token);
	if (!g_ha) {
		state_free(test_state);
		release_config(&config);
		return -1;
	}

	release_config(&config);

	signal(SIGINT, abortHandler);

	ret = munit_suite_main(&suite, NULL, argc, argv);

	state_free(test_state);

	ha_exit(g_ha);

	return ret;
}
