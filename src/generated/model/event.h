/*
 * event.h
 *
 * 
 */

#ifndef _event_H_
#define _event_H_

#include <string.h>
#include "../external/cJSON.h"
#include "../include/list.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"

typedef struct event_t event_t;




typedef struct event_t {
    char *event; // string
    int listener_count; //numeric

} event_t;

event_t *event_create(
    char *event,
    int listener_count
);

void event_free(event_t *event);

event_t *event_parseFromJSON(cJSON *eventJSON);

cJSON *event_convertToJSON(event_t *event);

void event_free_list(list_t *event_list);
#endif /* _event_H_ */

