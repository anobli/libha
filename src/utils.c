#include <errno.h>
#include <stdlib.h>
#include <stdio.h>

#include <utils.h>

#define INT32_LEN       (11)

int int32tostr(int32_t value, char **str)
{
	*str = malloc(INT32_LEN);
	if (!*str)
		return -ENOMEM;

	return snprintf(*str, INT32_LEN, "%d", value);
}
