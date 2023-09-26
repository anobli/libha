/*
 * unit_system.h
 *
 * 
 */

#ifndef _unit_system_H_
#define _unit_system_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct unit_system_t unit_system_t;




typedef struct unit_system_t {
    char *length; // string
    char *mass; // string
    char *temperature; // string
    char *volume; // string

} unit_system_t;

unit_system_t *unit_system_create(
    char *length,
    char *mass,
    char *temperature,
    char *volume
);

void unit_system_free(unit_system_t *unit_system);

unit_system_t *unit_system_parseFromJSON(cJSON *unit_systemJSON);

cJSON *unit_system_convertToJSON(unit_system_t *unit_system);

void unit_system_free_list(list_t *unit_system_list);
#endif /* _unit_system_H_ */

