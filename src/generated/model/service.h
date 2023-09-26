/*
 * service.h
 *
 * 
 */

#ifndef _service_H_
#define _service_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct service_t service_t;




typedef struct service_t {
    char *domain; // string
    list_t *services; //primitive container

} service_t;

service_t *service_create(
    char *domain,
    list_t *services
);

void service_free(service_t *service);

service_t *service_parseFromJSON(cJSON *serviceJSON);

cJSON *service_convertToJSON(service_t *service);

void service_free_list(list_t *service_list);
#endif /* _service_H_ */

