#ifndef climate_attribute_TEST
#define climate_attribute_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define climate_attribute_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/climate_attribute.h"
climate_attribute_t* instantiate_climate_attribute(int include_optional);



climate_attribute_t* instantiate_climate_attribute(int include_optional) {
  climate_attribute_t* climate_attribute = NULL;
  if (include_optional) {
    climate_attribute = climate_attribute_create(
      "0",
      list_createList(),
      56,
      56,
      56,
      56,
      "0",
      list_createList(),
      56,
      "0",
      56
    );
  } else {
    climate_attribute = climate_attribute_create(
      "0",
      list_createList(),
      56,
      56,
      56,
      56,
      "0",
      list_createList(),
      56,
      "0",
      56
    );
  }

  return climate_attribute;
}


#ifdef climate_attribute_MAIN

void test_climate_attribute(int include_optional) {
    climate_attribute_t* climate_attribute_1 = instantiate_climate_attribute(include_optional);

	cJSON* jsonclimate_attribute_1 = climate_attribute_convertToJSON(climate_attribute_1);
	printf("climate_attribute :\n%s\n", cJSON_Print(jsonclimate_attribute_1));
	climate_attribute_t* climate_attribute_2 = climate_attribute_parseFromJSON(jsonclimate_attribute_1);
	cJSON* jsonclimate_attribute_2 = climate_attribute_convertToJSON(climate_attribute_2);
	printf("repeating climate_attribute:\n%s\n", cJSON_Print(jsonclimate_attribute_2));
}

int main() {
  test_climate_attribute(1);
  test_climate_attribute(0);

  printf("Hello world \n");
  return 0;
}

#endif // climate_attribute_MAIN
#endif // climate_attribute_TEST
