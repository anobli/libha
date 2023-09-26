/*
 * state.h
 *
 * 
 */

#ifndef _state_H_
#define _state_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct state_t state_t;

#include "attribute.h"



typedef struct state_t {
    char *entity_id; // string
    char *state; // string
    struct attribute_t *attributes; //model
    char *message; // string

} state_t;

state_t *state_create(
    char *entity_id,
    char *state,
    attribute_t *attributes,
    char *message
);

void state_free(state_t *state);

state_t *state_parseFromJSON(cJSON *stateJSON);

cJSON *state_convertToJSON(state_t *state);

void state_free_list(list_t *state_list);
#endif /* _state_H_ */

