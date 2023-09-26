# DefaultAPI

All URIs are relative to *http://homeassistant.local*

Method | HTTP request | Description
------------- | ------------- | -------------
[**DefaultAPI_climateSetAuxHeat**](DefaultAPI.md#DefaultAPI_climateSetAuxHeat) | **POST** /api/services/climate/set_aux_heat | Turn auxiliary heater on/off for climate device
[**DefaultAPI_climateSetFanMode**](DefaultAPI.md#DefaultAPI_climateSetFanMode) | **POST** /api/services/climate/set_fan_mode | Set target humidity of climate device
[**DefaultAPI_climateSetHumidity**](DefaultAPI.md#DefaultAPI_climateSetHumidity) | **POST** /api/services/climate/set_humidity | Set target humidity of climate device
[**DefaultAPI_climateSetHvacMode**](DefaultAPI.md#DefaultAPI_climateSetHvacMode) | **POST** /api/services/climate/set_hvac_mode | Set climate device’s HVAC mode
[**DefaultAPI_climateSetPresetMode**](DefaultAPI.md#DefaultAPI_climateSetPresetMode) | **POST** /api/services/climate/set_preset_mode | Set preset mode for climate device.
[**DefaultAPI_climateSetSwingMode**](DefaultAPI.md#DefaultAPI_climateSetSwingMode) | **POST** /api/services/climate/set_swing_mode | Set swing operation mode for climate device
[**DefaultAPI_climateSetTemperature**](DefaultAPI.md#DefaultAPI_climateSetTemperature) | **POST** /api/services/climate/set_temperature | Set target temperature of climate device
[**DefaultAPI_climateTurnOff**](DefaultAPI.md#DefaultAPI_climateTurnOff) | **POST** /api/services/climate/turn_off | Turn climate device off. This is only supported if the climate device has the HVAC mode off.
[**DefaultAPI_climateTurnOn**](DefaultAPI.md#DefaultAPI_climateTurnOn) | **POST** /api/services/climate/turn_on | Turn climate device on. This is only supported if the climate device supports being turned off.
[**DefaultAPI_getErrorLog**](DefaultAPI.md#DefaultAPI_getErrorLog) | **GET** /api/error_log | Retrieve all errors logged during the current session of Home Assistant as a plaintext response.
[**DefaultAPI_hassClimateState**](DefaultAPI.md#DefaultAPI_hassClimateState) | **GET** /api/states/climate.{entity_id} | Returns a state object for specified entity_id. Returns 404 if not found.
[**DefaultAPI_hassConfig**](DefaultAPI.md#DefaultAPI_hassConfig) | **GET** /api/config | Returns the current configuration as JSON.
[**DefaultAPI_hassEvents**](DefaultAPI.md#DefaultAPI_hassEvents) | **GET** /api/events | Returns an array of event objects. Each event object contains event name and listener count.
[**DefaultAPI_hassServices**](DefaultAPI.md#DefaultAPI_hassServices) | **GET** /api/services | Returns an array of service objects. Each object contains the domain and which services it contains.
[**DefaultAPI_hassState**](DefaultAPI.md#DefaultAPI_hassState) | **GET** /api/states/{entity_id} | Returns a state object for specified entity_id. Returns 404 if not found.
[**DefaultAPI_hassStates**](DefaultAPI.md#DefaultAPI_hassStates) | **GET** /api/states | Returns an array of state objects. Each state has the following attributes: entity_id, state, last_changed and attributes.
[**DefaultAPI_hassStatus**](DefaultAPI.md#DefaultAPI_hassStatus) | **GET** /api/ | Returns a message if the API is up and running.
[**DefaultAPI_services**](DefaultAPI.md#DefaultAPI_services) | **POST** /api/services/{domain}/{service} | Calls a service within a specific domain. Will return when the service has been executed or after 10 seconds, whichever comes first.


# **DefaultAPI_climateSetAuxHeat**
```c
// Turn auxiliary heater on/off for climate device
//
list_t* DefaultAPI_climateSetAuxHeat(apiClient_t *apiClient, climate_set_aux_heat_request_t * climate_set_aux_heat_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**climate_set_aux_heat_request** | **[climate_set_aux_heat_request_t](climate_set_aux_heat_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateSetFanMode**
```c
// Set target humidity of climate device
//
list_t* DefaultAPI_climateSetFanMode(apiClient_t *apiClient, climate_set_fan_mode_request_t * climate_set_fan_mode_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**climate_set_fan_mode_request** | **[climate_set_fan_mode_request_t](climate_set_fan_mode_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateSetHumidity**
```c
// Set target humidity of climate device
//
list_t* DefaultAPI_climateSetHumidity(apiClient_t *apiClient, climate_set_humidity_request_t * climate_set_humidity_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**climate_set_humidity_request** | **[climate_set_humidity_request_t](climate_set_humidity_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateSetHvacMode**
```c
// Set climate device’s HVAC mode
//
list_t* DefaultAPI_climateSetHvacMode(apiClient_t *apiClient, climate_set_hvac_mode_request_t * climate_set_hvac_mode_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**climate_set_hvac_mode_request** | **[climate_set_hvac_mode_request_t](climate_set_hvac_mode_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateSetPresetMode**
```c
// Set preset mode for climate device.
//
list_t* DefaultAPI_climateSetPresetMode(apiClient_t *apiClient, climate_set_preset_mode_request_t * climate_set_preset_mode_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**climate_set_preset_mode_request** | **[climate_set_preset_mode_request_t](climate_set_preset_mode_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateSetSwingMode**
```c
// Set swing operation mode for climate device
//
list_t* DefaultAPI_climateSetSwingMode(apiClient_t *apiClient, climate_set_swing_mode_request_t * climate_set_swing_mode_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**climate_set_swing_mode_request** | **[climate_set_swing_mode_request_t](climate_set_swing_mode_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateSetTemperature**
```c
// Set target temperature of climate device
//
list_t* DefaultAPI_climateSetTemperature(apiClient_t *apiClient, climate_set_temperature_request_t * climate_set_temperature_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**climate_set_temperature_request** | **[climate_set_temperature_request_t](climate_set_temperature_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateTurnOff**
```c
// Turn climate device off. This is only supported if the climate device has the HVAC mode off.
//
list_t* DefaultAPI_climateTurnOff(apiClient_t *apiClient, services_request_t * services_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**services_request** | **[services_request_t](services_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_climateTurnOn**
```c
// Turn climate device on. This is only supported if the climate device supports being turned off.
//
list_t* DefaultAPI_climateTurnOn(apiClient_t *apiClient, services_request_t * services_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**services_request** | **[services_request_t](services_request.md) \*** |  | [optional] 

### Return type

[list_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_getErrorLog**
```c
// Retrieve all errors logged during the current session of Home Assistant as a plaintext response.
//
char* DefaultAPI_getErrorLog(apiClient_t *apiClient);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |

### Return type

char*



### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: plain/text

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_hassClimateState**
```c
// Returns a state object for specified entity_id. Returns 404 if not found.
//
climate_state_t* DefaultAPI_hassClimateState(apiClient_t *apiClient, char * entity_id);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**entity_id** | **char \*** | entity ID | 

### Return type

[climate_state_t](climate_state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_hassConfig**
```c
// Returns the current configuration as JSON.
//
config_t* DefaultAPI_hassConfig(apiClient_t *apiClient);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |

### Return type

[config_t](config.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_hassEvents**
```c
// Returns an array of event objects. Each event object contains event name and listener count.
//
list_t* DefaultAPI_hassEvents(apiClient_t *apiClient);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |

### Return type

[list_t](event.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_hassServices**
```c
// Returns an array of service objects. Each object contains the domain and which services it contains.
//
list_t* DefaultAPI_hassServices(apiClient_t *apiClient);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |

### Return type

[list_t](service.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_hassState**
```c
// Returns a state object for specified entity_id. Returns 404 if not found.
//
state_t* DefaultAPI_hassState(apiClient_t *apiClient, char * entity_id);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**entity_id** | **char \*** | entity ID | 

### Return type

[state_t](state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_hassStates**
```c
// Returns an array of state objects. Each state has the following attributes: entity_id, state, last_changed and attributes.
//
list_t* DefaultAPI_hassStates(apiClient_t *apiClient);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |

### Return type

[list_t](state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_hassStatus**
```c
// Returns a message if the API is up and running.
//
status_t* DefaultAPI_hassStatus(apiClient_t *apiClient);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |

### Return type

[status_t](status.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: Not defined
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

# **DefaultAPI_services**
```c
// Calls a service within a specific domain. Will return when the service has been executed or after 10 seconds, whichever comes first.
//
list_t* DefaultAPI_services(apiClient_t *apiClient, char * domain, char * service, services_request_t * services_request);
```

### Parameters
Name | Type | Description  | Notes
------------- | ------------- | ------------- | -------------
**apiClient** | **apiClient_t \*** | context containing the client configuration |
**domain** | **char \*** | domain | 
**service** | **char \*** | service | 
**services_request** | **[services_request_t](services_request.md) \*** |  | [optional] 

### Return type

[list_t](state.md) *


### Authorization

[bearerAuth](../README.md#bearerAuth)

### HTTP request headers

 - **Content-Type**: application/json
 - **Accept**: application/json

[[Back to top]](#) [[Back to API list]](../README.md#documentation-for-api-endpoints) [[Back to Model list]](../README.md#documentation-for-models) [[Back to README]](../README.md)

