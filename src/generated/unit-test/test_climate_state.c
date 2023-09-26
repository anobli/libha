#ifndef climate_state_TEST
#define climate_state_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define climate_state_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/climate_state.h"
climate_state_t* instantiate_climate_state(int include_optional);

#include "test_climate_attribute.c"


climate_state_t* instantiate_climate_state(int include_optional) {
  climate_state_t* climate_state = NULL;
  if (include_optional) {
    climate_state = climate_state_create(
      "0",
      "0",
       // false, not to have infinite recursion
      instantiate_climate_attribute(0),
      "0"
    );
  } else {
    climate_state = climate_state_create(
      "0",
      "0",
      NULL,
      "0"
    );
  }

  return climate_state;
}


#ifdef climate_state_MAIN

void test_climate_state(int include_optional) {
    climate_state_t* climate_state_1 = instantiate_climate_state(include_optional);

	cJSON* jsonclimate_state_1 = climate_state_convertToJSON(climate_state_1);
	printf("climate_state :\n%s\n", cJSON_Print(jsonclimate_state_1));
	climate_state_t* climate_state_2 = climate_state_parseFromJSON(jsonclimate_state_1);
	cJSON* jsonclimate_state_2 = climate_state_convertToJSON(climate_state_2);
	printf("repeating climate_state:\n%s\n", cJSON_Print(jsonclimate_state_2));
}

int main() {
  test_climate_state(1);
  test_climate_state(0);

  printf("Hello world \n");
  return 0;
}

#endif // climate_state_MAIN
#endif // climate_state_TEST
