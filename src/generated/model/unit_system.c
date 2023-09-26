#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "unit_system.h"



unit_system_t *unit_system_create(
    char *length,
    char *mass,
    char *temperature,
    char *volume
    ) {
    unit_system_t *unit_system_local_var = malloc(sizeof(unit_system_t));
    if (!unit_system_local_var) {
        return NULL;
    }
    unit_system_local_var->length = length;
    unit_system_local_var->mass = mass;
    unit_system_local_var->temperature = temperature;
    unit_system_local_var->volume = volume;

    return unit_system_local_var;
}


void unit_system_free(unit_system_t *unit_system) {
    if(NULL == unit_system){
        return ;
    }
    listEntry_t *listEntry;
    if (unit_system->length) {
        free(unit_system->length);
        unit_system->length = NULL;
    }
    if (unit_system->mass) {
        free(unit_system->mass);
        unit_system->mass = NULL;
    }
    if (unit_system->temperature) {
        free(unit_system->temperature);
        unit_system->temperature = NULL;
    }
    if (unit_system->volume) {
        free(unit_system->volume);
        unit_system->volume = NULL;
    }
    free(unit_system);
}

cJSON *unit_system_convertToJSON(unit_system_t *unit_system) {
    cJSON *item = cJSON_CreateObject();

    // unit_system->length
    if(unit_system->length) {
    if(cJSON_AddStringToObject(item, "length", unit_system->length) == NULL) {
    goto fail; //String
    }
    }


    // unit_system->mass
    if(unit_system->mass) {
    if(cJSON_AddStringToObject(item, "mass", unit_system->mass) == NULL) {
    goto fail; //String
    }
    }


    // unit_system->temperature
    if(unit_system->temperature) {
    if(cJSON_AddStringToObject(item, "temperature", unit_system->temperature) == NULL) {
    goto fail; //String
    }
    }


    // unit_system->volume
    if(unit_system->volume) {
    if(cJSON_AddStringToObject(item, "volume", unit_system->volume) == NULL) {
    goto fail; //String
    }
    }

    return item;
fail:
    if (item) {
        cJSON_Delete(item);
    }
    return NULL;
}

unit_system_t *unit_system_parseFromJSON(cJSON *unit_systemJSON){

    unit_system_t *unit_system_local_var = NULL;

    // unit_system->length
    cJSON *length = cJSON_GetObjectItemCaseSensitive(unit_systemJSON, "length");
    if (length) { 
    if(!cJSON_IsString(length) && !cJSON_IsNull(length))
    {
    goto end; //String
    }
    }

    // unit_system->mass
    cJSON *mass = cJSON_GetObjectItemCaseSensitive(unit_systemJSON, "mass");
    if (mass) { 
    if(!cJSON_IsString(mass) && !cJSON_IsNull(mass))
    {
    goto end; //String
    }
    }

    // unit_system->temperature
    cJSON *temperature = cJSON_GetObjectItemCaseSensitive(unit_systemJSON, "temperature");
    if (temperature) { 
    if(!cJSON_IsString(temperature) && !cJSON_IsNull(temperature))
    {
    goto end; //String
    }
    }

    // unit_system->volume
    cJSON *volume = cJSON_GetObjectItemCaseSensitive(unit_systemJSON, "volume");
    if (volume) { 
    if(!cJSON_IsString(volume) && !cJSON_IsNull(volume))
    {
    goto end; //String
    }
    }


    unit_system_local_var = unit_system_create (
        length && !cJSON_IsNull(length) ? strdup(length->valuestring) : NULL,
        mass && !cJSON_IsNull(mass) ? strdup(mass->valuestring) : NULL,
        temperature && !cJSON_IsNull(temperature) ? strdup(temperature->valuestring) : NULL,
        volume && !cJSON_IsNull(volume) ? strdup(volume->valuestring) : NULL
        );

    return unit_system_local_var;
end:
    return NULL;

}


void unit_system_free_list(list_t *unit_system_list) {
    listEntry_t *listEntry;

    if(NULL == unit_system_list){
        return ;
    }

    list_ForEach(listEntry, unit_system_list) {
        unit_system_t *unit_system = listEntry->data;
        if (!unit_system)
            continue;

        unit_system_free(unit_system);
    }

    list_freeList(unit_system_list);
}
