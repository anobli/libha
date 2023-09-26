#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "climate_set_temperature_request.h"



climate_set_temperature_request_t *climate_set_temperature_request_create(
    char *entity_id,
    int temperature,
    int target_temp_high,
    int target_temp_low,
    char *hvac_mode
    ) {
    climate_set_temperature_request_t *climate_set_temperature_request_local_var = malloc(sizeof(climate_set_temperature_request_t));
    if (!climate_set_temperature_request_local_var) {
        return NULL;
    }
    climate_set_temperature_request_local_var->entity_id = entity_id;
    climate_set_temperature_request_local_var->temperature = temperature;
    climate_set_temperature_request_local_var->target_temp_high = target_temp_high;
    climate_set_temperature_request_local_var->target_temp_low = target_temp_low;
    climate_set_temperature_request_local_var->hvac_mode = hvac_mode;

    return climate_set_temperature_request_local_var;
}


void climate_set_temperature_request_free(climate_set_temperature_request_t *climate_set_temperature_request) {
    if(NULL == climate_set_temperature_request){
        return ;
    }
    listEntry_t *listEntry;
    if (climate_set_temperature_request->entity_id) {
        free(climate_set_temperature_request->entity_id);
        climate_set_temperature_request->entity_id = NULL;
    }
    if (climate_set_temperature_request->hvac_mode) {
        free(climate_set_temperature_request->hvac_mode);
        climate_set_temperature_request->hvac_mode = NULL;
    }
    free(climate_set_temperature_request);
}

cJSON *climate_set_temperature_request_convertToJSON(climate_set_temperature_request_t *climate_set_temperature_request) {
    cJSON *item = cJSON_CreateObject();

    // climate_set_temperature_request->entity_id
    if(climate_set_temperature_request->entity_id) {
    if(cJSON_AddStringToObject(item, "entity_id", climate_set_temperature_request->entity_id) == NULL) {
    goto fail; //String
    }
    }


    // climate_set_temperature_request->temperature
    if(climate_set_temperature_request->temperature) {
    if(cJSON_AddNumberToObject(item, "temperature", climate_set_temperature_request->temperature) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_set_temperature_request->target_temp_high
    if(climate_set_temperature_request->target_temp_high) {
    if(cJSON_AddNumberToObject(item, "target_temp_high", climate_set_temperature_request->target_temp_high) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_set_temperature_request->target_temp_low
    if(climate_set_temperature_request->target_temp_low) {
    if(cJSON_AddNumberToObject(item, "target_temp_low", climate_set_temperature_request->target_temp_low) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_set_temperature_request->hvac_mode
    if(climate_set_temperature_request->hvac_mode) {
    if(cJSON_AddStringToObject(item, "hvac_mode", climate_set_temperature_request->hvac_mode) == NULL) {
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

climate_set_temperature_request_t *climate_set_temperature_request_parseFromJSON(cJSON *climate_set_temperature_requestJSON){

    climate_set_temperature_request_t *climate_set_temperature_request_local_var = NULL;

    // climate_set_temperature_request->entity_id
    cJSON *entity_id = cJSON_GetObjectItemCaseSensitive(climate_set_temperature_requestJSON, "entity_id");
    if (entity_id) { 
    if(!cJSON_IsString(entity_id) && !cJSON_IsNull(entity_id))
    {
    goto end; //String
    }
    }

    // climate_set_temperature_request->temperature
    cJSON *temperature = cJSON_GetObjectItemCaseSensitive(climate_set_temperature_requestJSON, "temperature");
    if (temperature) { 
    if(!cJSON_IsNumber(temperature))
    {
    goto end; //Numeric
    }
    }

    // climate_set_temperature_request->target_temp_high
    cJSON *target_temp_high = cJSON_GetObjectItemCaseSensitive(climate_set_temperature_requestJSON, "target_temp_high");
    if (target_temp_high) { 
    if(!cJSON_IsNumber(target_temp_high))
    {
    goto end; //Numeric
    }
    }

    // climate_set_temperature_request->target_temp_low
    cJSON *target_temp_low = cJSON_GetObjectItemCaseSensitive(climate_set_temperature_requestJSON, "target_temp_low");
    if (target_temp_low) { 
    if(!cJSON_IsNumber(target_temp_low))
    {
    goto end; //Numeric
    }
    }

    // climate_set_temperature_request->hvac_mode
    cJSON *hvac_mode = cJSON_GetObjectItemCaseSensitive(climate_set_temperature_requestJSON, "hvac_mode");
    if (hvac_mode) { 
    if(!cJSON_IsString(hvac_mode) && !cJSON_IsNull(hvac_mode))
    {
    goto end; //String
    }
    }


    climate_set_temperature_request_local_var = climate_set_temperature_request_create (
        entity_id && !cJSON_IsNull(entity_id) ? strdup(entity_id->valuestring) : NULL,
        temperature ? temperature->valuedouble : 0,
        target_temp_high ? target_temp_high->valuedouble : 0,
        target_temp_low ? target_temp_low->valuedouble : 0,
        hvac_mode && !cJSON_IsNull(hvac_mode) ? strdup(hvac_mode->valuestring) : NULL
        );

    return climate_set_temperature_request_local_var;
end:
    return NULL;

}


void climate_set_temperature_request_free_list(list_t *climate_set_temperature_request_list) {
    listEntry_t *listEntry;

    if(NULL == climate_set_temperature_request_list){
        return ;
    }

    list_ForEach(listEntry, climate_set_temperature_request_list) {
        climate_set_temperature_request_t *climate_set_temperature_request = listEntry->data;
        if (!climate_set_temperature_request)
            continue;

        climate_set_temperature_request_free(climate_set_temperature_request);
    }

    list_freeList(climate_set_temperature_request_list);
}
