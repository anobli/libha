/*
 * climate_set_humidity_request.h
 *
 * 
 */

#ifndef _climate_set_humidity_request_H_
#define _climate_set_humidity_request_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct climate_set_humidity_request_t climate_set_humidity_request_t;




typedef struct climate_set_humidity_request_t {
    char *entity_id; // string
    int humidity; //numeric

} climate_set_humidity_request_t;

climate_set_humidity_request_t *climate_set_humidity_request_create(
    char *entity_id,
    int humidity
);

void climate_set_humidity_request_free(climate_set_humidity_request_t *climate_set_humidity_request);

climate_set_humidity_request_t *climate_set_humidity_request_parseFromJSON(cJSON *climate_set_humidity_requestJSON);

cJSON *climate_set_humidity_request_convertToJSON(climate_set_humidity_request_t *climate_set_humidity_request);

void climate_set_humidity_request_free_list(list_t *climate_set_humidity_request_list);
#endif /* _climate_set_humidity_request_H_ */

