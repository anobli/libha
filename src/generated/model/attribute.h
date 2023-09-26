/*
 * attribute.h
 *
 * 
 */

#ifndef _attribute_H_
#define _attribute_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct attribute_t attribute_t;




typedef struct attribute_t {
    char *friendly_name; // string

} attribute_t;

attribute_t *attribute_create(
    char *friendly_name
);

void attribute_free(attribute_t *attribute);

attribute_t *attribute_parseFromJSON(cJSON *attributeJSON);

cJSON *attribute_convertToJSON(attribute_t *attribute);

void attribute_free_list(list_t *attribute_list);
#endif /* _attribute_H_ */

