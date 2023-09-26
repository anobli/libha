#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "state.h"



state_t *state_create(
    char *entity_id,
    char *state,
    attribute_t *attributes,
    char *message
    ) {
    state_t *state_local_var = malloc(sizeof(state_t));
    if (!state_local_var) {
        return NULL;
    }
    state_local_var->entity_id = entity_id;
    state_local_var->state = state;
    state_local_var->attributes = attributes;
    state_local_var->message = message;

    return state_local_var;
}


void state_free(state_t *state) {
    if(NULL == state){
        return ;
    }
    listEntry_t *listEntry;
    if (state->entity_id) {
        free(state->entity_id);
        state->entity_id = NULL;
    }
    if (state->state) {
        free(state->state);
        state->state = NULL;
    }
    if (state->attributes) {
        attribute_free(state->attributes);
        state->attributes = NULL;
    }
    if (state->message) {
        free(state->message);
        state->message = NULL;
    }
    free(state);
}

cJSON *state_convertToJSON(state_t *state) {
    cJSON *item = cJSON_CreateObject();

    // state->entity_id
    if (!state->entity_id) {
        goto fail;
    }
    if(cJSON_AddStringToObject(item, "entity_id", state->entity_id) == NULL) {
    goto fail; //String
    }


    // state->state
    if (!state->state) {
        goto fail;
    }
    if(cJSON_AddStringToObject(item, "state", state->state) == NULL) {
    goto fail; //String
    }


    // state->attributes
    if(state->attributes) {
    cJSON *attributes_local_JSON = attribute_convertToJSON(state->attributes);
    if(attributes_local_JSON == NULL) {
    goto fail; //model
    }
    cJSON_AddItemToObject(item, "attributes", attributes_local_JSON);
    if(item->child == NULL) {
    goto fail;
    }
    }


    // state->message
    if(state->message) {
    if(cJSON_AddStringToObject(item, "message", state->message) == NULL) {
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

state_t *state_parseFromJSON(cJSON *stateJSON){

    state_t *state_local_var = NULL;

    // define the local variable for state->attributes
    attribute_t *attributes_local_nonprim = NULL;

    // state->entity_id
    cJSON *entity_id = cJSON_GetObjectItemCaseSensitive(stateJSON, "entity_id");
    if (!entity_id) {
        goto end;
    }

    
    if(!cJSON_IsString(entity_id))
    {
    goto end; //String
    }

    // state->state
    cJSON *state = cJSON_GetObjectItemCaseSensitive(stateJSON, "state");
    if (!state) {
        goto end;
    }

    
    if(!cJSON_IsString(state))
    {
    goto end; //String
    }

    // state->attributes
    cJSON *attributes = cJSON_GetObjectItemCaseSensitive(stateJSON, "attributes");
    if (attributes) { 
    attributes_local_nonprim = attribute_parseFromJSON(attributes); //nonprimitive
    }

    // state->message
    cJSON *message = cJSON_GetObjectItemCaseSensitive(stateJSON, "message");
    if (message) { 
    if(!cJSON_IsString(message) && !cJSON_IsNull(message))
    {
    goto end; //String
    }
    }


    state_local_var = state_create (
        strdup(entity_id->valuestring),
        strdup(state->valuestring),
        attributes ? attributes_local_nonprim : NULL,
        message && !cJSON_IsNull(message) ? strdup(message->valuestring) : NULL
        );

    return state_local_var;
end:
    if (attributes_local_nonprim) {
        attribute_free(attributes_local_nonprim);
        attributes_local_nonprim = NULL;
    }
    return NULL;

}


void state_free_list(list_t *state_list) {
    listEntry_t *listEntry;

    if(NULL == state_list){
        return ;
    }

    list_ForEach(listEntry, state_list) {
        state_t *state = listEntry->data;
        if (!state)
            continue;

        state_free(state);
    }

    list_freeList(state_list);
}
