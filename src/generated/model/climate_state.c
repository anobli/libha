#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "climate_state.h"



climate_state_t *climate_state_create(
    char *entity_id,
    char *state,
    climate_attribute_t *attributes,
    char *message
    ) {
    climate_state_t *climate_state_local_var = malloc(sizeof(climate_state_t));
    if (!climate_state_local_var) {
        return NULL;
    }
    climate_state_local_var->entity_id = entity_id;
    climate_state_local_var->state = state;
    climate_state_local_var->attributes = attributes;
    climate_state_local_var->message = message;

    return climate_state_local_var;
}


void climate_state_free(climate_state_t *climate_state) {
    if(NULL == climate_state){
        return ;
    }
    listEntry_t *listEntry;
    if (climate_state->entity_id) {
        free(climate_state->entity_id);
        climate_state->entity_id = NULL;
    }
    if (climate_state->state) {
        free(climate_state->state);
        climate_state->state = NULL;
    }
    if (climate_state->attributes) {
        climate_attribute_free(climate_state->attributes);
        climate_state->attributes = NULL;
    }
    if (climate_state->message) {
        free(climate_state->message);
        climate_state->message = NULL;
    }
    free(climate_state);
}

cJSON *climate_state_convertToJSON(climate_state_t *climate_state) {
    cJSON *item = cJSON_CreateObject();

    // climate_state->entity_id
    if (!climate_state->entity_id) {
        goto fail;
    }
    if(cJSON_AddStringToObject(item, "entity_id", climate_state->entity_id) == NULL) {
    goto fail; //String
    }


    // climate_state->state
    if (!climate_state->state) {
        goto fail;
    }
    if(cJSON_AddStringToObject(item, "state", climate_state->state) == NULL) {
    goto fail; //String
    }


    // climate_state->attributes
    if(climate_state->attributes) {
    cJSON *attributes_local_JSON = climate_attribute_convertToJSON(climate_state->attributes);
    if(attributes_local_JSON == NULL) {
    goto fail; //model
    }
    cJSON_AddItemToObject(item, "attributes", attributes_local_JSON);
    if(item->child == NULL) {
    goto fail;
    }
    }


    // climate_state->message
    if(climate_state->message) {
    if(cJSON_AddStringToObject(item, "message", climate_state->message) == NULL) {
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

climate_state_t *climate_state_parseFromJSON(cJSON *climate_stateJSON){

    climate_state_t *climate_state_local_var = NULL;

    // define the local variable for climate_state->attributes
    climate_attribute_t *attributes_local_nonprim = NULL;

    // climate_state->entity_id
    cJSON *entity_id = cJSON_GetObjectItemCaseSensitive(climate_stateJSON, "entity_id");
    if (!entity_id) {
        goto end;
    }

    
    if(!cJSON_IsString(entity_id))
    {
    goto end; //String
    }

    // climate_state->state
    cJSON *state = cJSON_GetObjectItemCaseSensitive(climate_stateJSON, "state");
    if (!state) {
        goto end;
    }

    
    if(!cJSON_IsString(state))
    {
    goto end; //String
    }

    // climate_state->attributes
    cJSON *attributes = cJSON_GetObjectItemCaseSensitive(climate_stateJSON, "attributes");
    if (attributes) { 
    attributes_local_nonprim = climate_attribute_parseFromJSON(attributes); //nonprimitive
    }

    // climate_state->message
    cJSON *message = cJSON_GetObjectItemCaseSensitive(climate_stateJSON, "message");
    if (message) { 
    if(!cJSON_IsString(message) && !cJSON_IsNull(message))
    {
    goto end; //String
    }
    }


    climate_state_local_var = climate_state_create (
        strdup(entity_id->valuestring),
        strdup(state->valuestring),
        attributes ? attributes_local_nonprim : NULL,
        message && !cJSON_IsNull(message) ? strdup(message->valuestring) : NULL
        );

    return climate_state_local_var;
end:
    if (attributes_local_nonprim) {
        climate_attribute_free(attributes_local_nonprim);
        attributes_local_nonprim = NULL;
    }
    return NULL;

}


void climate_state_free_list(list_t *climate_state_list) {
    listEntry_t *listEntry;

    if(NULL == climate_state_list){
        return ;
    }

    list_ForEach(listEntry, climate_state_list) {
        climate_state_t *climate_state = listEntry->data;
        if (!climate_state)
            continue;

        climate_state_free(climate_state);
    }

    list_freeList(climate_state_list);
}
