#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "status.h"



status_t *status_create(
    char *message
    ) {
    status_t *status_local_var = malloc(sizeof(status_t));
    if (!status_local_var) {
        return NULL;
    }
    status_local_var->message = message;

    return status_local_var;
}


void status_free(status_t *status) {
    if(NULL == status){
        return ;
    }
    listEntry_t *listEntry;
    if (status->message) {
        free(status->message);
        status->message = NULL;
    }
    free(status);
}

cJSON *status_convertToJSON(status_t *status) {
    cJSON *item = cJSON_CreateObject();

    // status->message
    if(status->message) {
    if(cJSON_AddStringToObject(item, "message", status->message) == NULL) {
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

status_t *status_parseFromJSON(cJSON *statusJSON){

    status_t *status_local_var = NULL;

    // status->message
    cJSON *message = cJSON_GetObjectItemCaseSensitive(statusJSON, "message");
    if (message) { 
    if(!cJSON_IsString(message) && !cJSON_IsNull(message))
    {
    goto end; //String
    }
    }


    status_local_var = status_create (
        message && !cJSON_IsNull(message) ? strdup(message->valuestring) : NULL
        );

    return status_local_var;
end:
    return NULL;

}


void status_free_list(list_t *status_list) {
    listEntry_t *listEntry;

    if(NULL == status_list){
        return ;
    }

    list_ForEach(listEntry, status_list) {
        status_t *status = listEntry->data;
        if (!status)
            continue;

        status_free(status);
    }

    list_freeList(status_list);
}
