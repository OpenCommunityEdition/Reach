/* ---------- headers */

#include <math.h>

#include "omaha\interface\components\number_animator_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_control.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\user_interface_sound.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\units\units.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\number_animator_component.cpp"

/* ---------- constants */

enum
{
    k_number_animator_component_type_name = 0x001000D5,
    k_number_animator_component_category = 9,

    k_property_animation_mode = 0x000E0022,
    k_property_animation_param = 0x000E0024,
    k_property_digit_count = 0x000E01E6,
    k_property_animation_start_time = 0x000E0025,
    k_property_animated_value = 0x000E0021,
    k_property_current_value = 0x000E01BD,
    k_property_initial_animated_value = 0x000E02F4,
    k_property_counting_sound_reference = 0x000E0193,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_animation_mode_enum_entries[] =
{
    { c_number_animator_component::_animation_mode_linear, NONE },
    { c_number_animator_component::_animation_mode_exponential, NONE },
    { c_number_animator_component::_animation_mode_interpolate, NONE },
    { c_number_animator_component::_animation_mode_slot_machine, NONE },
};

static c_cui_long_property_enum_table g_animation_mode_enum_table(
    g_animation_mode_enum_entries,
    sizeof(g_animation_mode_enum_entries) / sizeof(g_animation_mode_enum_entries[0]));

static s_cui_object_property_table_entry g_number_animator_component_properties[] =
{
    {
        { k_property_animation_mode, _cui_property_type_long, 3, &g_animation_mode_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_animator_component, c_number_animator_component::t_animation_mode_enum, &c_number_animator_component::get_animation_mode>,
        cui_set_scalar_property_by_value<c_number_animator_component, c_number_animator_component::t_animation_mode_enum, &c_number_animator_component::set_animation_mode>,
    },
    {
        { k_property_animation_param, _cui_property_type_real, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_animator_component, float, &c_number_animator_component::get_animation_param>,
        cui_set_scalar_property_by_value<c_number_animator_component, float, &c_number_animator_component::set_animation_param>,
    },
    {
        { k_property_digit_count, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_animator_component, long, &c_number_animator_component::get_digit_count>,
        cui_set_scalar_property_by_value<c_number_animator_component, long, &c_number_animator_component::set_digit_count>,
    },
    {
        { k_property_animation_start_time, _cui_property_type_real, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_animator_component, float, &c_number_animator_component::get_animation_start_time>,
        cui_set_scalar_property_by_value<c_number_animator_component, float, &c_number_animator_component::set_animation_start_time>,
    },
    {
        { k_property_animated_value, _cui_property_type_real, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_animator_component, float, &c_number_animator_component::get_animated_value>,
        NULL,
    },
    {
        { k_property_current_value, _cui_property_type_real, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_animator_component, float, &c_number_animator_component::get_current_value>,
        cui_set_scalar_property_by_value<c_number_animator_component, float, &c_number_animator_component::set_current_value>,
    },
    {
        { k_property_initial_animated_value, _cui_property_type_real, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_number_animator_component, float, &c_number_animator_component::get_initial_animated_value>,
        cui_set_scalar_property_by_value<c_number_animator_component, float, &c_number_animator_component::set_initial_animated_value>,
    },
    {
        { k_property_counting_sound_reference, _cui_property_type_tag_reference, 3, NULL },
        NULL,
        cui_get_scalar_property_by_out_pointer<c_number_animator_component, s_tag_reference, &c_number_animator_component::get_counting_sound_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_number_animator_component, s_tag_reference, &c_number_animator_component::set_counting_sound_reference>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_number_animator_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_number_animator_component_type_name,
    k_number_animator_component_category,
    cui_component_create<c_number_animator_component>,
    cui_component_clone<c_number_animator_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_number_animator_component>::g_instance(
    g_number_animator_component_properties,
    sizeof(g_number_animator_component_properties) / sizeof(g_number_animator_component_properties[0]));

/* ---------- public code */

c_number_animator_component::c_number_animator_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_number_animator_component>::get(),
        c_cui_class_property_table<c_number_animator_component>::get_instance()),
    m_animation_mode(_animation_mode_linear),
    m_animation_param(-1.0f),
    m_animation_start_time(0.0f),
    m_digit_count(0),
    m_current_value(-1.0f),
    m_animated_value(-1.0f),
    m_initial_animated_value(-1.0f),
    m_has_initial_animated_value(false),
    m_last_update_time(NONE),
    m_animation_start_milliseconds(NONE),
    m_start_animated_value(-1.0f),
    m_counting_sound_index(NONE)
{
    tag_reference_initialize(&m_counting_sound_reference);
}

c_number_animator_component::c_number_animator_component(c_number_animator_component const & other) :
    c_cui_object_component(other),
    m_animation_mode(other.m_animation_mode),
    m_animation_param(other.m_animation_param),
    m_animation_start_time(other.m_animation_start_time),
    m_digit_count(other.m_digit_count),
    m_current_value(other.m_current_value),
    m_animated_value(other.m_animated_value),
    m_initial_animated_value(other.m_initial_animated_value),
    m_has_initial_animated_value(other.m_has_initial_animated_value),
    m_last_update_time(other.m_last_update_time),
    m_animation_start_milliseconds(other.m_animation_start_milliseconds),
    m_start_animated_value(other.m_start_animated_value),
    m_counting_sound_reference(other.m_counting_sound_reference),
    m_counting_sound_index(other.m_counting_sound_index)
{
}

c_number_animator_component::~c_number_animator_component(void)
{
    if (m_counting_sound_index != NONE)
    {
        user_interface_stop_looping_sound(m_counting_sound_index);
        m_counting_sound_index = NONE;
    }
}

void c_number_animator_component::get_counting_sound_reference(s_tag_reference * out_sound_reference) const
{
    assert_tag_debug_untracked_jul_11_2011(364, out_sound_reference);
    *out_sound_reference = m_counting_sound_reference;
}

bool c_number_animator_component::set_counting_sound_reference(s_tag_reference const * sound_reference)
{
    assert_tag_debug_untracked_jul_11_2011(372, sound_reference);
    bool valid = false;
    if (sound_reference != NULL)
    {
        if (cui_tag_reference_property_valid(get_name(), "c_number_animator_component::set_counting_sound_reference", sound_reference, 'lsnd'))
        {
            m_counting_sound_reference = *sound_reference;
            valid = true;
        }
    }
    return valid;
}

/* ---------- protected code */

void c_number_animator_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        bool changing = false;
        bool was_animating = (m_counting_sound_index != NONE);
        if (m_last_update_time == NONE)
        {
            m_last_update_time = update_context->get_milliseconds();
            if (m_has_initial_animated_value)
            {
                m_animated_value = m_initial_animated_value;
            }
        }
        if (m_animation_start_milliseconds == NONE && m_initial_animated_value != m_current_value)
        {
            m_start_animated_value = m_animated_value;
            m_animation_start_milliseconds = static_cast<long>(static_cast<float>(m_last_update_time) + m_animation_start_time * 1000.0f);
        }

        float frame_dt = static_cast<float>(update_context->get_milliseconds() - m_last_update_time) * 0.001f;
        float linear_step = m_animation_param * frame_dt;
        float anim_progress = static_cast<float>(static_cast<long>(update_context->get_milliseconds()) - m_animation_start_milliseconds) * 0.001f;
        if (m_animation_param > 0.0f)
        {
            anim_progress /= m_animation_param;
        }

        switch (m_animation_mode)
        {
        case _animation_mode_linear:
            if (m_animated_value != m_current_value && anim_progress > 0.0f)
            {
                if (m_animated_value < m_current_value)
                {
                    m_animated_value = real_min(m_animated_value + linear_step, m_current_value);
                }
                else
                {
                    m_animated_value = real_max(m_animated_value - linear_step, m_current_value);
                }
                changing = true;
            }
            break;

        case _animation_mode_exponential:
            if (m_animated_value != m_current_value && anim_progress > 0.0f)
            {
                m_animated_value += (m_current_value - m_animated_value) * real_min(1.0f, linear_step);
                changing = true;
            }
            break;

        case _animation_mode_interpolate:
            anim_progress = real_pin_0_1(anim_progress);
            m_animated_value = m_start_animated_value + (m_current_value - m_start_animated_value) * anim_progress;
            changing = (anim_progress > 0.0f && anim_progress < 1.0f);
            break;

        case _animation_mode_slot_machine:
        {
            anim_progress = real_pin_0_1(anim_progress);
            long temp_value = static_cast<long>(m_current_value);
            long place_count = 0;
            do
            {
                temp_value /= 10;
                place_count++;
            } while (temp_value > 0);
            place_count = int_max(m_digit_count, place_count);
            long completed_digits = static_cast<long>(anim_progress * static_cast<float>(place_count));
            m_animated_value = 0.0f;
            for (long digit_index = 0; digit_index < place_count - completed_digits; digit_index++)
            {
                m_animated_value *= 10.0f;
                m_animated_value += static_cast<float>(_random_range(get_local_random_seed_address(), NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 327, 1, 9));
            }
            long divisor = static_cast<long>(powf(10.0f, static_cast<float>(completed_digits)));
            if (divisor > 1)
            {
                m_animated_value *= static_cast<float>(divisor);
                m_animated_value += static_cast<float>(static_cast<long>(m_current_value) % divisor);
            }
            changing = (anim_progress > 0.0f && anim_progress < 1.0f);
        }
        break;
        }

        if (changing != was_animating && m_counting_sound_reference.index != NONE)
        {
            if (changing)
            {
                m_counting_sound_index = user_interface_play_looping_sound(m_counting_sound_reference.index);
            }
            else
            {
                user_interface_stop_looping_sound(m_counting_sound_index);
                m_counting_sound_index = NONE;
            }
        }
        m_last_update_time = update_context->get_milliseconds();
    }
}
