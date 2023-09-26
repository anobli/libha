/*
 * climate_set_aux_heat_request.h
 *
 * 
 */

#ifndef _climate_set_aux_heat_request_H_
#define _climate_set_aux_heat_request_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct climate_set_aux_heat_request_t climate_set_aux_heat_request_t;




typedef struct climate_set_aux_heat_request_t {
    char *entity_id; // string
    int aux_heat; //boolean

} climate_set_aux_heat_request_t;

climate_set_aux_heat_request_t *climate_set_aux_heat_request_create(
    char *entity_id,
    int aux_heat
);

void climate_set_aux_heat_request_free(climate_set_aux_heat_request_t *climate_set_aux_heat_request);

climate_set_aux_heat_request_t *climate_set_aux_heat_request_parseFromJSON(cJSON *climate_set_aux_heat_requestJSON);

cJSON *climate_set_aux_heat_request_convertToJSON(climate_set_aux_heat_request_t *climate_set_aux_heat_request);

void climate_set_aux_heat_request_free_list(list_t *climate_set_aux_heat_request_list);
#endif /* _climate_set_aux_heat_request_H_ */

