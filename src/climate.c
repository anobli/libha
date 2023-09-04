/*
 * Copyright (C) 2023 Alexandre Bailon <abailon@baylibre.com>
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
#include <climate.h>

#include <ha.h>
#include <utils.h>

#include <api/DefaultAPI.h>
#include <model/services_request.h>

climate_state_t *ha_climate_get_state(struct homeassistant *ha, const char *entity_id)
{
	char *id;

	if (!ha || !entity_id)
		return NULL;

	id = strdup(entity_id + strlen("climate."));
	return DefaultAPI_hassClimateState(ha->client, (char *)id);
}

int ha_climate_turn_on(struct homeassistant *ha, const char *entity_id)
{
	services_request_t *req;
	list_t *list;
	int ret;

	if (!ha)
		return -EINVAL;

	req = services_request_create(strdup_null(entity_id));
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateTurnOn(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	services_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_turn_off(struct homeassistant *ha, const char *entity_id)
{
	services_request_t *req;
	list_t *list;
	int ret;

	if (!ha)
		return -EINVAL;

	req = services_request_create(strdup_null(entity_id));
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateTurnOff(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	services_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_set_humidity(struct homeassistant *ha, const char *entity_id, int humidity)
{
	climate_set_humidity_request_t *req;
	list_t *list;
	int ret;

	if (!ha)
		return -EINVAL;

	req = climate_set_humidity_request_create(strdup_null(entity_id), humidity);
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateSetHumidity(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	climate_set_humidity_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_set_fan_mode(struct homeassistant *ha, const char *entity_id,
			    const char *fan_mode)
{
	climate_set_fan_mode_request_t *req;
	list_t *list;
	int ret;

	if (!ha || !fan_mode)
		return -EINVAL;

	req = climate_set_fan_mode_request_create(strdup_null(entity_id), strdup(fan_mode));
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateSetFanMode(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	climate_set_fan_mode_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_set_temp(struct homeassistant *ha, const char *entity_id,
			int temp)
{
	climate_set_temperature_request_t *req;
	list_t *list;
	int ret;

	if (!ha)
		return -EINVAL;

	req = climate_set_temperature_request_create(strdup_null(entity_id), temp, temp, temp, NULL);
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateSetTemperature(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	climate_set_temperature_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_set_hvac_mode(struct homeassistant *ha, const char *entity_id,
			     const char *mode)
{
	climate_set_hvac_mode_request_t *req;
	list_t *list;
	int ret;

	if (!ha || !mode)
		return -EINVAL;

	req = climate_set_hvac_mode_request_create(strdup_null(entity_id), strdup(mode));
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateSetHvacMode(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	climate_set_hvac_mode_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_set_aux_heat(struct homeassistant *ha, const char *entity_id,
			    bool aux_heat)
{
	climate_set_aux_heat_request_t *req;
	list_t *list;
	int ret;

	if (!ha)
		return -EINVAL;

	req = climate_set_aux_heat_request_create(strdup_null(entity_id), aux_heat);
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateSetAuxHeat(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	climate_set_aux_heat_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_set_swing_mode(struct homeassistant *ha, const char *entity_id,
			      const char *swing_mode)
{
	climate_set_swing_mode_request_t *req;
	list_t *list;
	int ret;

	if (!ha || !swing_mode)
		return -EINVAL;

	req = climate_set_swing_mode_request_create(strdup_null(entity_id), strdup(swing_mode));
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateSetSwingMode(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	climate_set_swing_mode_request_free(req);
	climate_state_free_list(list);

	return ret;
}

int ha_climate_set_preset_mode(struct homeassistant *ha, const char *entity_id,
			       const char *preset_mode)
{
	climate_set_preset_mode_request_t *req;
	list_t *list;
	int ret;

	if (!ha || !preset_mode)
		return -EINVAL;

	req = climate_set_preset_mode_request_create(strdup_null(entity_id), strdup(preset_mode));
	if (!req)
		return -ENOMEM;

	list = DefaultAPI_climateSetPresetMode(ha->client, req);
	ret = list ? 0 : -ENOMSG;

	climate_set_preset_mode_request_free(req);
	climate_state_free_list(list);

	return ret;
}
