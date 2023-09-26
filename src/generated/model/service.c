#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "service.h"



service_t *service_create(
    char *domain,
    list_t *services
    ) {
    service_t *service_local_var = malloc(sizeof(service_t));
    if (!service_local_var) {
        return NULL;
    }
    service_local_var->domain = domain;
    service_local_var->services = services;

    return service_local_var;
}


void service_free(service_t *service) {
    if(NULL == service){
        return ;
    }
    listEntry_t *listEntry;
    if (service->domain) {
        free(service->domain);
        service->domain = NULL;
    }
    if (service->services) {
        list_ForEach(listEntry, service->services) {
            free(listEntry->data);
        }
        list_freeList(service->services);
        service->services = NULL;
    }
    free(service);
}

cJSON *service_convertToJSON(service_t *service) {
    cJSON *item = cJSON_CreateObject();

    // service->domain
    if(service->domain) {
    if(cJSON_AddStringToObject(item, "domain", service->domain) == NULL) {
    goto fail; //String
    }
    }


    // service->services
    if(service->services) {
    cJSON *services = cJSON_AddArrayToObject(item, "services");
    if(services == NULL) {
        goto fail; //primitive container
    }

    listEntry_t *servicesListEntry;
    list_ForEach(servicesListEntry, service->services) {
    if(cJSON_AddStringToObject(services, "", (char*)servicesListEntry->data) == NULL)
    {
        goto fail;
    }
    }
    }

    return item;
fail:
    if (item) {
        cJSON_Delete(item);
    }
    return NULL;
}

service_t *service_parseFromJSON(cJSON *serviceJSON){

    service_t *service_local_var = NULL;

    // define the local list for service->services
    list_t *servicesList = NULL;

    // service->domain
    cJSON *domain = cJSON_GetObjectItemCaseSensitive(serviceJSON, "domain");
    if (domain) { 
    if(!cJSON_IsString(domain) && !cJSON_IsNull(domain))
    {
    goto end; //String
    }
    }

    // service->services
    cJSON *services = cJSON_GetObjectItemCaseSensitive(serviceJSON, "services");
    if (services) { 
    cJSON *services_local = NULL;
    if(!cJSON_IsArray(services)) {
        goto end;//primitive container
    }
    servicesList = list_createList();

    cJSON_ArrayForEach(services_local, services)
    {
        if(!cJSON_IsString(services_local))
        {
            goto end;
        }
        list_addElement(servicesList , strdup(services_local->valuestring));
    }
    }


    service_local_var = service_create (
        domain && !cJSON_IsNull(domain) ? strdup(domain->valuestring) : NULL,
        services ? servicesList : NULL
        );

    return service_local_var;
end:
    if (servicesList) {
        listEntry_t *listEntry = NULL;
        list_ForEach(listEntry, servicesList) {
            free(listEntry->data);
            listEntry->data = NULL;
        }
        list_freeList(servicesList);
        servicesList = NULL;
    }
    return NULL;

}


void service_free_list(list_t *service_list) {
    listEntry_t *listEntry;

    if(NULL == service_list){
        return ;
    }

    list_ForEach(listEntry, service_list) {
        service_t *service = listEntry->data;
        if (!service)
            continue;

        service_free(service);
    }

    list_freeList(service_list);
}
