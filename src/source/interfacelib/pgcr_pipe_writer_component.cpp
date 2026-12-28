/* ---------- headers */

#include "interfacelib\pgcr_pipe_writer_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_pgcr_pipe_writer_component_type_name = 0x001000ED,
    k_pgcr_pipe_writer_component_category = 13,

    k_property_page_index = 0x000E047D,
    k_property_row_index = 0x000E0550,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_pgcr_pipe_writer_component_properties[] =
{
    {
        { k_property_page_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_pipe_base_component, long, &c_pgcr_pipe_base_component::get_page_index>,
        cui_set_scalar_property_by_value<c_pgcr_pipe_base_component, long, &c_pgcr_pipe_base_component::set_page_index>,
    },
    {
        { k_property_row_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_pipe_base_component, long, &c_pgcr_pipe_base_component::get_row_index>,
        cui_set_scalar_property_by_value<c_pgcr_pipe_base_component, long, &c_pgcr_pipe_base_component::set_row_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_pgcr_pipe_writer_component_type_name,
    k_pgcr_pipe_writer_component_category,
    cui_component_create<c_pgcr_pipe_writer_component>,
    cui_component_clone<c_pgcr_pipe_writer_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_pgcr_pipe_writer_component_properties,
    sizeof(g_pgcr_pipe_writer_component_properties) / sizeof(g_pgcr_pipe_writer_component_properties[0]));

/* ---------- public code */

c_pgcr_pipe_writer_component::c_pgcr_pipe_writer_component(void) :
    c_pgcr_pipe_base_component(
        c_cui_class_component_description<c_pgcr_pipe_writer_component>::get(),
        c_cui_class_property_table<c_pgcr_pipe_writer_component>::get_instance())
{
}

c_pgcr_pipe_writer_component::c_pgcr_pipe_writer_component(c_pgcr_pipe_writer_component const & other) :
    c_pgcr_pipe_base_component(other)
{
}

/* ---------- private code */
