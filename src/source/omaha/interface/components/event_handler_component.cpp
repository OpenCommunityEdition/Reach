/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_sound.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

static char const k_event_handler_component_file[] =
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\event_handler_component.cpp";

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_event_handler_component_properties[] =
{
    {
        { 0x000E01FF, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_handler_component, bool, &c_event_handler_component::is_enabled>,
        cui_set_scalar_property_by_value<c_event_handler_component, bool, &c_event_handler_component::set_enabled>,
    },
    {
        { 0x000E0613, _cui_property_type_bool, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_handler_component, bool, &c_event_handler_component::get_suppress_default_sound>,
        cui_set_scalar_property_by_value<c_event_handler_component, bool, &c_event_handler_component::set_suppress_default_sound>,
    },
    {
        { 0x000E0206, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_handler_component, c_event_component *, &c_event_handler_component::get_event>,
        cui_set_scalar_property_by_value<c_event_handler_component, c_event_component *, &c_event_handler_component::set_event>,
    },
    {
        { 0x000E062E, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_event_handler_component, c_cui_string_id, &c_event_handler_component::get_test_event_name>,
        cui_set_scalar_property_by_value<c_event_handler_component, c_cui_string_id, &c_event_handler_component::set_test_event_name>,
    },
    {
        { 0x000E020A, _cui_property_type_tag_reference, 3, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_event_handler_component, s_tag_reference, &c_event_handler_component::get_sound_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_event_handler_component, s_tag_reference, &c_event_handler_component::set_sound_reference>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_event_handler_component>::g_instance(
    g_event_handler_component_properties,
    NUMBEROF(g_event_handler_component_properties));

/* ---------- public code */

c_event_handler_component::c_event_handler_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_event_handler_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance()),
    m_suppress_default_sound(false),
    m_enabled(true),
    m_event(NULL),
    m_test_event_name(NONE)
{
    tag_reference_initialize(&m_sound_reference);
}

c_event_handler_component::c_event_handler_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_suppress_default_sound(false),
    m_enabled(true),
    m_event(NULL),
    m_test_event_name(NONE)
{
    tag_reference_initialize(&m_sound_reference);
}

c_event_handler_component::c_event_handler_component(c_event_handler_component const & other) :
    c_cui_object_component(other),
    m_suppress_default_sound(other.m_suppress_default_sound),
    m_enabled(other.m_enabled),
    m_event(NULL),
    m_test_event_name(other.m_test_event_name)
{
    tag_reference_initialize(&m_sound_reference);
}

void c_event_handler_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (event_valid())
    {
        if (test_event())
        {
            if (m_enabled)
            {
                do_handle_event(update_context, m_event);
                c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(m_event);
                if (input_event != NULL && !input_event->is_consumed())
                {
                    if (m_sound_reference.index != NONE)
                    {
                        user_interface_play_sound(m_sound_reference.index);
                    }
                    else if (!m_suppress_default_sound)
                    {
                        user_interface_play_input_event_sound(
                            input_event->get_event_type(),
                            input_event->get_controller_component(),
                            NONE);
                    }
                    input_event->set_consumed(true);
                }
                else
                {
                    user_interface_play_sound(m_sound_reference.index);
                }
                generate_event(
                    _event_status,
                    "cui:event_handler_component: \"%s\" handled event \"%s\"",
                    string_id_get_string_const(get_name()),
                    string_id_get_string_const(m_event->get_event_name()));
                m_event = NULL;
            }
            else
            {
                generate_event(
                    _event_status,
                    "cui:event_handler_component: \"%s\" disabled; ignoring event \"%s\"",
                    string_id_get_string_const(get_name()),
                    string_id_get_string_const(m_event->get_event_name()));
            }
        }
        else
        {
            generate_event(
                _event_status,
                "cui:event_handler_component: \"%s\" ignoring event \"%s\"",
                string_id_get_string_const(get_name()),
                string_id_get_string_const(m_event->get_event_name()));
        }
    }
}

void c_event_handler_component::get_sound_reference(s_tag_reference * out_sound_reference) const
{
    assert_decomp(out_sound_reference, k_event_handler_component_file, 204);
    *out_sound_reference = m_sound_reference;
}

bool c_event_handler_component::set_sound_reference(s_tag_reference const * sound_reference)
{
    assert_decomp(sound_reference, k_event_handler_component_file, 214);
    bool result = false;
    if (sound_reference != NULL)
    {
        static unsigned long const k_valid_sound_groups[] = { 'snd!', 'scmb' };
        if (cui_tag_reference_one_of(
            get_name(),
            "c_event_handler_component::set_sound_reference",
            sound_reference,
            k_valid_sound_groups,
            NUMBEROF(k_valid_sound_groups)))
        {
            m_sound_reference = *sound_reference;
            result = true;
        }
    }
    return result;
}

/* ---------- private code */
