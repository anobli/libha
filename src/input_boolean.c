#include <input_boolean.h>

int ha_input_boolean_turn_on(struct homeassistant *ha, const char *entity_id)
{
	return ha_service(ha, "input_boolean", "turn_on", entity_id, 0);
}

int ha_input_boolean_turn_off(struct homeassistant *ha, const char *entity_id)
{
	return ha_service(ha, "input_boolean", "turn_off", entity_id, 0);
}
