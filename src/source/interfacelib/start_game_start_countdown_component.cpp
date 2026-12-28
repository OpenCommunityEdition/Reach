/* ---------- headers */

#include "interfacelib\start_game_start_countdown_component.h"

#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

static c_cui_long_property_enum_table::s_entry const g_countdown_sound_type_enum_entries[] =
{
    { c_start_game_start_countdown_component::_countdown_sound_type_none, k_string_id_invalid },
    { c_start_game_start_countdown_component::_countdown_sound_type_standard, k_string_id_invalid },
    { c_start_game_start_countdown_component::_countdown_sound_type_quiet, k_string_id_invalid }
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table g_countdown_sound_type_enum_table(
    g_countdown_sound_type_enum_entries,
    sizeof(g_countdown_sound_type_enum_entries) / sizeof(g_countdown_sound_type_enum_entries[0]));

template c_cui_component * cui_component_create<c_start_game_start_countdown_component>(void);
template c_cui_component * cui_component_clone<c_start_game_start_countdown_component>(c_cui_component const *);

template bool cui_get_scalar_property_by_return_value<
    c_start_game_start_countdown_component,
    c_start_game_start_countdown_component::t_countdown_sound_type_enum,
    &c_start_game_start_countdown_component::get_sound_type>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_start_game_start_countdown_component,
    c_start_game_start_countdown_component::t_countdown_sound_type_enum,
    &c_start_game_start_countdown_component::set_sound_type>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_start_game_start_countdown_component,
    long,
    &c_start_game_start_countdown_component::get_countdown_accelerate_limit>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_start_game_start_countdown_component,
    long,
    &c_start_game_start_countdown_component::set_countdown_accelerate_limit>(void *, long, s_cui_property_value const *);

template bool cui_get_scalar_property_by_return_value<
    c_start_game_start_countdown_component,
    long,
    &c_start_game_start_countdown_component::get_sound_warn_time>(void const *, long, s_cui_property_value *);

template bool cui_set_scalar_property_by_value<
    c_start_game_start_countdown_component,
    long,
    &c_start_game_start_countdown_component::set_sound_warn_time>(void *, long, s_cui_property_value const *);

static s_cui_object_property_table_entry g_start_game_start_countdown_component_properties[] =
{
    {
        { 0x000E018F, _cui_property_type_long, 1, &g_countdown_sound_type_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_start_game_start_countdown_component,
            c_start_game_start_countdown_component::t_countdown_sound_type_enum,
            &c_start_game_start_countdown_component::get_sound_type>,
        cui_set_scalar_property_by_value<
            c_start_game_start_countdown_component,
            c_start_game_start_countdown_component::t_countdown_sound_type_enum,
            &c_start_game_start_countdown_component::set_sound_type>
    },
    {
        { 0x000E018E, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_start_game_start_countdown_component,
            long,
            &c_start_game_start_countdown_component::get_countdown_accelerate_limit>,
        cui_set_scalar_property_by_value<
            c_start_game_start_countdown_component,
            long,
            &c_start_game_start_countdown_component::set_countdown_accelerate_limit>
    },
    {
        { 0x000E0190, _cui_property_type_long, 1, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_start_game_start_countdown_component,
            long,
            &c_start_game_start_countdown_component::get_sound_warn_time>,
        cui_set_scalar_property_by_value<
            c_start_game_start_countdown_component,
            long,
            &c_start_game_start_countdown_component::set_sound_warn_time>
    }
};

s_cui_component_description const c_cui_class_component_description<c_start_game_start_countdown_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x0010013F,
    9,
    &cui_component_create<c_start_game_start_countdown_component>,
    &cui_component_clone<c_start_game_start_countdown_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_start_game_start_countdown_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_start_game_start_countdown_component_properties,
    sizeof(g_start_game_start_countdown_component_properties) / sizeof(g_start_game_start_countdown_component_properties[0]));

/* ---------- public code */

c_start_game_start_countdown_component::c_start_game_start_countdown_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_start_game_start_countdown_component>::get(),
        c_cui_class_property_table<c_start_game_start_countdown_component>::get_instance()),
    m_sound_type(_countdown_sound_type_none),
    m_countdown_accelerate_limit(4),
    m_sound_warn_time(3),
    m_last_warned_second(-1)
{
}

c_start_game_start_countdown_component::c_start_game_start_countdown_component(c_start_game_start_countdown_component const & other) :
    c_event_handler_component(other),
    m_sound_type(other.m_sound_type),
    m_countdown_accelerate_limit(other.m_countdown_accelerate_limit),
    m_sound_warn_time(other.m_sound_warn_time),
    m_last_warned_second(other.m_last_warned_second)
{
}

c_start_game_start_countdown_component::t_countdown_sound_type_enum c_start_game_start_countdown_component::get_sound_type(void) const
{
    return t_countdown_sound_type_enum(m_sound_type);
}

void c_start_game_start_countdown_component::set_sound_type(t_countdown_sound_type_enum sound_type)
{
    m_sound_type = sound_type;
}

long c_start_game_start_countdown_component::get_countdown_accelerate_limit(void) const
{
    return m_countdown_accelerate_limit;
}

void c_start_game_start_countdown_component::set_countdown_accelerate_limit(long countdown_accelerate_limit)
{
    m_countdown_accelerate_limit = countdown_accelerate_limit;
}

long c_start_game_start_countdown_component::get_sound_warn_time(void) const
{
    return m_sound_warn_time;
}

void c_start_game_start_countdown_component::set_sound_warn_time(long sound_warn_time)
{
    m_sound_warn_time = sound_warn_time;
}

/* ---------- private code */

void c_start_game_start_countdown_component::do_update(c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    long countdown_second = int_max(user_interface_squad_get_countdown_timer() - 1, 0L);
    if (user_interface_squad_in_or_after_countdown()
        && countdown_second < m_sound_warn_time + 1
        && countdown_second < m_last_warned_second)
    {
        if (m_sound_type == _countdown_sound_type_standard)
        {
            update_context->play_sound(static_cast<e_user_interface_sound>(countdown_second == 0 ? 68 : 67));
        }
        else if (m_sound_type == _countdown_sound_type_quiet)
        {
            update_context->play_sound(static_cast<e_user_interface_sound>(countdown_second == 0 ? 70 : 69));
        }
    }
    m_last_warned_second = countdown_second;
}

void c_start_game_start_countdown_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (input_event)
    {
        e_gui_game_mode ui_game_mode;
        if (user_interface_squad_local_peer_is_leader())
        {
            if (user_interface_squad_start_countdown_timer(input_event->get_controller_index(), 6, get_countdown_accelerate_limit()))
            {
                ui_game_mode = user_interface_squad_get_ui_game_mode();
                e_controller_index saved_controller = user_interface_networking_get_saved_game_controller();
                if (ui_game_mode == static_cast<e_gui_game_mode>(1)
                    && user_interface_squad_get_player_count() == 1
                    && saved_controller >= 0
                    && saved_controller < k_number_of_controllers)
                {
                }
                else
                {
                    user_interface_set_reload_from_persistent_storage(k_no_controller);
                }
            }
            else
            {
                update_context->play_sound(_ui_global_sound_effect_failure);
            }
        }
        else if (user_interface_squad_in_or_after_countdown())
        {
            user_interface_squad_start_countdown_timer(input_event->get_controller_index(), 6, get_countdown_accelerate_limit());
        }
    }
}
