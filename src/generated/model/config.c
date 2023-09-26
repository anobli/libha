#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "config.h"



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
    ) {
    config_t *config_local_var = malloc(sizeof(config_t));
    if (!config_local_var) {
        return NULL;
    }
    config_local_var->components = components;
    config_local_var->config_dir = config_dir;
    config_local_var->elevation = elevation;
    config_local_var->latitude = latitude;
    config_local_var->location_name = location_name;
    config_local_var->longitude = longitude;
    config_local_var->time_zone = time_zone;
    config_local_var->unit_system = unit_system;
    config_local_var->version = version;
    config_local_var->whitelist_external_dirs = whitelist_external_dirs;

    return config_local_var;
}


void config_free(config_t *config) {
    if(NULL == config){
        return ;
    }
    listEntry_t *listEntry;
    if (config->components) {
        list_ForEach(listEntry, config->components) {
            free(listEntry->data);
        }
        list_freeList(config->components);
        config->components = NULL;
    }
    if (config->config_dir) {
        free(config->config_dir);
        config->config_dir = NULL;
    }
    if (config->location_name) {
        free(config->location_name);
        config->location_name = NULL;
    }
    if (config->time_zone) {
        free(config->time_zone);
        config->time_zone = NULL;
    }
    if (config->unit_system) {
        unit_system_free(config->unit_system);
        config->unit_system = NULL;
    }
    if (config->version) {
        free(config->version);
        config->version = NULL;
    }
    if (config->whitelist_external_dirs) {
        list_ForEach(listEntry, config->whitelist_external_dirs) {
            free(listEntry->data);
        }
        list_freeList(config->whitelist_external_dirs);
        config->whitelist_external_dirs = NULL;
    }
    free(config);
}

cJSON *config_convertToJSON(config_t *config) {
    cJSON *item = cJSON_CreateObject();

    // config->components
    if(config->components) {
    cJSON *components = cJSON_AddArrayToObject(item, "components");
    if(components == NULL) {
        goto fail; //primitive container
    }

    listEntry_t *componentsListEntry;
    list_ForEach(componentsListEntry, config->components) {
    if(cJSON_AddStringToObject(components, "", (char*)componentsListEntry->data) == NULL)
    {
        goto fail;
    }
    }
    }


    // config->config_dir
    if(config->config_dir) {
    if(cJSON_AddStringToObject(item, "config_dir", config->config_dir) == NULL) {
    goto fail; //String
    }
    }


    // config->elevation
    if(config->elevation) {
    if(cJSON_AddNumberToObject(item, "elevation", config->elevation) == NULL) {
    goto fail; //Numeric
    }
    }


    // config->latitude
    if(config->latitude) {
    if(cJSON_AddNumberToObject(item, "latitude", config->latitude) == NULL) {
    goto fail; //Numeric
    }
    }


    // config->location_name
    if(config->location_name) {
    if(cJSON_AddStringToObject(item, "location_name", config->location_name) == NULL) {
    goto fail; //String
    }
    }


    // config->longitude
    if(config->longitude) {
    if(cJSON_AddNumberToObject(item, "longitude", config->longitude) == NULL) {
    goto fail; //Numeric
    }
    }


    // config->time_zone
    if(config->time_zone) {
    if(cJSON_AddStringToObject(item, "time_zone", config->time_zone) == NULL) {
    goto fail; //String
    }
    }


    // config->unit_system
    if(config->unit_system) {
    cJSON *unit_system_local_JSON = unit_system_convertToJSON(config->unit_system);
    if(unit_system_local_JSON == NULL) {
    goto fail; //model
    }
    cJSON_AddItemToObject(item, "unit_system", unit_system_local_JSON);
    if(item->child == NULL) {
    goto fail;
    }
    }


    // config->version
    if(config->version) {
    if(cJSON_AddStringToObject(item, "version", config->version) == NULL) {
    goto fail; //String
    }
    }


    // config->whitelist_external_dirs
    if(config->whitelist_external_dirs) {
    cJSON *whitelist_external_dirs = cJSON_AddArrayToObject(item, "whitelist_external_dirs");
    if(whitelist_external_dirs == NULL) {
        goto fail; //primitive container
    }

    listEntry_t *whitelist_external_dirsListEntry;
    list_ForEach(whitelist_external_dirsListEntry, config->whitelist_external_dirs) {
    if(cJSON_AddStringToObject(whitelist_external_dirs, "", (char*)whitelist_external_dirsListEntry->data) == NULL)
    {
        goto fail;
    }
    }
    }

    return item;
fail:
    if (item) {
        cJSON_Delete(item);
    }
    return NULL;
}

config_t *config_parseFromJSON(cJSON *configJSON){

    config_t *config_local_var = NULL;

    // define the local list for config->components
    list_t *componentsList = NULL;

    // define the local variable for config->unit_system
    unit_system_t *unit_system_local_nonprim = NULL;

    // define the local list for config->whitelist_external_dirs
    list_t *whitelist_external_dirsList = NULL;

    // config->components
    cJSON *components = cJSON_GetObjectItemCaseSensitive(configJSON, "components");
    if (components) { 
    cJSON *components_local = NULL;
    if(!cJSON_IsArray(components)) {
        goto end;//primitive container
    }
    componentsList = list_createList();

    cJSON_ArrayForEach(components_local, components)
    {
        if(!cJSON_IsString(components_local))
        {
            goto end;
        }
        list_addElement(componentsList , strdup(components_local->valuestring));
    }
    }

    // config->config_dir
    cJSON *config_dir = cJSON_GetObjectItemCaseSensitive(configJSON, "config_dir");
    if (config_dir) { 
    if(!cJSON_IsString(config_dir) && !cJSON_IsNull(config_dir))
    {
    goto end; //String
    }
    }

    // config->elevation
    cJSON *elevation = cJSON_GetObjectItemCaseSensitive(configJSON, "elevation");
    if (elevation) { 
    if(!cJSON_IsNumber(elevation))
    {
    goto end; //Numeric
    }
    }

    // config->latitude
    cJSON *latitude = cJSON_GetObjectItemCaseSensitive(configJSON, "latitude");
    if (latitude) { 
    if(!cJSON_IsNumber(latitude))
    {
    goto end; //Numeric
    }
    }

    // config->location_name
    cJSON *location_name = cJSON_GetObjectItemCaseSensitive(configJSON, "location_name");
    if (location_name) { 
    if(!cJSON_IsString(location_name) && !cJSON_IsNull(location_name))
    {
    goto end; //String
    }
    }

    // config->longitude
    cJSON *longitude = cJSON_GetObjectItemCaseSensitive(configJSON, "longitude");
    if (longitude) { 
    if(!cJSON_IsNumber(longitude))
    {
    goto end; //Numeric
    }
    }

    // config->time_zone
    cJSON *time_zone = cJSON_GetObjectItemCaseSensitive(configJSON, "time_zone");
    if (time_zone) { 
    if(!cJSON_IsString(time_zone) && !cJSON_IsNull(time_zone))
    {
    goto end; //String
    }
    }

    // config->unit_system
    cJSON *unit_system = cJSON_GetObjectItemCaseSensitive(configJSON, "unit_system");
    if (unit_system) { 
    unit_system_local_nonprim = unit_system_parseFromJSON(unit_system); //nonprimitive
    }

    // config->version
    cJSON *version = cJSON_GetObjectItemCaseSensitive(configJSON, "version");
    if (version) { 
    if(!cJSON_IsString(version) && !cJSON_IsNull(version))
    {
    goto end; //String
    }
    }

    // config->whitelist_external_dirs
    cJSON *whitelist_external_dirs = cJSON_GetObjectItemCaseSensitive(configJSON, "whitelist_external_dirs");
    if (whitelist_external_dirs) { 
    cJSON *whitelist_external_dirs_local = NULL;
    if(!cJSON_IsArray(whitelist_external_dirs)) {
        goto end;//primitive container
    }
    whitelist_external_dirsList = list_createList();

    cJSON_ArrayForEach(whitelist_external_dirs_local, whitelist_external_dirs)
    {
        if(!cJSON_IsString(whitelist_external_dirs_local))
        {
            goto end;
        }
        list_addElement(whitelist_external_dirsList , strdup(whitelist_external_dirs_local->valuestring));
    }
    }


    config_local_var = config_create (
        components ? componentsList : NULL,
        config_dir && !cJSON_IsNull(config_dir) ? strdup(config_dir->valuestring) : NULL,
        elevation ? elevation->valuedouble : 0,
        latitude ? latitude->valuedouble : 0,
        location_name && !cJSON_IsNull(location_name) ? strdup(location_name->valuestring) : NULL,
        longitude ? longitude->valuedouble : 0,
        time_zone && !cJSON_IsNull(time_zone) ? strdup(time_zone->valuestring) : NULL,
        unit_system ? unit_system_local_nonprim : NULL,
        version && !cJSON_IsNull(version) ? strdup(version->valuestring) : NULL,
        whitelist_external_dirs ? whitelist_external_dirsList : NULL
        );

    return config_local_var;
end:
    if (componentsList) {
        listEntry_t *listEntry = NULL;
        list_ForEach(listEntry, componentsList) {
            free(listEntry->data);
            listEntry->data = NULL;
        }
        list_freeList(componentsList);
        componentsList = NULL;
    }
    if (unit_system_local_nonprim) {
        unit_system_free(unit_system_local_nonprim);
        unit_system_local_nonprim = NULL;
    }
    if (whitelist_external_dirsList) {
        listEntry_t *listEntry = NULL;
        list_ForEach(listEntry, whitelist_external_dirsList) {
            free(listEntry->data);
            listEntry->data = NULL;
        }
        list_freeList(whitelist_external_dirsList);
        whitelist_external_dirsList = NULL;
    }
    return NULL;

}


void config_free_list(list_t *config_list) {
    listEntry_t *listEntry;

    if(NULL == config_list){
        return ;
    }

    list_ForEach(listEntry, config_list) {
        config_t *config = listEntry->data;
        if (!config)
            continue;

        config_free(config);
    }

    list_freeList(config_list);
}
