#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "attribute.h"



attribute_t *attribute_create(
    char *friendly_name
    ) {
    attribute_t *attribute_local_var = malloc(sizeof(attribute_t));
    if (!attribute_local_var) {
        return NULL;
    }
    attribute_local_var->friendly_name = friendly_name;

    return attribute_local_var;
}


void attribute_free(attribute_t *attribute) {
    if(NULL == attribute){
        return ;
    }
    listEntry_t *listEntry;
    if (attribute->friendly_name) {
        free(attribute->friendly_name);
        attribute->friendly_name = NULL;
    }
    free(attribute);
}

cJSON *attribute_convertToJSON(attribute_t *attribute) {
    cJSON *item = cJSON_CreateObject();

    // attribute->friendly_name
    if (!attribute->friendly_name) {
        goto fail;
    }
    if(cJSON_AddStringToObject(item, "friendly_name", attribute->friendly_name) == NULL) {
    goto fail; //String
    }

    return item;
fail:
    if (item) {
        cJSON_Delete(item);
    }
    return NULL;
}

attribute_t *attribute_parseFromJSON(cJSON *attributeJSON){

    attribute_t *attribute_local_var = NULL;

    // attribute->friendly_name
    cJSON *friendly_name = cJSON_GetObjectItemCaseSensitive(attributeJSON, "friendly_name");
    if (!friendly_name) {
        goto end;
    }

    
    if(!cJSON_IsString(friendly_name))
    {
    goto end; //String
    }


    attribute_local_var = attribute_create (
        strdup(friendly_name->valuestring)
        );

    return attribute_local_var;
end:
    return NULL;

}


void attribute_free_list(list_t *attribute_list) {
    listEntry_t *listEntry;

    if(NULL == attribute_list){
        return ;
    }

    list_ForEach(listEntry, attribute_list) {
        attribute_t *attribute = listEntry->data;
        if (!attribute)
            continue;

        attribute_free(attribute);
    }

    list_freeList(attribute_list);
}
