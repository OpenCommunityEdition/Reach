/* ---------- headers */

#include "omaha\interface\components\in_progress_data_component.h"

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_in_progress_data_component_properties[] =
{
    {
        { 0x000E0643, _cui_property_type_string_id, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_in_progress_data_component, c_cui_string_id, &c_in_progress_data_component::get_title_text_id>,
        0
    },
    {
        { 0x000E043C, _cui_property_type_string_id, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_in_progress_data_component, c_cui_string_id, &c_in_progress_data_component::get_message_text_id>,
        0
    }
};

s_cui_component_description const c_cui_class_component_description<c_in_progress_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    0x00100098,
    13,
    &cui_component_create<c_in_progress_data_component>,
    &cui_component_clone<c_in_progress_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_in_progress_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_in_progress_data_component_properties,
    sizeof(g_in_progress_data_component_properties) / sizeof(g_in_progress_data_component_properties[0]));

/* ---------- public code */

c_in_progress_data_component::c_in_progress_data_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_in_progress_data_component>::get(),
        c_cui_class_property_table<c_in_progress_data_component>::get_instance())
{
}

/* ---------- private code */
