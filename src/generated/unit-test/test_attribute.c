#ifndef attribute_TEST
#define attribute_TEST

// the following is to include only the main from the first c file
#ifndef TEST_MAIN
#define TEST_MAIN
#define attribute_MAIN
#endif // TEST_MAIN

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "../external/cJSON.h"

#include "../model/attribute.h"
attribute_t* instantiate_attribute(int include_optional);



attribute_t* instantiate_attribute(int include_optional) {
  attribute_t* attribute = NULL;
  if (include_optional) {
    attribute = attribute_create(
      "0"
    );
  } else {
    attribute = attribute_create(
      "0"
    );
  }

  return attribute;
}


#ifdef attribute_MAIN

void test_attribute(int include_optional) {
    attribute_t* attribute_1 = instantiate_attribute(include_optional);

	cJSON* jsonattribute_1 = attribute_convertToJSON(attribute_1);
	printf("attribute :\n%s\n", cJSON_Print(jsonattribute_1));
	attribute_t* attribute_2 = attribute_parseFromJSON(jsonattribute_1);
	cJSON* jsonattribute_2 = attribute_convertToJSON(attribute_2);
	printf("repeating attribute:\n%s\n", cJSON_Print(jsonattribute_2));
}

int main() {
  test_attribute(1);
  test_attribute(0);

  printf("Hello world \n");
  return 0;
}

#endif // attribute_MAIN
#endif // attribute_TEST
