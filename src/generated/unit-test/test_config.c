#ifndef config_TEST
#define config_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define config_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/config.h"
config_t* instantiate_config(int include_optional);

#include "test_unit_system.c"


config_t* instantiate_config(int include_optional) {
  config_t* config = NULL;
  if (include_optional) {
    config = config_create(
      list_createList(),
      "0",
      56,
      56,
      "0",
      56,
      "0",
       // false, not to have infinite recursion
      instantiate_unit_system(0),
      "0",
      list_createList()
    );
  } else {
    config = config_create(
      list_createList(),
      "0",
      56,
      56,
      "0",
      56,
      "0",
      NULL,
      "0",
      list_createList()
    );
  }

  return config;
}


#ifdef config_MAIN

void test_config(int include_optional) {
    config_t* config_1 = instantiate_config(include_optional);

	cJSON* jsonconfig_1 = config_convertToJSON(config_1);
	printf("config :\n%s\n", cJSON_Print(jsonconfig_1));
	config_t* config_2 = config_parseFromJSON(jsonconfig_1);
	cJSON* jsonconfig_2 = config_convertToJSON(config_2);
	printf("repeating config:\n%s\n", cJSON_Print(jsonconfig_2));
}

int main() {
  test_config(1);
  test_config(0);

  printf("Hello world \n");
  return 0;
}

#endif // config_MAIN
#endif // config_TEST
