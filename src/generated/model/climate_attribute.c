#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "climate_attribute.h"



climate_attribute_t *climate_attribute_create(
    char *friendly_name,
    list_t *hvac_modes,
    int min_temp,
    int max_temp,
    int current_temperature,
    int temperature,
    char *fan_mode,
    list_t *fan_modes,
    int target_temp_step,
    char *hvac_action,
    int supported_features
    ) {
    climate_attribute_t *climate_attribute_local_var = malloc(sizeof(climate_attribute_t));
    if (!climate_attribute_local_var) {
        return NULL;
    }
    climate_attribute_local_var->friendly_name = friendly_name;
    climate_attribute_local_var->hvac_modes = hvac_modes;
    climate_attribute_local_var->min_temp = min_temp;
    climate_attribute_local_var->max_temp = max_temp;
    climate_attribute_local_var->current_temperature = current_temperature;
    climate_attribute_local_var->temperature = temperature;
    climate_attribute_local_var->fan_mode = fan_mode;
    climate_attribute_local_var->fan_modes = fan_modes;
    climate_attribute_local_var->target_temp_step = target_temp_step;
    climate_attribute_local_var->hvac_action = hvac_action;
    climate_attribute_local_var->supported_features = supported_features;

    return climate_attribute_local_var;
}


void climate_attribute_free(climate_attribute_t *climate_attribute) {
    if(NULL == climate_attribute){
        return ;
    }
    listEntry_t *listEntry;
    if (climate_attribute->friendly_name) {
        free(climate_attribute->friendly_name);
        climate_attribute->friendly_name = NULL;
    }
    if (climate_attribute->hvac_modes) {
        list_ForEach(listEntry, climate_attribute->hvac_modes) {
            free(listEntry->data);
        }
        list_freeList(climate_attribute->hvac_modes);
        climate_attribute->hvac_modes = NULL;
    }
    if (climate_attribute->fan_mode) {
        free(climate_attribute->fan_mode);
        climate_attribute->fan_mode = NULL;
    }
    if (climate_attribute->fan_modes) {
        list_ForEach(listEntry, climate_attribute->fan_modes) {
            free(listEntry->data);
        }
        list_freeList(climate_attribute->fan_modes);
        climate_attribute->fan_modes = NULL;
    }
    if (climate_attribute->hvac_action) {
        free(climate_attribute->hvac_action);
        climate_attribute->hvac_action = NULL;
    }
    free(climate_attribute);
}

cJSON *climate_attribute_convertToJSON(climate_attribute_t *climate_attribute) {
    cJSON *item = cJSON_CreateObject();

    // climate_attribute->friendly_name
    if (!climate_attribute->friendly_name) {
        goto fail;
    }
    if(cJSON_AddStringToObject(item, "friendly_name", climate_attribute->friendly_name) == NULL) {
    goto fail; //String
    }


    // climate_attribute->hvac_modes
    if(climate_attribute->hvac_modes) {
    cJSON *hvac_modes = cJSON_AddArrayToObject(item, "hvac_modes");
    if(hvac_modes == NULL) {
        goto fail; //primitive container
    }

    listEntry_t *hvac_modesListEntry;
    list_ForEach(hvac_modesListEntry, climate_attribute->hvac_modes) {
    if(cJSON_AddStringToObject(hvac_modes, "", (char*)hvac_modesListEntry->data) == NULL)
    {
        goto fail;
    }
    }
    }


    // climate_attribute->min_temp
    if(climate_attribute->min_temp) {
    if(cJSON_AddNumberToObject(item, "min_temp", climate_attribute->min_temp) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_attribute->max_temp
    if(climate_attribute->max_temp) {
    if(cJSON_AddNumberToObject(item, "max_temp", climate_attribute->max_temp) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_attribute->current_temperature
    if(climate_attribute->current_temperature) {
    if(cJSON_AddNumberToObject(item, "current_temperature", climate_attribute->current_temperature) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_attribute->temperature
    if(climate_attribute->temperature) {
    if(cJSON_AddNumberToObject(item, "temperature", climate_attribute->temperature) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_attribute->fan_mode
    if(climate_attribute->fan_mode) {
    if(cJSON_AddStringToObject(item, "fan_mode", climate_attribute->fan_mode) == NULL) {
    goto fail; //String
    }
    }


    // climate_attribute->fan_modes
    if(climate_attribute->fan_modes) {
    cJSON *fan_modes = cJSON_AddArrayToObject(item, "fan_modes");
    if(fan_modes == NULL) {
        goto fail; //primitive container
    }

    listEntry_t *fan_modesListEntry;
    list_ForEach(fan_modesListEntry, climate_attribute->fan_modes) {
    if(cJSON_AddStringToObject(fan_modes, "", (char*)fan_modesListEntry->data) == NULL)
    {
        goto fail;
    }
    }
    }


    // climate_attribute->target_temp_step
    if(climate_attribute->target_temp_step) {
    if(cJSON_AddNumberToObject(item, "target_temp_step", climate_attribute->target_temp_step) == NULL) {
    goto fail; //Numeric
    }
    }


    // climate_attribute->hvac_action
    if(climate_attribute->hvac_action) {
    if(cJSON_AddStringToObject(item, "hvac_action", climate_attribute->hvac_action) == NULL) {
    goto fail; //String
    }
    }


    // climate_attribute->supported_features
    if(climate_attribute->supported_features) {
    if(cJSON_AddNumberToObject(item, "supported_features", climate_attribute->supported_features) == NULL) {
    goto fail; //Numeric
    }
    }

    return item;
fail:
    if (item) {
        cJSON_Delete(item);
    }
    return NULL;
}

climate_attribute_t *climate_attribute_parseFromJSON(cJSON *climate_attributeJSON){

    climate_attribute_t *climate_attribute_local_var = NULL;

    // define the local list for climate_attribute->hvac_modes
    list_t *hvac_modesList = NULL;

    // define the local list for climate_attribute->fan_modes
    list_t *fan_modesList = NULL;

    // climate_attribute->friendly_name
    cJSON *friendly_name = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "friendly_name");
    if (!friendly_name) {
        goto end;
    }

    
    if(!cJSON_IsString(friendly_name))
    {
    goto end; //String
    }

    // climate_attribute->hvac_modes
    cJSON *hvac_modes = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "hvac_modes");
    if (hvac_modes) { 
    cJSON *hvac_modes_local = NULL;
    if(!cJSON_IsArray(hvac_modes)) {
        goto end;//primitive container
    }
    hvac_modesList = list_createList();

    cJSON_ArrayForEach(hvac_modes_local, hvac_modes)
    {
        if(!cJSON_IsString(hvac_modes_local))
        {
            goto end;
        }
        list_addElement(hvac_modesList , strdup(hvac_modes_local->valuestring));
    }
    }

    // climate_attribute->min_temp
    cJSON *min_temp = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "min_temp");
    if (min_temp) { 
    if(!cJSON_IsNumber(min_temp))
    {
    goto end; //Numeric
    }
    }

    // climate_attribute->max_temp
    cJSON *max_temp = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "max_temp");
    if (max_temp) { 
    if(!cJSON_IsNumber(max_temp))
    {
    goto end; //Numeric
    }
    }

    // climate_attribute->current_temperature
    cJSON *current_temperature = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "current_temperature");
    if (current_temperature) { 
    if(!cJSON_IsNumber(current_temperature))
    {
    goto end; //Numeric
    }
    }

    // climate_attribute->temperature
    cJSON *temperature = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "temperature");
    if (temperature) { 
    if(!cJSON_IsNumber(temperature))
    {
    goto end; //Numeric
    }
    }

    // climate_attribute->fan_mode
    cJSON *fan_mode = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "fan_mode");
    if (fan_mode) { 
    if(!cJSON_IsString(fan_mode) && !cJSON_IsNull(fan_mode))
    {
    goto end; //String
    }
    }

    // climate_attribute->fan_modes
    cJSON *fan_modes = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "fan_modes");
    if (fan_modes) { 
    cJSON *fan_modes_local = NULL;
    if(!cJSON_IsArray(fan_modes)) {
        goto end;//primitive container
    }
    fan_modesList = list_createList();

    cJSON_ArrayForEach(fan_modes_local, fan_modes)
    {
        if(!cJSON_IsString(fan_modes_local))
        {
            goto end;
        }
        list_addElement(fan_modesList , strdup(fan_modes_local->valuestring));
    }
    }

    // climate_attribute->target_temp_step
    cJSON *target_temp_step = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "target_temp_step");
    if (target_temp_step) { 
    if(!cJSON_IsNumber(target_temp_step))
    {
    goto end; //Numeric
    }
    }

    // climate_attribute->hvac_action
    cJSON *hvac_action = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "hvac_action");
    if (hvac_action) { 
    if(!cJSON_IsString(hvac_action) && !cJSON_IsNull(hvac_action))
    {
    goto end; //String
    }
    }

    // climate_attribute->supported_features
    cJSON *supported_features = cJSON_GetObjectItemCaseSensitive(climate_attributeJSON, "supported_features");
    if (supported_features) { 
    if(!cJSON_IsNumber(supported_features))
    {
    goto end; //Numeric
    }
    }


    climate_attribute_local_var = climate_attribute_create (
        strdup(friendly_name->valuestring),
        hvac_modes ? hvac_modesList : NULL,
        min_temp ? min_temp->valuedouble : 0,
        max_temp ? max_temp->valuedouble : 0,
        current_temperature ? current_temperature->valuedouble : 0,
        temperature ? temperature->valuedouble : 0,
        fan_mode && !cJSON_IsNull(fan_mode) ? strdup(fan_mode->valuestring) : NULL,
        fan_modes ? fan_modesList : NULL,
        target_temp_step ? target_temp_step->valuedouble : 0,
        hvac_action && !cJSON_IsNull(hvac_action) ? strdup(hvac_action->valuestring) : NULL,
        supported_features ? supported_features->valuedouble : 0
        );

    return climate_attribute_local_var;
end:
    if (hvac_modesList) {
        listEntry_t *listEntry = NULL;
        list_ForEach(listEntry, hvac_modesList) {
            free(listEntry->data);
            listEntry->data = NULL;
        }
        list_freeList(hvac_modesList);
        hvac_modesList = NULL;
    }
    if (fan_modesList) {
        listEntry_t *listEntry = NULL;
        list_ForEach(listEntry, fan_modesList) {
            free(listEntry->data);
            listEntry->data = NULL;
        }
        list_freeList(fan_modesList);
        fan_modesList = NULL;
    }
    return NULL;

}


void climate_attribute_free_list(list_t *climate_attribute_list) {
    listEntry_t *listEntry;

    if(NULL == climate_attribute_list){
        return ;
    }

    list_ForEach(listEntry, climate_attribute_list) {
        climate_attribute_t *climate_attribute = listEntry->data;
        if (!climate_attribute)
            continue;

        climate_attribute_free(climate_attribute);
    }

    list_freeList(climate_attribute_list);
}
