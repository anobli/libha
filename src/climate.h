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

#ifndef __HA_CLIMATE_H__
#define __HA_CLIMATE_H__

#include <ha.h>
#include <model/climate_state.h>

/*climate.set_aux_heat, climate.set_preset_mode, climate.set_humidity, climate.set_swing_mode*/

climate_state_t *ha_climate_get_state(struct homeassistant *ha, const char *entity_id);

int ha_climate_turn_on(struct homeassistant *ha, const char *entity_id);
/**
 * \brief Call climate.turn_off service
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \return 0 or a negative value in case of error
 */
int ha_climate_turn_off(struct homeassistant *ha, const char *entity_id);

int ha_climate_set_humidity(struct homeassistant *ha, const char *entity_id, int humidity);
int ha_climate_set_aux_heat(struct homeassistant *ha, const char *entity_id, bool aux_heat);
int ha_climate_set_swing_mode(struct homeassistant *ha, const char *entity_id, const char *swing_mode);
int ha_climate_set_preset_mode(struct homeassistant *ha, const char *entity_id, const char *preset_mode);
/**
 * \brief Call climate.set_fan_mode service
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \arg fan_mode the fan mode to set (please refer to homeassistant documentation for more details)
 * \return 0 or a negative value in case of error
 */
int ha_climate_set_fan_mode(struct homeassistant *ha, const char *entity_id, const char *fan_mode);
/**
 * \brief Call climate.set_temperature service
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \arg temp the temperature to set
 * \return 0 or a negative value in case of error
 */
int ha_climate_set_temp(struct homeassistant *ha, const char *entity_id, int temp);
/**
 * \brief Call climate.set_hvac_mode service
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \arg mode the HAVC mode to set (please refer to homeassistant documentation for more details)
 * \return 0 or a negative value in case of error
 */
int ha_climate_set_hvac_mode(struct homeassistant *ha, const char *entity_id, const char *mode);

#endif /* __HA_CLIMATE_H__ */
