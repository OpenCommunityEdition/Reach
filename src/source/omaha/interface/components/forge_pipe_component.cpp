/* ---------- headers */

#include "omaha\interface\components\forge_pipe_component.h"

#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\player_mapping.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_forge_state.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario_map_variant.h"

#define k_forge_pipe_component_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\forge_pipe_component.cpp"

/* ---------- constants */

enum
{
    k_forge_pipe_component_type_name = 0x0010007D,
    k_forge_pipe_component_category = 13,
    k_string_id_forge_menu_create = 0x000204BA,
    k_string_id_forge_menu_object_properties = 0x000204BB,
    k_string_id_forge_menu_tools = 0x000204BC,
    k_string_id_forge_menu_object_palettes = 0x000204BD,
    k_string_id_forge_menu_object_entries = 0x000204BE,
    k_string_id_forge_menu_object_variants = 0x000204BF,
    k_string_id_forge_menu_object_properties_root = 0x000204C8,
    k_string_id_forge_menu_tools_root = 0x000204FD,
    k_string_id_forge_menu_object_properties_advanced = 0x00020506,
    k_string_id_forge_menu_position_edit = 0x00020508,
    k_string_id_forge_object_none = 0x00000138,
    k_string_id_forge_context_changed_event = 900,
    k_string_id_driving_controller_index = 0x000E01F0,
    k_string_id_is_tools_menu = 0x000E031A,
    k_cui_property_flags_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_forge_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_forge_pipe_component_type_name,
    k_forge_pipe_component_category,
    cui_component_create<c_forge_pipe_component>,
    cui_component_clone<c_forge_pipe_component>,
    cui_component_destroy,
};

static c_cui_long_property_enum_table::s_entry const g_forge_menu_type_enum_entries[] =
{
    { c_forge_pipe::_forge_menu_type_create, k_string_id_forge_menu_create },
    { c_forge_pipe::_forge_menu_type_object_properties, k_string_id_forge_menu_object_properties },
    { c_forge_pipe::_forge_menu_type_tools, k_string_id_forge_menu_tools },
};

c_cui_long_property_enum_table g_forge_menu_type_enum_table(
    g_forge_menu_type_enum_entries,
    sizeof(g_forge_menu_type_enum_entries) / sizeof(g_forge_menu_type_enum_entries[0]));

static s_cui_object_property_table_entry g_forge_pipe_component_properties[] =
{
    {
        {
            k_string_id_driving_controller_index,
            _cui_property_type_long,
            k_cui_property_flags_read_write,
            &g_controller_index_enum_table,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_forge_pipe_component::get_driving_controller_index>,
        cui_set_scalar_property_by_value<
            c_forge_pipe_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_forge_pipe_component::set_driving_controller_index>,
    },
    {
        {
            k_string_id_is_tools_menu,
            _cui_property_type_bool,
            k_cui_property_flags_read_write,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_forge_pipe_component,
            bool,
            &c_forge_pipe_component::get_is_tools_menu>,
        cui_set_scalar_property_by_value<
            c_forge_pipe_component,
            bool,
            &c_forge_pipe_component::set_is_tools_menu>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_forge_pipe_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_component>::get_instance(),
    g_forge_pipe_component_properties,
    sizeof(g_forge_pipe_component_properties) / sizeof(g_forge_pipe_component_properties[0]));

/* ---------- public code */

c_forge_pipe::c_forge_pipe(void) :
    c_cui_screen_pipe(),
    m_driving_controller_index(k_no_controller),
    m_last_update_milliseconds(static_cast<unsigned long>(NONE)),
    m_player_index(NONE),
    m_object_index(NONE),
    m_is_in_edit_mode(false),
    m_is_holding_item(false),
    m_is_highlighting_item(false),
    m_menu_type(k_forge_menu_type_count),
    m_current_stack_index(NONE),
    m_pending_close_event(0),
    m_menu_object_palettes(k_string_id_forge_menu_object_palettes, &m_menu_object_entries),
    m_menu_object_entries(k_string_id_forge_menu_object_entries, &m_menu_object_variants),
    m_menu_object_variants(k_string_id_forge_menu_object_variants),
    m_menu_object_properties(k_string_id_forge_menu_object_properties_root, &m_menu_object_properties_advanced),
    m_menu_object_properties_advanced(k_string_id_forge_menu_object_properties_advanced),
    m_menu_tools(k_string_id_forge_menu_tools_root, &m_menu_position_edit),
    m_menu_position_edit(k_string_id_forge_menu_position_edit),
    m_is_tools_menu(false)
{
    m_root_menus[_forge_menu_type_create] = &m_menu_object_palettes;
    m_root_menus[_forge_menu_type_object_properties] = &m_menu_object_properties;
    m_root_menus[_forge_menu_type_tools] = &m_menu_tools;
}

c_forge_menu_object_variants::c_forge_menu_object_variants(long menu_name) :
    c_forge_menu_fixed_size_base<32>(menu_name),
    m_player_index(NONE),
    m_palette_index(NONE),
    m_entry_index(NONE)
{
    m_owns_items = true;
}

c_forge_menu_object_entries::c_forge_menu_object_entries(long menu_name, c_forge_menu_object_variants * variants_menu) :
    c_forge_menu_fixed_size_base<256>(menu_name),
    m_variants_menu(variants_menu),
    m_player_index(NONE),
    m_palette_index(NONE)
{
    m_owns_items = true;
}

c_forge_menu_object_palettes::c_forge_menu_object_palettes(long menu_name, c_forge_menu_object_entries * entries_menu) :
    c_forge_menu_fixed_size_base<16>(menu_name),
    m_entries_menu(entries_menu),
    m_player_index(NONE)
{
    m_owns_items = true;
}

c_forge_pipe::~c_forge_pipe(void)
{
    if (m_pending_close_event != 0)
    {
        ui_track_delete(m_pending_close_event);
        m_pending_close_event = 0;
    }
}

void c_forge_pipe::update(c_cui_component const * component, c_cui_update_context * update_context)
{
    unsigned long current_milliseconds = update_context->get_milliseconds();
    if (m_last_update_milliseconds == NONE)
    {
        m_last_update_milliseconds = current_milliseconds - 1;
    }
    if (m_last_update_milliseconds != current_milliseconds)
    {
        update_frame(component, update_context);
        m_last_update_milliseconds = current_milliseconds;
    }
}

void c_forge_pipe::update_frame(c_cui_component const * component, c_cui_update_context * update_context)
{
    if (m_pending_close_event != 0)
    {
        ui_track_delete(m_pending_close_event);
        m_pending_close_event = 0;
    }

    if (VALID_CONTROLLER(m_driving_controller_index))
    {
        long player_index = player_mapping_get_player_by_input_controller(m_driving_controller_index);
        bool is_in_edit_mode = (player_index != NONE) ? game_engine_is_player_in_edit_mode(player_index, 0, 0) : false;
        long object_index = (player_index != NONE) ? game_engine_sandbox_get_target_object_index_for_player(player_index) : NONE;
        m_is_holding_item = (player_index != NONE) ? game_engine_sandbox_is_player_editing_object(player_index) : false;
        m_is_highlighting_item = (object_index != NONE);

        if (m_player_index != player_index || m_is_in_edit_mode != is_in_edit_mode || m_object_index != object_index)
        {
            m_player_index = player_index;
            m_object_index = object_index;
            m_is_in_edit_mode = is_in_edit_mode;
            m_highlighted_item_name = k_string_id_forge_object_none;

            if (m_object_index != NONE)
            {
                long const * object_definition_index_ptr = static_cast<long const *>(
                    (m_object_index != NONE) ? object_get_and_verify_type(m_object_index, static_cast<unsigned long>(NONE)) : 0);
                if (object_definition_index_ptr != 0 && *object_definition_index_ptr != NONE)
                {
                    m_highlighted_item_name = game_engine_get_runtime_map_variant()->get_display_name_from_object_definition_index(
                        *object_definition_index_ptr);
                }
            }

            m_menu_object_palettes.set_player_index(player_index);
            m_menu_object_palettes.refresh();
            m_menu_object_entries.set_player_index(player_index);
            m_menu_object_entries.refresh();
            m_menu_object_variants.set_player_index(player_index);
            m_menu_object_variants.refresh();
            m_menu_object_properties.set_player_index(player_index);
            m_menu_object_properties.set_object_index(object_index);
            m_menu_object_properties.refresh();
            m_menu_object_properties_advanced.set_player_index(player_index);
            m_menu_object_properties_advanced.set_object_index(object_index);
            m_menu_object_properties_advanced.refresh();
            m_menu_tools.set_player_index(player_index);
            m_menu_tools.set_object_index(object_index);
            m_menu_tools.refresh();
            m_menu_position_edit.set_player_index(player_index);
            m_menu_position_edit.set_object_index(object_index);
            m_menu_position_edit.refresh();

            if (m_menu_type == k_forge_menu_type_count)
            {
                c_static_wchar_string<256> menu_title_buffer;
                if (!m_is_tools_menu)
                {
                    if (m_object_index != NONE)
                    {
                        m_menu_type = _forge_menu_type_object_properties;
                    }
                    else
                    {
                        m_menu_type = _forge_menu_type_create;
                    }
                }
                else
                {
                    m_menu_type = _forge_menu_type_tools;
                }

                m_current_stack_index = NONE;
                descend(m_root_menus[m_menu_type]);

                {
                    bool restore_failed = false;
                    c_user_interface_forge_state * forge_state = user_interface_forge_state_get(m_driving_controller_index);
                    long saved_item_count = forge_state->get_stack_item_count(m_menu_type);
                    for (long stack_depth = 0; stack_depth < saved_item_count; stack_depth++)
                    {
                        long item_name = forge_state->get_stack_item_name(m_menu_type, stack_depth);
                        long item_index = get_menu_item_index_by_name(m_current_stack_index, item_name);
                        if (c_forge_menu_item_base * item = get_menu_item(m_current_stack_index, item_index))
                        {
                            set_current_item_index(m_current_stack_index, item_index);
                            if (stack_depth < saved_item_count - 1 && item->get_type() == c_forge_menu_item_base::_forge_menu_item_type_submenu)
                            {
                                c_forge_menu_item_action_base * action_item = item->get_as_action();
                                if (action_item != 0)
                                {
                                    action_item->do_action(this);
                                }
                            }
                        }
                        else
                        {
                            restore_failed = true;
                            break;
                        }
                    }

                    if (restore_failed)
                    {
                        m_current_stack_index = NONE;
                        descend(m_root_menus[m_menu_type]);
                    }
                }
            }
            else
            {
                c_cui_input_event input_event(
                    static_cast<e_event_type>(0),
                    m_driving_controller_index,
                    static_cast<e_controller_component>(30),
                    0);
                c_input_event_component::create_or_update(&m_pending_close_event, &input_event);
                if (m_pending_close_event != 0)
                {
                    m_pending_close_event->set_event_name(k_string_id_forge_context_changed_event);
                }
            }
        }
    }

    save_forge_state();
    c_forge_menu_base * current_menu = get_menu(m_current_stack_index);
    if (current_menu != 0)
    {
        current_menu->update();
    }
}

void c_forge_menu_object_variants::set_player_index(long player_index)
{
    m_player_index = player_index;
}

void c_forge_menu_object_entries::set_player_index(long player_index)
{
    m_player_index = player_index;
}

void c_forge_menu_object_palettes::set_player_index(long player_index)
{
    m_player_index = player_index;
}

void c_forge_menu_object_properties::set_player_index(long player_index)
{
    m_player_index = player_index;
}

void c_forge_menu_object_properties::set_object_index(long object_index)
{
    m_object_index = object_index;
}

void c_forge_menu_object_properties_advanced::set_player_index(long player_index)
{
    m_player_index = player_index;
}

void c_forge_menu_object_properties_advanced::set_object_index(long object_index)
{
    m_object_index = object_index;
}

void c_forge_menu_tools::set_player_index(long player_index)
{
    m_player_index = player_index;
}

void c_forge_menu_tools::set_object_index(long object_index)
{
    m_object_index = object_index;
}

void c_forge_menu_position_edit::set_player_index(long player_index)
{
    m_player_index = player_index;
}

void c_forge_menu_position_edit::set_object_index(long object_index)
{
    m_object_index = object_index;
}

long c_user_interface_forge_state::get_stack_item_count(c_forge_pipe::e_forge_menu_type menu_type)
{
    return m_menus[menu_type].stack_item_count;
}

void c_forge_pipe::save_forge_state(void)
{
    if (VALID_CONTROLLER(m_driving_controller_index) && VALID_INDEX(m_menu_type, k_forge_menu_type_count))
    {
        c_user_interface_forge_state * forge_state = user_interface_forge_state_get(m_driving_controller_index);
        forge_state->clear(m_menu_type);
        for (long stack_index = 0; stack_index <= m_current_stack_index; stack_index++)
        {
            c_forge_menu_item_base * item = get_menu_item(stack_index, get_initial_item_index(stack_index));
            if (item != 0)
            {
                forge_state->set_stack_item_name(m_menu_type, stack_index, item->get_name());
            }
        }
    }
}

long c_forge_pipe::get_stack_index(long stack_depth) const
{
    return m_current_stack_index + stack_depth;
}

void c_forge_pipe::ascend(void)
{
    if (m_current_stack_index > 0)
    {
        m_current_stack_index--;
        refresh();
    }
}

void c_forge_pipe::descend(c_forge_menu_base * menu)
{
    if (m_current_stack_index < m_menu_stack.get_count() - 1)
    {
        m_current_stack_index++;
        m_menu_stack[m_current_stack_index].menu = menu;
        m_menu_stack[m_current_stack_index].current_item_index = 0;
        refresh();
    }
}

void c_forge_pipe::refresh(void)
{
    m_menu_object_palettes.refresh();
    m_menu_object_entries.refresh();
    m_menu_object_variants.refresh();
    m_menu_object_properties.refresh();
    m_menu_object_properties_advanced.refresh();
    m_menu_tools.refresh();
    m_menu_position_edit.refresh();
}

long c_forge_pipe::get_menu_name(long stack_index) const
{
    long result = NONE;
    c_forge_menu_base * menu = get_menu(stack_index);
    if (menu != 0)
    {
        result = menu->get_name();
    }
    return result;
}

bool c_forge_pipe::get_menu_has_stats(long stack_index) const
{
    bool result = false;
    c_forge_menu_base * menu = get_menu(stack_index);
    if (menu != 0)
    {
        c_forge_menu_item_spinner_base * spinner;
        for (long item_index = 0; item_index < menu->get_item_count(); item_index++)
        {
            spinner = get_menu_item_as_spinner(stack_index, item_index);
            if (spinner != 0 && spinner->has_stats())
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

c_forge_menu_base * c_forge_pipe::get_menu(long stack_index) const
{
    c_forge_menu_base * result = 0;
    if (stack_index >= 0 && stack_index < m_menu_stack.get_count() && m_menu_stack[stack_index].menu != 0)
    {
        result = m_menu_stack[stack_index].menu;
    }
    return result;
}

c_forge_menu_item_base * c_forge_pipe::get_menu_item(long stack_index, long item_index) const
{
    c_forge_menu_item_base * result = 0;
    c_forge_menu_base * menu = get_menu(stack_index);
    if (menu != 0 && item_index >= 0 && item_index < menu->get_item_count())
    {
        result = menu->get_item(item_index);
    }
    return result;
}

c_forge_menu_item_action_base * c_forge_pipe::get_menu_item_as_action(long stack_index, long item_index) const
{
    c_forge_menu_item_action_base * result = 0;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_as_action();
    }
    return result;
}

c_forge_menu_item_spinner_base * c_forge_pipe::get_menu_item_as_spinner(long stack_index, long item_index) const
{
    c_forge_menu_item_spinner_base * result = 0;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_as_spinner();
    }
    return result;
}

long c_forge_pipe::get_menu_item_index_by_name(long stack_index, long item_name) const
{
    long result = NONE;
    if (c_forge_menu_base * menu = get_menu(stack_index))
    {
        for (long item_index = 0; item_index < menu->get_item_count(); item_index++)
        {
            c_forge_menu_item_base * item = menu->get_item(item_index);
            if (item != 0 && item->get_name() == item_name)
            {
                result = item_index;
                break;
            }
        }
    }
    return result;
}

long c_forge_pipe::get_item_count(long stack_index) const
{
    long result = 0;
    c_forge_menu_base * menu = get_menu(stack_index);
    if (menu != 0)
    {
        result = menu->get_item_count();
    }
    return result;
}

long c_forge_pipe::get_item_name(long stack_index, long item_index) const
{
    long result = NONE;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_name();
    }
    return result;
}

long c_forge_pipe::get_item_description(long stack_index, long item_index) const
{
    long result = NONE;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_description();
    }
    return result;
}

bool c_forge_pipe::get_item_enabled(long stack_index, long item_index) const
{
    bool result = false;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_enabled();
    }
    return result;
}

c_forge_menu_item_base::e_forge_menu_item_type c_forge_pipe::get_item_type(long stack_index, long item_index) const
{
    c_forge_menu_item_base::e_forge_menu_item_type result = c_forge_menu_item_base::k_forge_menu_item_type_count;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_type();
    }
    return result;
}

bool c_forge_pipe::get_item_has_stats(long stack_index, long item_index) const
{
    bool result = false;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->has_stats();
    }
    return result;
}

long c_forge_pipe::get_item_stat_cost(long stack_index, long item_index) const
{
    long result = 0;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_stat_cost();
    }
    return result;
}

long c_forge_pipe::get_item_stat_count_current(long stack_index, long item_index) const
{
    long result = 0;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_stat_count_current();
    }
    return result;
}

long c_forge_pipe::get_item_stat_count_min(long stack_index, long item_index) const
{
    long result = 0;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_stat_count_min();
    }
    return result;
}

long c_forge_pipe::get_item_stat_count_max(long stack_index, long item_index) const
{
    long result = 0;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_stat_count_max();
    }
    return result;
}

long c_forge_pipe::get_item_stat_count_remaining(long stack_index, long item_index) const
{
    long result = 0;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = item->get_stat_count_remaining();
    }
    return result;
}

void c_forge_pipe::do_item_action(long stack_index, long item_index)
{
    c_forge_menu_item_action_base * action_item = get_menu_item_as_action(stack_index, item_index);
    if (action_item != 0)
    {
        action_item->do_action(this);
    }
}

long c_forge_pipe::get_item_action_dialog_name(long stack_index, long item_index) const
{
    long result = NONE;
    c_forge_menu_item_action_base * action_item = get_menu_item_as_action(stack_index, item_index);
    if (action_item != 0)
    {
        result = action_item->get_dialog_name();
    }
    return result;
}

bool c_forge_pipe::get_item_is_spinner(long stack_index, long item_index) const
{
    bool result = false;
    c_forge_menu_item_base * item = get_menu_item(stack_index, item_index);
    if (item != 0)
    {
        result = (item->get_type() == c_forge_menu_item_base::_forge_menu_item_type_spinner);
    }
    return result;
}

c_forge_menu_value_list_base::e_forge_menu_value_type c_forge_pipe::get_item_spinner_type(long stack_index, long item_index, long value_index) const
{
    c_forge_menu_value_list_base::e_forge_menu_value_type result = c_forge_menu_value_list_base::k_forge_menu_value_type_count;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (c_forge_menu_value_list_base * value_list = (spinner != 0) ? spinner->get_value_list() : 0)
    {
        result = value_list->get_display_property_type(value_index);
    }
    return result;
}

long c_forge_pipe::get_item_spinner_count(long stack_index, long item_index) const
{
    long result = 0;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (c_forge_menu_value_list_base * value_list = (spinner != 0) ? spinner->get_value_list() : 0)
    {
        result = value_list->get_value_count();
    }
    return result;
}

char const * c_forge_pipe::get_item_spinner_name_string(long stack_index, long item_index, long value_index) const
{
    char const * result = 0;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (c_forge_menu_value_list_base * value_list = (spinner != 0) ? spinner->get_value_list() : 0)
    {
        result = value_list->get_display_name_string(value_index);
    }
    return result;
}

long c_forge_pipe::get_item_spinner_name_string_id(long stack_index, long item_index, long value_index) const
{
    long result = NONE;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (c_forge_menu_value_list_base * value_list = (spinner != 0) ? spinner->get_value_list() : 0)
    {
        result = value_list->get_display_name_string_id(value_index);
    }
    return result;
}

long c_forge_pipe::get_item_spinner_value(long stack_index, long item_index, long value_index) const
{
    long result = NONE;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (c_forge_menu_value_list_base * value_list = (spinner != 0) ? spinner->get_value_list() : 0)
    {
        result = value_list->get_display_value(value_index);
    }
    return result;
}

float c_forge_pipe::get_item_spinner_real(long stack_index, long item_index, long value_index) const
{
    float result = -1.0f;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (c_forge_menu_value_list_base * value_list = (spinner != 0) ? spinner->get_value_list() : 0)
    {
        result = value_list->get_display_real(value_index);
    }
    return result;
}

long c_forge_pipe::get_initial_item_index(long stack_index) const
{
    long result = NONE;
    if (stack_index >= 0 && stack_index < m_menu_stack.get_count())
    {
        result = m_menu_stack[stack_index].current_item_index;
    }
    return result;
}

void c_forge_pipe::set_current_item_index(long stack_index, long item_index)
{
    if (stack_index >= 0 && stack_index < m_menu_stack.get_count())
    {
        m_menu_stack[stack_index].current_item_index = item_index;
    }
}

long c_forge_pipe::get_initial_item_spinner_index(long stack_index, long item_index) const
{
    long result = NONE;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (spinner != 0)
    {
        result = spinner->get_item_value_index();
    }
    return result;
}

long c_forge_pipe::get_reset_item_spinner_index(long stack_index, long item_index) const
{
    long result = NONE;
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (spinner != 0 && spinner->get_needs_to_reset())
    {
        result = spinner->get_item_value_index();
    }
    return result;
}

void c_forge_pipe::set_item_spinner_index(long stack_index, long item_index, long spinner_index) const
{
    c_forge_menu_item_spinner_base * spinner = get_menu_item_as_spinner(stack_index, item_index);
    if (spinner != 0)
    {
        spinner->set_item_value_by_index(spinner_index);
    }
}

void c_forge_pipe::set_is_tools_menu(bool is_tools_menu)
{
    m_is_tools_menu = is_tools_menu;
}

void c_forge_pipe::set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_driving_controller_index = controller_index;
}

c_forge_pipe_component::c_forge_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_forge_pipe_component>::get(),
        c_cui_class_property_table<c_forge_pipe_component>::get_instance()),
    m_driving_controller_index(k_no_controller),
    m_is_tools_menu(false)
{
}

c_forge_pipe_component::c_forge_pipe_component(c_forge_pipe_component const & other) :
    c_screen_pipe_component(other),
    m_driving_controller_index(other.m_driving_controller_index),
    m_is_tools_menu(other.m_is_tools_menu)
{
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_forge_pipe_component::get_driving_controller_index(void) const
{
    return m_driving_controller_index;
}

void c_forge_pipe_component::set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
{
    m_driving_controller_index = controller_index;
}

bool c_forge_pipe_component::get_is_tools_menu(void) const
{
    return m_is_tools_menu;
}

void c_forge_pipe_component::set_is_tools_menu(bool is_tools_menu)
{
    m_is_tools_menu = is_tools_menu;
}

/* ---------- private code */

c_cui_screen_pipe * c_forge_pipe_component::do_create_pipe(void)
{
    c_forge_pipe * pipe = new (k_forge_pipe_component_file, 918, _ui_allocation_marker) c_forge_pipe();
    if (pipe != 0)
    {
        pipe->set_is_tools_menu(m_is_tools_menu);
    }
    return pipe;
}

void c_forge_pipe_component::do_update(c_cui_update_context * update_context)
{
    c_screen_pipe_component::do_update(update_context);
    c_forge_pipe * pipe = get_pipe();
    if (pipe != 0)
    {
        if (VALID_CONTROLLER(m_driving_controller_index))
        {
            pipe->set_driving_controller_index(m_driving_controller_index);
        }
        pipe->update(this, update_context);
    }
}
