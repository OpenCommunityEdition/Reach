/* ---------- headers */

#include "interfacelib\alert_pipe_client_component.h"

/* ---------- public code */

c_alert_pipe_client_component::c_alert_pipe_client_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table)
{
}
