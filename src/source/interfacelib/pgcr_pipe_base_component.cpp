/* ---------- headers */

#include "interfacelib\pgcr_pipe_base_component.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_pgcr_pipe_base_component::c_pgcr_pipe_base_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table),
    m_page_index(-1),
    m_row_index(-1)
{
}

/* ---------- private code */
