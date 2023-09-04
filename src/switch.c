#include <switch.h>

int ha_switch_turn_on(struct homeassistant *ha, const char *entity_id)
{
	return ha_service(ha, "switch", "turn_on", entity_id, 0);
}

int ha_switch_turn_off(struct homeassistant *ha, const char *entity_id)
{
	return ha_service(ha, "switch", "turn_off", entity_id, 0);
}
