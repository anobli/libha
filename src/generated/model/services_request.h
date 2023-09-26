/*
 * services_request.h
 *
 * 
 */

#ifndef _services_request_H_
#define _services_request_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct services_request_t services_request_t;




typedef struct services_request_t {
    char *entity_id; // string

} services_request_t;

services_request_t *services_request_create(
    char *entity_id
);

void services_request_free(services_request_t *services_request);

services_request_t *services_request_parseFromJSON(cJSON *services_requestJSON);

cJSON *services_request_convertToJSON(services_request_t *services_request);

void services_request_free_list(list_t *services_request_list);
#endif /* _services_request_H_ */

