/*
 * climate_state.h
 *
 * 
 */

#ifndef _climate_state_H_
#define _climate_state_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct climate_state_t climate_state_t;

#include "climate_attribute.h"



typedef struct climate_state_t {
    char *entity_id; // string
    char *state; // string
    struct climate_attribute_t *attributes; //model
    char *message; // string

} climate_state_t;

climate_state_t *climate_state_create(
    char *entity_id,
    char *state,
    climate_attribute_t *attributes,
    char *message
);

void climate_state_free(climate_state_t *climate_state);

climate_state_t *climate_state_parseFromJSON(cJSON *climate_stateJSON);

cJSON *climate_state_convertToJSON(climate_state_t *climate_state);

void climate_state_free_list(list_t *climate_state_list);
#endif /* _climate_state_H_ */

