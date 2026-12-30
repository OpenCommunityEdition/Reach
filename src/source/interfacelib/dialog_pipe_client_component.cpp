/* ---------- headers */

#include "interfacelib\dialog_pipe_client_component.h"

/* ---------- public code */

c_dialog_pipe_client_component::c_dialog_pipe_client_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table)
{
}
