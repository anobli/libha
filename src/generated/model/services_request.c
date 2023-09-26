#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "services_request.h"



services_request_t *services_request_create(
    char *entity_id
    ) {
    services_request_t *services_request_local_var = malloc(sizeof(services_request_t));
    if (!services_request_local_var) {
        return NULL;
    }
    services_request_local_var->entity_id = entity_id;

    return services_request_local_var;
}


void services_request_free(services_request_t *services_request) {
    if(NULL == services_request){
        return ;
    }
    listEntry_t *listEntry;
    if (services_request->entity_id) {
        free(services_request->entity_id);
        services_request->entity_id = NULL;
    }
    free(services_request);
}

cJSON *services_request_convertToJSON(services_request_t *services_request) {
    cJSON *item = cJSON_CreateObject();

    // services_request->entity_id
    if(services_request->entity_id) {
    if(cJSON_AddStringToObject(item, "entity_id", services_request->entity_id) == NULL) {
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

services_request_t *services_request_parseFromJSON(cJSON *services_requestJSON){

    services_request_t *services_request_local_var = NULL;

    // services_request->entity_id
    cJSON *entity_id = cJSON_GetObjectItemCaseSensitive(services_requestJSON, "entity_id");
    if (entity_id) { 
    if(!cJSON_IsString(entity_id) && !cJSON_IsNull(entity_id))
    {
    goto end; //String
    }
    }


    services_request_local_var = services_request_create (
        entity_id && !cJSON_IsNull(entity_id) ? strdup(entity_id->valuestring) : NULL
        );

    return services_request_local_var;
end:
    return NULL;

}


void services_request_free_list(list_t *services_request_list) {
    listEntry_t *listEntry;

    if(NULL == services_request_list){
        return ;
    }

    list_ForEach(listEntry, services_request_list) {
        services_request_t *services_request = listEntry->data;
        if (!services_request)
            continue;

        services_request_free(services_request);
    }

    list_freeList(services_request_list);
}
