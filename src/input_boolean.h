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

#ifndef __HA_INPUT_BOOLEAN_H__
#define __HA_INPUT_BOOLEAN_H__

#include <ha.h>

struct homeassistant;

/**
 * \brief Call input_boolean.turn_on service
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \return 0 or a negative value in case of error
 */
int ha_input_boolean_turn_on(struct homeassistant *ha, const char *entity_id);
/**
 * \brief Call input_boolean.turn_off service
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \return 0 or a negative value in case of error
 */
int ha_input_boolean_turn_off(struct homeassistant *ha, const char *entity_id);
/**
 * \brief Call climate.turn_on service
 * \arg ha pointer to homeassistant
 * \arg entity_id name of entity
 * \return 0 or a negative value in case of error
 */

#endif /* __HA_INPUT_BOOLEAN_H__ */
