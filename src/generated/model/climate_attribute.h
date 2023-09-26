/*
 * climate_attribute.h
 *
 * 
 */

#ifndef _climate_attribute_H_
#define _climate_attribute_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct climate_attribute_t climate_attribute_t;




typedef struct climate_attribute_t {
    char *friendly_name; // string
    list_t *hvac_modes; //primitive container
    int min_temp; //numeric
    int max_temp; //numeric
    int current_temperature; //numeric
    int temperature; //numeric
    char *fan_mode; // string
    list_t *fan_modes; //primitive container
    int target_temp_step; //numeric
    char *hvac_action; // string
    int supported_features; //numeric

} climate_attribute_t;

climate_attribute_t *climate_attribute_create(
    char *friendly_name,
    list_t *hvac_modes,
    int min_temp,
    int max_temp,
    int current_temperature,
    int temperature,
    char *fan_mode,
    list_t *fan_modes,
    int target_temp_step,
    char *hvac_action,
    int supported_features
);

void climate_attribute_free(climate_attribute_t *climate_attribute);

climate_attribute_t *climate_attribute_parseFromJSON(cJSON *climate_attributeJSON);

cJSON *climate_attribute_convertToJSON(climate_attribute_t *climate_attribute);

void climate_attribute_free_list(list_t *climate_attribute_list);
#endif /* _climate_attribute_H_ */

