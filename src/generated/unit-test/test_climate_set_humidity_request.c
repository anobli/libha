#ifndef climate_set_humidity_request_TEST
#define climate_set_humidity_request_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define climate_set_humidity_request_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/climate_set_humidity_request.h"
climate_set_humidity_request_t* instantiate_climate_set_humidity_request(int include_optional);



climate_set_humidity_request_t* instantiate_climate_set_humidity_request(int include_optional) {
  climate_set_humidity_request_t* climate_set_humidity_request = NULL;
  if (include_optional) {
    climate_set_humidity_request = climate_set_humidity_request_create(
      "0",
      56
    );
  } else {
    climate_set_humidity_request = climate_set_humidity_request_create(
      "0",
      56
    );
  }

  return climate_set_humidity_request;
}


#ifdef climate_set_humidity_request_MAIN

void test_climate_set_humidity_request(int include_optional) {
    climate_set_humidity_request_t* climate_set_humidity_request_1 = instantiate_climate_set_humidity_request(include_optional);

	cJSON* jsonclimate_set_humidity_request_1 = climate_set_humidity_request_convertToJSON(climate_set_humidity_request_1);
	printf("climate_set_humidity_request :\n%s\n", cJSON_Print(jsonclimate_set_humidity_request_1));
	climate_set_humidity_request_t* climate_set_humidity_request_2 = climate_set_humidity_request_parseFromJSON(jsonclimate_set_humidity_request_1);
	cJSON* jsonclimate_set_humidity_request_2 = climate_set_humidity_request_convertToJSON(climate_set_humidity_request_2);
	printf("repeating climate_set_humidity_request:\n%s\n", cJSON_Print(jsonclimate_set_humidity_request_2));
}

int main() {
  test_climate_set_humidity_request(1);
  test_climate_set_humidity_request(0);

  printf("Hello world \n");
  return 0;
}

#endif // climate_set_humidity_request_MAIN
#endif // climate_set_humidity_request_TEST
