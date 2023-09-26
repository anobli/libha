/*
 * climate_set_temperature_request.h
 *
 * 
 */

#ifndef _climate_set_temperature_request_H_
#define _climate_set_temperature_request_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct climate_set_temperature_request_t climate_set_temperature_request_t;




typedef struct climate_set_temperature_request_t {
    char *entity_id; // string
    int temperature; //numeric
    int target_temp_high; //numeric
    int target_temp_low; //numeric
    char *hvac_mode; // string

} climate_set_temperature_request_t;

climate_set_temperature_request_t *climate_set_temperature_request_create(
    char *entity_id,
    int temperature,
    int target_temp_high,
    int target_temp_low,
    char *hvac_mode
);

void climate_set_temperature_request_free(climate_set_temperature_request_t *climate_set_temperature_request);

climate_set_temperature_request_t *climate_set_temperature_request_parseFromJSON(cJSON *climate_set_temperature_requestJSON);

cJSON *climate_set_temperature_request_convertToJSON(climate_set_temperature_request_t *climate_set_temperature_request);

void climate_set_temperature_request_free_list(list_t *climate_set_temperature_request_list);
#endif /* _climate_set_temperature_request_H_ */

