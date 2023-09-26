#ifndef unit_system_TEST
#define unit_system_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define unit_system_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/unit_system.h"
unit_system_t* instantiate_unit_system(int include_optional);



unit_system_t* instantiate_unit_system(int include_optional) {
  unit_system_t* unit_system = NULL;
  if (include_optional) {
    unit_system = unit_system_create(
      "0",
      "0",
      "0",
      "0"
    );
  } else {
    unit_system = unit_system_create(
      "0",
      "0",
      "0",
      "0"
    );
  }

  return unit_system;
}


#ifdef unit_system_MAIN

void test_unit_system(int include_optional) {
    unit_system_t* unit_system_1 = instantiate_unit_system(include_optional);

	cJSON* jsonunit_system_1 = unit_system_convertToJSON(unit_system_1);
	printf("unit_system :\n%s\n", cJSON_Print(jsonunit_system_1));
	unit_system_t* unit_system_2 = unit_system_parseFromJSON(jsonunit_system_1);
	cJSON* jsonunit_system_2 = unit_system_convertToJSON(unit_system_2);
	printf("repeating unit_system:\n%s\n", cJSON_Print(jsonunit_system_2));
}

int main() {
  test_unit_system(1);
  test_unit_system(0);

  printf("Hello world \n");
  return 0;
}

#endif // unit_system_MAIN
#endif // unit_system_TEST
