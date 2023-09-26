#ifndef climate_set_temperature_request_TEST
#define climate_set_temperature_request_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define climate_set_temperature_request_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/climate_set_temperature_request.h"
climate_set_temperature_request_t* instantiate_climate_set_temperature_request(int include_optional);



climate_set_temperature_request_t* instantiate_climate_set_temperature_request(int include_optional) {
  climate_set_temperature_request_t* climate_set_temperature_request = NULL;
  if (include_optional) {
    climate_set_temperature_request = climate_set_temperature_request_create(
      "0",
      56,
      56,
      56,
      "0"
    );
  } else {
    climate_set_temperature_request = climate_set_temperature_request_create(
      "0",
      56,
      56,
      56,
      "0"
    );
  }

  return climate_set_temperature_request;
}


#ifdef climate_set_temperature_request_MAIN

void test_climate_set_temperature_request(int include_optional) {
    climate_set_temperature_request_t* climate_set_temperature_request_1 = instantiate_climate_set_temperature_request(include_optional);

	cJSON* jsonclimate_set_temperature_request_1 = climate_set_temperature_request_convertToJSON(climate_set_temperature_request_1);
	printf("climate_set_temperature_request :\n%s\n", cJSON_Print(jsonclimate_set_temperature_request_1));
	climate_set_temperature_request_t* climate_set_temperature_request_2 = climate_set_temperature_request_parseFromJSON(jsonclimate_set_temperature_request_1);
	cJSON* jsonclimate_set_temperature_request_2 = climate_set_temperature_request_convertToJSON(climate_set_temperature_request_2);
	printf("repeating climate_set_temperature_request:\n%s\n", cJSON_Print(jsonclimate_set_temperature_request_2));
}

int main() {
  test_climate_set_temperature_request(1);
  test_climate_set_temperature_request(0);

  printf("Hello world \n");
  return 0;
}

#endif // climate_set_temperature_request_MAIN
#endif // climate_set_temperature_request_TEST
