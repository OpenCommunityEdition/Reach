#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\debug_menu_sandbox_tools.cpp"

/* ---------- headers */

#include "interfacelib\debug_menu_sandbox_tools.h"

#include "interfacelib\debug_menu_sandbox_coordinate_manipulation.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\interface\debug_menu\debug_menu_main.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_map_variant_action.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_debug_menu_sandbox_tools::c_debug_menu_sandbox_tools(void) :
    c_debug_menu(NULL, "tools")
{
    m_coordinate_manipulation_menu = new c_debug_menu_sandbox_coordinate_manipulation();
    add_item(new c_debug_menu_item(this, "coordinate manipulation...", m_coordinate_manipulation_menu, true, true));
    add_item(new c_debug_menu_item(this, "reset orientation", NULL, true, true));
    add_item(new c_debug_menu_item_type_enum<c_sandbox_rotation_snap>(this, "rotation snap", &m_rotation_snap, true));
    m_delete_all_confirmation_menu = new c_debug_menu_sandbox_delete_all_confirmation();
    add_item(new c_debug_menu_item(this, "delete all of type", m_delete_all_confirmation_menu, true, true));
    m_running_megalo_item = new c_debug_menu_item_sandbox_running_megalo(this, "running megalo", true);
    add_item(m_running_megalo_item);
}

c_debug_menu_sandbox_delete_all_confirmation::c_debug_menu_sandbox_delete_all_confirmation(void) :
    c_debug_menu_sandbox_confirmation("Delete all?")
{
}

c_debug_menu_item_sandbox_running_megalo::c_debug_menu_item_sandbox_running_megalo(c_debug_menu * menu, char const * name, bool active) :
    c_debug_menu_item_type_enum<c_megalo_running>(menu, name, &m_running, active)
{
    m_running = false;
}

void c_debug_menu_item_sandbox_running_megalo::notify_left(void)
{
    c_debug_menu_item_type_enum<c_megalo_running>::notify_left();
    value_changed();
}

void c_debug_menu_item_sandbox_running_megalo::notify_right(void)
{
    c_debug_menu_item_type_enum<c_megalo_running>::notify_right();
    value_changed();
}

void c_debug_menu_item_sandbox_running_megalo::notify_selected(void)
{
    c_debug_menu_item_type::notify_selected();
    value_changed();
}

void c_debug_menu_item_sandbox_running_megalo::value_changed(void)
{
    c_sandbox_action sandbox_action;
    sandbox_action.construct_set_megalo_running(m_player_index, m_running != 0);
    sandbox_action.execute();
}

void c_debug_menu_sandbox_tools::initialize(long player_index, long object_index)
{
    m_player_index = player_index;
    m_object_index = object_index;
    m_rotation_snap = game_engine_sandbox_get_player_rotation_snap(player_index);

    bool valid_object = object_index != NONE;
    bool player_editing = game_engine_sandbox_is_player_editing_object(m_player_index);

    get_item(0)->set_active(valid_object && player_editing);
    get_item(1)->set_active(valid_object && player_editing);
    get_item(3)->set_active(valid_object);
    m_running_megalo_item->initialize(player_index);

    if (valid_object)
    {
        object_datum * object = (object_datum *)object_get_and_verify_type(object_index, NONE);
        if (player_editing)
        {
            m_coordinate_manipulation_menu->initialize(player_index, object_index);
        }

        s_variant_object_datum const * variant_object = game_engine_get_runtime_map_variant()->get_variant_object_datum(object->object.map_variant_index);
        m_delete_all_confirmation_menu->initialize(player_index, variant_object->definition_index, variant_object->object_type, variant_object->multiplayer_properties.team);
    }
}

void c_debug_menu_sandbox_delete_all_confirmation::initialize(long player_index, long object_definition_index, long object_type, long team_index)
{
    m_player_index = player_index;
    m_object_definition_index = object_definition_index;
    m_object_type = object_type;
    m_team_index = team_index;
}

void c_debug_menu_item_sandbox_running_megalo::initialize(long player_index)
{
    m_player_index = player_index;
    m_running = game_engine_sandbox_get_megalo_running();
}

void c_debug_menu_sandbox_tools::open(void)
{
    set_selection(0);
    set_enabled(true);
}

void c_debug_menu_sandbox_tools::update(void)
{
    c_debug_menu::update();

    if (m_rotation_snap_changed)
    {
        c_sandbox_action sandbox_action;
        sandbox_action.construct_set_rotation_snap(m_player_index, m_rotation_snap);
        sandbox_action.execute();
        m_rotation_snap_changed = false;
    }
}

void c_debug_menu_sandbox_tools::render(c_font_cache_base * font_cache, int16_point2d const & position)
{
    render_background(font_cache, position);
    render_title(font_cache, position);
    render_caption(font_cache, position);
    render_global_caption(font_cache, position);
    render_active_items(font_cache, position);
}

short c_debug_menu_sandbox_tools::get_num_items_to_render(void)
{
    long count = 0;
    for (long item_index = 0; item_index < get_num_items(); item_index++)
    {
        c_debug_menu_item * item = get_item((short)item_index);
        count += item->get_active();
    }

    return (short)count;
}

void c_debug_menu_sandbox_tools::render_active_items(c_font_cache_base * font_cache, int16_point2d const & position)
{
    long active_item_count = 0;
    for (short item_index = 0; item_index < get_num_items(); item_index++)
    {
        c_debug_menu_item * item = get_item(item_index);
        if (item->get_active())
        {
            real alpha = get_enabled() ? 0.7f : 0.1f;
            int16_point2d item_position;

            debug_menu_draw_rect(
                position.x,
                (short)(position.y + get_title_height() + active_item_count * get_item_height() + debug_menu_get_item_indent_y()),
                (short)(position.x + debug_menu_get_item_width()),
                (short)(position.y + get_title_height() + (active_item_count + 1) * get_item_height() - 2.0f * debug_menu_get_item_indent_y()),
                alpha,
                item->get_background_color());

            set_point2d(&item_position, position.x, (short)(position.y + get_title_height() + active_item_count * get_item_height()));
            item->render(font_cache, item_position);
            active_item_count++;
        }
    }
}

void c_debug_menu_sandbox_tools::notify_selected(short selection)
{
    if (selection == 1)
    {
        if (game_engine_sandbox_is_player_editing_object(m_player_index))
        {
            real_matrix4x3 object_transform;
            game_engine_sandbox_get_player_desired_object_transform(m_player_index, &object_transform);
            object_transform.matrix3x3 = *global_identity3x3;

            c_sandbox_action action;
            action.construct_set_desired_transform(m_player_index, m_object_index, &object_transform);
            action.execute();
        }
    }
    else if (selection == 2)
    {
        m_rotation_snap_changed = true;
    }
}

void c_debug_menu_sandbox_tools::notify_left(void)
{
    if (get_selection() == 2)
    {
        m_rotation_snap_changed = true;
    }
}

void c_debug_menu_sandbox_tools::notify_right(void)
{
    notify_left();
}

/* ---------- private code */
