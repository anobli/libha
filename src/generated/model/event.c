#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "event.h"



event_t *event_create(
    char *event,
    int listener_count
    ) {
    event_t *event_local_var = malloc(sizeof(event_t));
    if (!event_local_var) {
        return NULL;
    }
    event_local_var->event = event;
    event_local_var->listener_count = listener_count;

    return event_local_var;
}


void event_free(event_t *event) {
    if(NULL == event){
        return ;
    }
    listEntry_t *listEntry;
    if (event->event) {
        free(event->event);
        event->event = NULL;
    }
    free(event);
}

cJSON *event_convertToJSON(event_t *event) {
    cJSON *item = cJSON_CreateObject();

    // event->event
    if(event->event) {
    if(cJSON_AddStringToObject(item, "event", event->event) == NULL) {
    goto fail; //String
    }
    }


    // event->listener_count
    if(event->listener_count) {
    if(cJSON_AddNumberToObject(item, "listener_count", event->listener_count) == NULL) {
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

event_t *event_parseFromJSON(cJSON *eventJSON){

    event_t *event_local_var = NULL;

    // event->event
    cJSON *event = cJSON_GetObjectItemCaseSensitive(eventJSON, "event");
    if (event) { 
    if(!cJSON_IsString(event) && !cJSON_IsNull(event))
    {
    goto end; //String
    }
    }

    // event->listener_count
    cJSON *listener_count = cJSON_GetObjectItemCaseSensitive(eventJSON, "listener_count");
    if (listener_count) { 
    if(!cJSON_IsNumber(listener_count))
    {
    goto end; //Numeric
    }
    }


    event_local_var = event_create (
        event && !cJSON_IsNull(event) ? strdup(event->valuestring) : NULL,
        listener_count ? listener_count->valuedouble : 0
        );

    return event_local_var;
end:
    return NULL;

}


void event_free_list(list_t *event_list) {
    listEntry_t *listEntry;

    if(NULL == event_list){
        return ;
    }

    list_ForEach(listEntry, event_list) {
        event_t *event = listEntry->data;
        if (!event)
            continue;

        event_free(event);
    }

    list_freeList(event_list);
}
