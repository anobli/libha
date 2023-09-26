#include <stdlib.h>
#include <stdio.h>
#include "../include/apiClient.h"
#include "../include/list.h"
#include "../external/cJSON.h"
#include "../include/keyValuePair.h"
#include "../include/binary.h"
#include "../model/climate_set_aux_heat_request.h"
#include "../model/climate_set_fan_mode_request.h"
#include "../model/climate_set_humidity_request.h"
#include "../model/climate_set_hvac_mode_request.h"
#include "../model/climate_set_preset_mode_request.h"
#include "../model/climate_set_swing_mode_request.h"
#include "../model/climate_set_temperature_request.h"
#include "../model/climate_state.h"
#include "../model/config.h"
#include "../model/event.h"
#include "../model/service.h"
#include "../model/services_request.h"
#include "../model/state.h"
#include "../model/status.h"


// Turn auxiliary heater on/off for climate device
//
list_t*
DefaultAPI_climateSetAuxHeat(apiClient_t *apiClient, climate_set_aux_heat_request_t * climate_set_aux_heat_request );


// Set target humidity of climate device
//
list_t*
DefaultAPI_climateSetFanMode(apiClient_t *apiClient, climate_set_fan_mode_request_t * climate_set_fan_mode_request );


// Set target humidity of climate device
//
list_t*
DefaultAPI_climateSetHumidity(apiClient_t *apiClient, climate_set_humidity_request_t * climate_set_humidity_request );


// Set climate device’s HVAC mode
//
list_t*
DefaultAPI_climateSetHvacMode(apiClient_t *apiClient, climate_set_hvac_mode_request_t * climate_set_hvac_mode_request );


// Set preset mode for climate device.
//
list_t*
DefaultAPI_climateSetPresetMode(apiClient_t *apiClient, climate_set_preset_mode_request_t * climate_set_preset_mode_request );


// Set swing operation mode for climate device
//
list_t*
DefaultAPI_climateSetSwingMode(apiClient_t *apiClient, climate_set_swing_mode_request_t * climate_set_swing_mode_request );


// Set target temperature of climate device
//
list_t*
DefaultAPI_climateSetTemperature(apiClient_t *apiClient, climate_set_temperature_request_t * climate_set_temperature_request );


// Turn climate device off. This is only supported if the climate device has the HVAC mode off.
//
list_t*
DefaultAPI_climateTurnOff(apiClient_t *apiClient, services_request_t * services_request );


// Turn climate device on. This is only supported if the climate device supports being turned off.
//
list_t*
DefaultAPI_climateTurnOn(apiClient_t *apiClient, services_request_t * services_request );


// Retrieve all errors logged during the current session of Home Assistant as a plaintext response.
//
char*
DefaultAPI_getErrorLog(apiClient_t *apiClient);


// Returns a state object for specified entity_id. Returns 404 if not found.
//
climate_state_t*
DefaultAPI_hassClimateState(apiClient_t *apiClient, char * entity_id );


// Returns the current configuration as JSON.
//
config_t*
DefaultAPI_hassConfig(apiClient_t *apiClient);


// Returns an array of event objects. Each event object contains event name and listener count.
//
list_t*
DefaultAPI_hassEvents(apiClient_t *apiClient);


// Returns an array of service objects. Each object contains the domain and which services it contains.
//
list_t*
DefaultAPI_hassServices(apiClient_t *apiClient);


// Returns a state object for specified entity_id. Returns 404 if not found.
//
state_t*
DefaultAPI_hassState(apiClient_t *apiClient, char * entity_id );


// Returns an array of state objects. Each state has the following attributes: entity_id, state, last_changed and attributes.
//
list_t*
DefaultAPI_hassStates(apiClient_t *apiClient);


// Returns a message if the API is up and running.
//
status_t*
DefaultAPI_hassStatus(apiClient_t *apiClient);


// Calls a service within a specific domain. Will return when the service has been executed or after 10 seconds, whichever comes first.
//
list_t*
DefaultAPI_services(apiClient_t *apiClient, char * domain , char * service , services_request_t * services_request );


