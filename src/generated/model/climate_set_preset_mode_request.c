#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "climate_set_preset_mode_request.h"



climate_set_preset_mode_request_t *climate_set_preset_mode_request_create(
    char *entity_id,
    char *preset_mode
    ) {
    climate_set_preset_mode_request_t *climate_set_preset_mode_request_local_var = malloc(sizeof(climate_set_preset_mode_request_t));
    if (!climate_set_preset_mode_request_local_var) {
        return NULL;
    }
    climate_set_preset_mode_request_local_var->entity_id = entity_id;
    climate_set_preset_mode_request_local_var->preset_mode = preset_mode;

    return climate_set_preset_mode_request_local_var;
}


void climate_set_preset_mode_request_free(climate_set_preset_mode_request_t *climate_set_preset_mode_request) {
    if(NULL == climate_set_preset_mode_request){
        return ;
    }
    listEntry_t *listEntry;
    if (climate_set_preset_mode_request->entity_id) {
        free(climate_set_preset_mode_request->entity_id);
        climate_set_preset_mode_request->entity_id = NULL;
    }
    if (climate_set_preset_mode_request->preset_mode) {
        free(climate_set_preset_mode_request->preset_mode);
        climate_set_preset_mode_request->preset_mode = NULL;
    }
    free(climate_set_preset_mode_request);
}

cJSON *climate_set_preset_mode_request_convertToJSON(climate_set_preset_mode_request_t *climate_set_preset_mode_request) {
    cJSON *item = cJSON_CreateObject();

    // climate_set_preset_mode_request->entity_id
    if(climate_set_preset_mode_request->entity_id) {
    if(cJSON_AddStringToObject(item, "entity_id", climate_set_preset_mode_request->entity_id) == NULL) {
    goto fail; //String
    }
    }


    // climate_set_preset_mode_request->preset_mode
    if (!climate_set_preset_mode_request->preset_mode) {
        goto fail;
    }
    if(cJSON_AddStringToObject(item, "preset_mode", climate_set_preset_mode_request->preset_mode) == NULL) {
    goto fail; //String
    }

    return item;
fail:
    if (item) {
        cJSON_Delete(item);
    }
    return NULL;
}

climate_set_preset_mode_request_t *climate_set_preset_mode_request_parseFromJSON(cJSON *climate_set_preset_mode_requestJSON){

    climate_set_preset_mode_request_t *climate_set_preset_mode_request_local_var = NULL;

    // climate_set_preset_mode_request->entity_id
    cJSON *entity_id = cJSON_GetObjectItemCaseSensitive(climate_set_preset_mode_requestJSON, "entity_id");
    if (entity_id) { 
    if(!cJSON_IsString(entity_id) && !cJSON_IsNull(entity_id))
    {
    goto end; //String
    }
    }

    // climate_set_preset_mode_request->preset_mode
    cJSON *preset_mode = cJSON_GetObjectItemCaseSensitive(climate_set_preset_mode_requestJSON, "preset_mode");
    if (!preset_mode) {
        goto end;
    }

    
    if(!cJSON_IsString(preset_mode))
    {
    goto end; //String
    }


    climate_set_preset_mode_request_local_var = climate_set_preset_mode_request_create (
        entity_id && !cJSON_IsNull(entity_id) ? strdup(entity_id->valuestring) : NULL,
        strdup(preset_mode->valuestring)
        );

    return climate_set_preset_mode_request_local_var;
end:
    return NULL;

}


void climate_set_preset_mode_request_free_list(list_t *climate_set_preset_mode_request_list) {
    listEntry_t *listEntry;

    if(NULL == climate_set_preset_mode_request_list){
        return ;
    }

    list_ForEach(listEntry, climate_set_preset_mode_request_list) {
        climate_set_preset_mode_request_t *climate_set_preset_mode_request = listEntry->data;
        if (!climate_set_preset_mode_request)
            continue;

        climate_set_preset_mode_request_free(climate_set_preset_mode_request);
    }

    list_freeList(climate_set_preset_mode_request_list);
}
