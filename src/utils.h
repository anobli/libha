#ifndef __HA_UTILS_H_
#define __HA_UTILS_H_

#include <stdint.h>
#include <string.h>

#include <list.h>

int str2int(const char *str, int *value);
int int32tostr(int32_t value, char **str);

#define ha_get_attr(obj, attr) \
	((obj)->attributes->attr)

static inline char * _ha_get_attr_int32_to_str(int32_t value, const char *def)
{
	char *str;

	if (int32tostr(value, &str) < 0) {
		if (def)
			return strdup(def);
		return NULL;
	}

	return str;
}

#define ha_get_attr_int32_to_str(obj, attr, def) \
	(_ha_get_attr_int32_to_str(ha_get_attr((obj), attr), def))

/**
 * \brief get the id of the entity
 * \arg a state object returned by a state or service query
 * \return the entity id or NULL in case of error
 **/
#define ha_get_entity_id(obj) \
	((obj) != NULL ? (obj)->entity_id : NULL)

/**
 * \brief get the state of the entity
 * \arg a state object returned by a state or service query
 * \return the entity state or NULL in case of error
 **/
#define ha_get_entity_state(obj) \
	((obj)->state)

/**
 * \brief get the friendly name of the entity
 * \arg a state object returned by a state or service query
 * \return the entity friendly name or NULL in case of error
 **/
#define ha_get_friendly_name(obj) \
	(((obj) && (obj)->attributes) ? (obj)->attributes->friendly_name : NULL)

static inline char **_ha_get_entity_attr_array_str(list_t *list, int *count)
{
	int i = 0;
	char **array;
	listEntry_t *entry;

	if (!list || !list->count)
		return NULL;

	*count = list->count;
	array = malloc(*count * sizeof(char *));
	if (!array)
		return NULL;

	list_ForEach(entry, list) {
		array[i++] = strdup(entry->data);
	}

	return array;
}

/**
 * \brief get an array of string from an entity's attribute
 * \arg a state object returned by a state or service query
 * \arg attr the name of the attribute to read
 * \arg count the number of attribute found in the entity object
 * \ret an array of values or NULL in case of error
 */
#define ha_get_entity_attr_array_str(obj, attr, count) \
	(_ha_get_entity_attr_array_str(ha_get_attr((obj), attr), count))

static inline char *strdup_null(const char *str)
{
	return (char *)(str ? strdup(str) : NULL);
}

#endif /* __HA_UTILS_H_ */
