#ifndef services_request_TEST
#define services_request_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define services_request_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/services_request.h"
services_request_t* instantiate_services_request(int include_optional);



services_request_t* instantiate_services_request(int include_optional) {
  services_request_t* services_request = NULL;
  if (include_optional) {
    services_request = services_request_create(
      "0"
    );
  } else {
    services_request = services_request_create(
      "0"
    );
  }

  return services_request;
}


#ifdef services_request_MAIN

void test_services_request(int include_optional) {
    services_request_t* services_request_1 = instantiate_services_request(include_optional);

	cJSON* jsonservices_request_1 = services_request_convertToJSON(services_request_1);
	printf("services_request :\n%s\n", cJSON_Print(jsonservices_request_1));
	services_request_t* services_request_2 = services_request_parseFromJSON(jsonservices_request_1);
	cJSON* jsonservices_request_2 = services_request_convertToJSON(services_request_2);
	printf("repeating services_request:\n%s\n", cJSON_Print(jsonservices_request_2));
}

int main() {
  test_services_request(1);
  test_services_request(0);

  printf("Hello world \n");
  return 0;
}

#endif // services_request_MAIN
#endif // services_request_TEST
