/*
 * climate_set_preset_mode_request.h
 *
 * 
 */

#ifndef _climate_set_preset_mode_request_H_
#define _climate_set_preset_mode_request_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct climate_set_preset_mode_request_t climate_set_preset_mode_request_t;




typedef struct climate_set_preset_mode_request_t {
    char *entity_id; // string
    char *preset_mode; // string

} climate_set_preset_mode_request_t;

climate_set_preset_mode_request_t *climate_set_preset_mode_request_create(
    char *entity_id,
    char *preset_mode
);

void climate_set_preset_mode_request_free(climate_set_preset_mode_request_t *climate_set_preset_mode_request);

climate_set_preset_mode_request_t *climate_set_preset_mode_request_parseFromJSON(cJSON *climate_set_preset_mode_requestJSON);

cJSON *climate_set_preset_mode_request_convertToJSON(climate_set_preset_mode_request_t *climate_set_preset_mode_request);

void climate_set_preset_mode_request_free_list(list_t *climate_set_preset_mode_request_list);
#endif /* _climate_set_preset_mode_request_H_ */

