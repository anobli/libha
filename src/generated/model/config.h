/*
 * config.h
 *
 * hass configuration
 */

#ifndef _config_H_
#define _config_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct config_t config_t;

#include "unit_system.h"



typedef struct config_t {
    list_t *components; //primitive container
    char *config_dir; // string
    int elevation; //numeric
    int latitude; //numeric
    char *location_name; // string
    int longitude; //numeric
    char *time_zone; // string
    struct unit_system_t *unit_system; //model
    char *version; // string
    list_t *whitelist_external_dirs; //primitive container

} config_t;

config_t *config_create(
    list_t *components,
    char *config_dir,
    int elevation,
    int latitude,
    char *location_name,
    int longitude,
    char *time_zone,
    unit_system_t *unit_system,
    char *version,
    list_t *whitelist_external_dirs
);

void config_free(config_t *config);

config_t *config_parseFromJSON(cJSON *configJSON);

cJSON *config_convertToJSON(config_t *config);

void config_free_list(list_t *config_list);
#endif /* _config_H_ */

