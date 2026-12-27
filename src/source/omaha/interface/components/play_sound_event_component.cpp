/* ---------- headers */

#include "omaha\interface\components\play_sound_event_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_dispatch.h"
#include "omaha\sound\sound_combiner_definition.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\tag_files\string_ids.h"

#define k_play_sound_event_component_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\play_sound_event_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_play_sound_event_component_properties[] =
{
    {
        0x000E01FF,
        _cui_property_type_bool,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<c_play_sound_event_component, bool, &c_play_sound_event_component::is_enabled>,
        cui_set_scalar_property_by_value<c_play_sound_event_component, bool, &c_play_sound_event_component::set_enabled>,
    },
    {
        0x000E0206,
        _cui_property_type_component_ptr,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<c_play_sound_event_component, c_event_component *, &c_play_sound_event_component::get_event>,
        cui_set_scalar_property_by_value<c_play_sound_event_component, c_event_component *, &c_play_sound_event_component::set_event>,
    },
    {
        0x000E062E,
        _cui_property_type_string_id,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<c_play_sound_event_component, c_cui_string_id, &c_play_sound_event_component::get_test_event_name>,
        cui_set_scalar_property_by_value<c_play_sound_event_component, c_cui_string_id, &c_play_sound_event_component::set_test_event_name>,
    },
    {
        0x000E020A,
        _cui_property_type_tag_reference,
        3,
        0,
        0,
        cui_get_scalar_property_by_out_pointer<c_play_sound_event_component, s_tag_reference, &c_play_sound_event_component::get_sound_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_play_sound_event_component, s_tag_reference, &c_play_sound_event_component::set_sound_reference>,
    },
    {
        0x000E05D5,
        _cui_property_type_bool,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<c_play_sound_event_component, bool, &c_play_sound_event_component::get_stop_previous_sound>,
        cui_set_scalar_property_by_value<c_play_sound_event_component, bool, &c_play_sound_event_component::set_stop_previous_sound>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_play_sound_event_component>::g_instance(
    g_play_sound_event_component_properties,
    NUMBEROF(g_play_sound_event_component_properties));

s_cui_component_description const c_cui_class_component_description<c_play_sound_event_component>::g_instance =
{
    0,
    0x001000EE,
    0x00000009,
    cui_component_create<c_play_sound_event_component>,
    cui_component_clone<c_play_sound_event_component>,
    cui_component_destroy,
};

/* ---------- public code */

c_play_sound_event_component::c_play_sound_event_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_play_sound_event_component>::get(),
        c_cui_class_property_table<c_play_sound_event_component>::get_instance()),
    m_enabled(true),
    m_event(0),
    m_test_event_name(NONE),
    m_previous_sound_tracker_index(NONE),
    m_stop_previous_sound(false)
{
    tag_reference_initialize(&m_sound_reference);
}

c_play_sound_event_component::c_play_sound_event_component(c_play_sound_event_component const & other) :
    c_cui_object_component(other),
    m_enabled(other.m_enabled),
    m_event(other.m_event),
    m_test_event_name(other.m_test_event_name),
    m_previous_sound_tracker_index(other.m_previous_sound_tracker_index),
    m_stop_previous_sound(other.m_stop_previous_sound),
    m_sound_reference(other.m_sound_reference)
{
}

void c_play_sound_event_component::get_sound_reference(s_tag_reference * out_sound_reference) const
{
    assert_decomp(out_sound_reference, k_play_sound_event_component_file, 151);
    *out_sound_reference = m_sound_reference;
}

bool c_play_sound_event_component::set_sound_reference(s_tag_reference const * sound_reference)
{
    assert_decomp(sound_reference, k_play_sound_event_component_file, 161);
    bool result = false;
    if (sound_reference != 0)
    {
        static unsigned long const k_valid_sound_tags[] =
        {
            SOUND_DEFINITION_TAG,
            SOUND_COMBINER_GROUP_TAG,
        };
        if (cui_tag_reference_one_of(
            get_name(),
            "c_play_sound_event_component::set_sound_reference",
            sound_reference,
            k_valid_sound_tags,
            NUMBEROF(k_valid_sound_tags)))
        {
            m_sound_reference = *sound_reference;
            result = true;
        }
    }
    return result;
}

/* ---------- private code */

void c_play_sound_event_component::do_update(c_cui_update_context * update_context)
{
    if (m_enabled && is_event_valid() && should_handle_event())
    {
        if (m_stop_previous_sound && m_previous_sound_tracker_index != NONE)
        {
            game_sound_dispatch_stop_impulse(m_previous_sound_tracker_index);
        }
        m_previous_sound_tracker_index = (m_sound_reference.index != NONE)
            ? unspatialized_impulse_sound_new(m_sound_reference.index, 1.0f)
            : NONE;
        m_event = 0;
    }
}

bool c_play_sound_event_component::is_event_valid(void) const
{
    return m_event != 0 && m_event->get_event_name() != k_string_id_invalid && m_event->get_event_name() != _string_id_empty_string;
}

bool c_play_sound_event_component::should_handle_event(void) const
{
    return m_event != 0 && (m_event->get_event_name() == m_test_event_name || m_test_event_name == k_string_id_invalid || m_test_event_name == _string_id_empty_string);
}
