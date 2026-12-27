/* ---------- headers */

#include "interfacelib\autosave_queue_file_details_pipe_writer_component.h"

#include "omaha\interface\components\autosave_queue_data_component.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\autosave_queue_tasks.h"

/* ---------- constants */

enum
{
    k_autosave_queue_file_details_pipe_writer_component_type_name = 0x0010000F,
    k_autosave_queue_file_details_pipe_writer_component_category = 13,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_autosave_queue_file_details_pipe_writer_component_properties[] =
{
    {
        { 0x000E0033, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_file_details_pipe_writer_component, c_autosave_queue_data_component *, &c_autosave_queue_file_details_pipe_writer_component::get_autosave_queue_data>,
        cui_set_scalar_property_by_value<c_autosave_queue_file_details_pipe_writer_component, c_autosave_queue_data_component *, &c_autosave_queue_file_details_pipe_writer_component::set_autosave_queue_data>,
    },
    {
        { 0x000E034B, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_autosave_queue_file_details_pipe_writer_component, long, &c_autosave_queue_file_details_pipe_writer_component::get_item_index>,
        cui_set_scalar_property_by_value<c_autosave_queue_file_details_pipe_writer_component, long, &c_autosave_queue_file_details_pipe_writer_component::set_item_index>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_autosave_queue_file_details_pipe_writer_component>::g_instance =
{
    NULL,
    k_autosave_queue_file_details_pipe_writer_component_type_name,
    k_autosave_queue_file_details_pipe_writer_component_category,
    cui_component_create<c_autosave_queue_file_details_pipe_writer_component>,
    cui_component_clone<c_autosave_queue_file_details_pipe_writer_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_autosave_queue_file_details_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_file_details_pipe_writer_component>::get_instance(),
    g_autosave_queue_file_details_pipe_writer_component_properties,
    sizeof(g_autosave_queue_file_details_pipe_writer_component_properties) / sizeof(g_autosave_queue_file_details_pipe_writer_component_properties[0]));

/* ---------- public code */

c_autosave_queue_file_details_pipe_writer_component::c_autosave_queue_file_details_pipe_writer_component(void) :
    c_file_details_pipe_writer_component(
        c_cui_class_component_description<c_autosave_queue_file_details_pipe_writer_component>::get(),
        c_cui_class_property_table<c_autosave_queue_file_details_pipe_writer_component>::get_instance()),
    m_autosave_queue_data(NULL),
    m_item_index(0)
{
}

/* ---------- private code */

void c_autosave_queue_file_details_pipe_writer_component::do_update(c_cui_update_context * update_context)
{
    c_file_details_pipe_writer_component::do_update(update_context);

    c_file_details_pipe * pipe = get_pipe();
    if (pipe != NULL &&
        m_autosave_queue_data != NULL &&
        m_item_index >= 0 &&
        m_item_index < m_autosave_queue_data->get_item_count())
    {
        s_autosave_queue_item const * item = m_autosave_queue_data->get_item(m_item_index);
        pipe->set_metadata(&item->metadata);
        pipe->set_file_count(m_autosave_queue_data->get_item_count());
        pipe->set_file_index(m_item_index);
        pipe->set_busy(m_autosave_queue_data->is_busy());
        pipe->set_corrupt(false);
    }
}
