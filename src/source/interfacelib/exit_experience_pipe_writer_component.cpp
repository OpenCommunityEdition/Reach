/* ---------- headers */

#include "interfacelib\exit_experience_pipe_writer_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\components\event_component.h"
#include "omaha\interface\components\exit_experience_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_long_property.h"

/* ---------- constants */

enum
{
    k_exit_experience_pipe_writer_component_type_name = 0x0010004F,
    k_exit_experience_pipe_writer_component_category = 13,

    k_property_driving_controller_index = 0x000E01F0,
    k_property_go_to_next_item_event = 0x000E028A,
    k_property_test_go_to_next_item_event_name = 0x000E062F,
    k_property_skip_to_end_event = 0x000E05B8,
    k_property_test_skip_to_end_event_name = 0x000E0633,

    k_string_id_empty_string_local = 0,
    k_string_id_invalid_local = -1,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_exit_experience_pipe_writer_component_properties[] =
{
    {
        { k_property_driving_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_writer_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_exit_experience_pipe_writer_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_exit_experience_pipe_writer_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_exit_experience_pipe_writer_component::set_driving_controller_index>,
    },
    {
        { k_property_go_to_next_item_event, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_writer_component,
            c_event_component *,
            &c_exit_experience_pipe_writer_component::get_go_to_next_item_event>,
        cui_set_scalar_property_by_value<
            c_exit_experience_pipe_writer_component,
            c_event_component *,
            &c_exit_experience_pipe_writer_component::set_go_to_next_item_event>,
    },
    {
        { k_property_test_go_to_next_item_event_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_writer_component,
            c_cui_string_id,
            &c_exit_experience_pipe_writer_component::get_test_go_to_next_item_event_name>,
        cui_set_scalar_property_by_value<
            c_exit_experience_pipe_writer_component,
            c_cui_string_id,
            &c_exit_experience_pipe_writer_component::set_test_go_to_next_item_event_name>,
    },
    {
        { k_property_skip_to_end_event, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_writer_component,
            c_event_component *,
            &c_exit_experience_pipe_writer_component::get_skip_to_end_event>,
        cui_set_scalar_property_by_value<
            c_exit_experience_pipe_writer_component,
            c_event_component *,
            &c_exit_experience_pipe_writer_component::set_skip_to_end_event>,
    },
    {
        { k_property_test_skip_to_end_event_name, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<
            c_exit_experience_pipe_writer_component,
            c_cui_string_id,
            &c_exit_experience_pipe_writer_component::get_test_skip_to_end_event_name>,
        cui_set_scalar_property_by_value<
            c_exit_experience_pipe_writer_component,
            c_cui_string_id,
            &c_exit_experience_pipe_writer_component::set_skip_to_end_event_name>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_exit_experience_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_exit_experience_pipe_writer_component_type_name,
    k_exit_experience_pipe_writer_component_category,
    &cui_component_create<c_exit_experience_pipe_writer_component>,
    &cui_component_clone<c_exit_experience_pipe_writer_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_exit_experience_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_exit_experience_pipe_writer_component_properties,
    sizeof(g_exit_experience_pipe_writer_component_properties) / sizeof(g_exit_experience_pipe_writer_component_properties[0]));

/* ---------- public code */

c_exit_experience_pipe_writer_component::c_exit_experience_pipe_writer_component(void) :
    c_screen_pipe_client_component(
        c_cui_class_component_description<c_exit_experience_pipe_writer_component>::get(),
        c_cui_class_property_table<c_exit_experience_pipe_writer_component>::get_instance()),
    m_go_to_next_item_event(NULL),
    m_test_go_to_next_item_event_name(k_string_id_invalid_local),
    m_skip_to_end_event(NULL),
    m_test_skip_to_end_event_name(k_string_id_invalid_local)
{
}

c_exit_experience_pipe_writer_component::c_exit_experience_pipe_writer_component(c_exit_experience_pipe_writer_component const & other) :
    c_screen_pipe_client_component(other),
    m_go_to_next_item_event(other.m_go_to_next_item_event),
    m_test_go_to_next_item_event_name(other.m_test_go_to_next_item_event_name),
    m_skip_to_end_event(other.m_skip_to_end_event),
    m_test_skip_to_end_event_name(other.m_test_skip_to_end_event_name)
{
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_exit_experience_pipe_writer_component::get_driving_controller_index(void) const
{
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index(k_no_controller);
    c_exit_experience_pipe * pipe = get_exit_experience_pipe();
    if (pipe != NULL)
    {
        controller_index = pipe->get_driving_controller_index();
    }
    return controller_index;
}

void c_exit_experience_pipe_writer_component::set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index)
{
    c_exit_experience_pipe * pipe = get_exit_experience_pipe();
    if (pipe != NULL)
    {
        pipe->set_driving_controller_index(driving_controller_index);
    }
}

/* ---------- private code */

c_exit_experience_pipe_component * c_exit_experience_pipe_writer_component::get_exit_experience_pipe_component(void) const
{
    c_exit_experience_pipe_component * pipe_component = cui_dynamic_cast<c_exit_experience_pipe_component *>(get_pipe_component());
    return pipe_component;
}

c_exit_experience_pipe * c_exit_experience_pipe_writer_component::get_exit_experience_pipe(void) const
{
    c_exit_experience_pipe_component * pipe_component = cui_dynamic_cast<c_exit_experience_pipe_component *>(get_pipe_component());
    c_exit_experience_pipe * pipe = pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    return pipe;
}

bool c_exit_experience_pipe_writer_component::event_valid(c_event_component * event) const
{
    return event != NULL &&
        event->get_event_name() != k_string_id_invalid_local &&
        event->get_event_name() != k_string_id_empty_string_local;
}

bool c_exit_experience_pipe_writer_component::test_event(c_event_component * event, long test_event_name) const
{
    return event != NULL &&
        (event->get_event_name() == test_event_name ||
         test_event_name == k_string_id_invalid_local ||
         test_event_name == k_string_id_empty_string_local);
}

void c_exit_experience_pipe_writer_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running)
    {
        if (event_valid(m_go_to_next_item_event) &&
            test_event(m_go_to_next_item_event, m_test_go_to_next_item_event_name))
        {
            c_exit_experience_pipe_component * pipe_component = get_exit_experience_pipe_component();
            if (pipe_component != NULL)
            {
                pipe_component->set_go_to_next_item(true);
            }
            m_go_to_next_item_event = NULL;
        }

        if (event_valid(m_skip_to_end_event) &&
            test_event(m_skip_to_end_event, m_test_skip_to_end_event_name))
        {
            c_exit_experience_pipe_component * pipe_component = get_exit_experience_pipe_component();
            if (pipe_component != NULL)
            {
                pipe_component->set_skip_to_end(true);
            }
            m_skip_to_end_event = NULL;
        }
    }
}
