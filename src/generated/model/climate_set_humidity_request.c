#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "climate_set_humidity_request.h"



climate_set_humidity_request_t *climate_set_humidity_request_create(
    char *entity_id,
    int humidity
    ) {
    climate_set_humidity_request_t *climate_set_humidity_request_local_var = malloc(sizeof(climate_set_humidity_request_t));
    if (!climate_set_humidity_request_local_var) {
        return NULL;
    }
    climate_set_humidity_request_local_var->entity_id = entity_id;
    climate_set_humidity_request_local_var->humidity = humidity;

    return climate_set_humidity_request_local_var;
}


void climate_set_humidity_request_free(climate_set_humidity_request_t *climate_set_humidity_request) {
    if(NULL == climate_set_humidity_request){
        return ;
    }
    listEntry_t *listEntry;
    if (climate_set_humidity_request->entity_id) {
        free(climate_set_humidity_request->entity_id);
        climate_set_humidity_request->entity_id = NULL;
    }
    free(climate_set_humidity_request);
}

cJSON *climate_set_humidity_request_convertToJSON(climate_set_humidity_request_t *climate_set_humidity_request) {
    cJSON *item = cJSON_CreateObject();

    // climate_set_humidity_request->entity_id
    if(climate_set_humidity_request->entity_id) {
    if(cJSON_AddStringToObject(item, "entity_id", climate_set_humidity_request->entity_id) == NULL) {
    goto fail; //String
    }
    }


    // climate_set_humidity_request->humidity
    if (!climate_set_humidity_request->humidity) {
        goto fail;
    }
    if(cJSON_AddNumberToObject(item, "humidity", climate_set_humidity_request->humidity) == NULL) {
    goto fail; //Numeric
    }

    return item;
fail:
    if (item) {
        cJSON_Delete(item);
    }
    return NULL;
}

climate_set_humidity_request_t *climate_set_humidity_request_parseFromJSON(cJSON *climate_set_humidity_requestJSON){

    climate_set_humidity_request_t *climate_set_humidity_request_local_var = NULL;

    // climate_set_humidity_request->entity_id
    cJSON *entity_id = cJSON_GetObjectItemCaseSensitive(climate_set_humidity_requestJSON, "entity_id");
    if (entity_id) { 
    if(!cJSON_IsString(entity_id) && !cJSON_IsNull(entity_id))
    {
    goto end; //String
    }
    }

    // climate_set_humidity_request->humidity
    cJSON *humidity = cJSON_GetObjectItemCaseSensitive(climate_set_humidity_requestJSON, "humidity");
    if (!humidity) {
        goto end;
    }

    
    if(!cJSON_IsNumber(humidity))
    {
    goto end; //Numeric
    }


    climate_set_humidity_request_local_var = climate_set_humidity_request_create (
        entity_id && !cJSON_IsNull(entity_id) ? strdup(entity_id->valuestring) : NULL,
        humidity->valuedouble
        );

    return climate_set_humidity_request_local_var;
end:
    return NULL;

}


void climate_set_humidity_request_free_list(list_t *climate_set_humidity_request_list) {
    listEntry_t *listEntry;

    if(NULL == climate_set_humidity_request_list){
        return ;
    }

    list_ForEach(listEntry, climate_set_humidity_request_list) {
        climate_set_humidity_request_t *climate_set_humidity_request = listEntry->data;
        if (!climate_set_humidity_request)
            continue;

        climate_set_humidity_request_free(climate_set_humidity_request);
    }

    list_freeList(climate_set_humidity_request_list);
}
