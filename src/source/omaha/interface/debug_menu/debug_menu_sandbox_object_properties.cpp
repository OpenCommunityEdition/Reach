#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\debug_menu\\debug_menu_sandbox_object_properties.cpp"

/* ---------- headers */

#include "omaha\interface\debug_menu\debug_menu_sandbox_object_properties.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_sandbox_traits.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\scenario\scenario_map_variant_action.h"

/* ---------- constants */

float const s_shape_dimension_type_traits::k_minimum_value = 0.0f;
float const s_shape_dimension_type_traits::k_maximum_value = 100.0f;
float const s_shape_dimension_type_traits::k_increment = 0.5f;
float const s_shape_dimension_type_traits::k_large_increment = 5.0f;

/* ---------- prototypes */

long find_current_filter_index(char const * label_string);

/* ---------- globals */

static char const * g_sandbox_physics_mode_strings[] =
{
    "normal",
    "fixed",
    "phased"
};

/* ---------- public code */

c_debug_menu_sandbox_object_properties::c_debug_menu_sandbox_object_properties(void) :
    c_debug_menu(NULL, "Object Properties"),
    m_properties(),
    m_physics_mode(),
    m_shape(this, "shape", &m_properties.boundary_shape, true),
    m_radius(this, "radius", &m_properties.width_or_radius, true),
    m_width(this, "width", &m_properties.width_or_radius, true),
    m_top(this, "top", &m_properties.positive_height, true),
    m_bottom(this, "bottom", &m_properties.negative_height, true),
    m_length(this, "length", &m_properties.box_length, true)
{
    typedef c_enum<e_multiplayer_team_designator, char, _multiplayer_team_designator_none, k_multiplayer_team_designator_count, s_multiplayer_team_designator_string_resolver> t_team_designator;
    typedef c_flags<e_variant_placement_flags, unsigned char, k_variant_placement_flag_count, s_variant_placement_flags_string_resolver> t_placement_flags;

    add_item(new c_debug_menu_item_type_sandbox_megalo_label(this, &m_properties.megalo_label_index));
    add_item(new c_debug_menu_item_type_enum<t_team_designator>(this, "team", &m_properties.team_designator, true));
    add_item(new c_debug_menu_item_type_enum<c_sandbox_physics_mode>(this, "physics", &m_physics_mode, true));
    add_item(new c_debug_menu_item_type_template<unsigned char, t_type_traits<unsigned char> >(this, "respawn rate", &m_properties.spawn_time_in_seconds, true));
    add_item(new c_debug_menu_item_type_template<char, t_type_traits<char> >(this, "user data", &m_properties.user_data, true));
    add_item(new c_debug_menu_item_type_template<char, t_type_traits<char> >(this, "primary change color index", &m_properties.primary_change_color_index, true));
    add_item(new c_debug_menu_item_type_flags<t_placement_flags>(this, &m_properties.placement_flags, _variant_placement_is_shortcut_bit));
    add_item(new c_debug_menu_item_type_flags<t_placement_flags>(this, &m_properties.placement_flags, _variant_placement_hide_unless_required_bit));

    add_item(&m_shape);
    add_item(&m_radius);
    add_item(&m_width);
    add_item(&m_top);
    add_item(&m_bottom);
    add_item(&m_length);
}

c_debug_menu_item_type_sandbox_megalo_label::c_debug_menu_item_type_sandbox_megalo_label(c_debug_menu * menu, short * label_index) :
    c_debug_menu_item_type_template<short, t_type_traits<short> >(menu, "label", label_index, true)
{
}

void c_debug_menu_item_type_sandbox_megalo_label::notify_selected(void)
{
    notify_right();
}

void c_debug_menu_sandbox_object_properties::notify_left(void)
{
    m_properties_changed = true;
}

void c_debug_menu_sandbox_object_properties::notify_right(void)
{
    m_properties_changed = true;
}

void c_debug_menu_sandbox_object_properties::notify_selected(void)
{
    m_properties_changed = true;
}

void c_debug_menu_sandbox_object_properties::initialize(long player_index, long object_index, s_variant_multiplayer_object_properties_definition const * properties)
{
    m_player_index = player_index;
    m_object_index = object_index;
    m_properties = *properties;
    if (m_properties.placement_flags.test(_variant_placement_phased_bit))
    {
        m_physics_mode = _sandbox_physics_mode_phased;
    }
    else if (m_properties.placement_flags.test(_variant_placement_fixed_bit))
    {
        m_physics_mode = _sandbox_physics_mode_fixed;
    }
    else
    {
        m_physics_mode = _sandbox_physics_mode_normal;
    }
    m_properties_changed = false;
}

void c_debug_menu_sandbox_object_properties::update(void)
{
    c_debug_menu::update();
    check_for_shape_change();
    if (m_properties_changed)
    {
        apply_properties();
        m_properties_changed = false;
    }
}

void c_debug_menu_sandbox_object_properties::render(c_font_cache_base * font_cache, int16_point2d const & position)
{
    render_background(font_cache, position);
    render_title(font_cache, position);
    render_caption(font_cache, position);
    render_global_caption(font_cache, position);
    render_active_items(font_cache, position);
}

void c_debug_menu_sandbox_object_properties::notify_closed(void)
{
    apply_properties();
}

short c_debug_menu_sandbox_object_properties::get_num_items_to_render(void)
{
    long count = 0;
    for (long item_index = 0; item_index < get_num_items(); item_index++)
    {
        c_debug_menu_item * item = get_item(static_cast<short>(item_index));
        count += item->get_active();
    }
    return static_cast<short>(count);
}

void c_debug_menu_sandbox_object_properties::render_active_items(c_font_cache_base * font_cache, int16_point2d const & position)
{
    long active_index = 0;
    for (short item_index = 0; item_index < get_num_items(); item_index++)
    {
        c_debug_menu_item * item = get_item(item_index);
        if (item->get_active())
        {
            float const alpha = get_enabled() ? 0.7f : 0.1f;
            debug_menu_draw_rect(
                position.x,
                static_cast<short>(position.y + get_title_height() + active_index * get_item_height() + debug_menu_get_item_indent_y()),
                static_cast<short>(position.x + debug_menu_get_item_width()),
                static_cast<short>(position.y + get_title_height() + (active_index + 1) * get_item_height() - 2.0f * debug_menu_get_item_indent_y()),
                alpha,
                item->get_background_color());

            int16_point2d render_position;
            set_point2d(&render_position, position.x, static_cast<short>(position.y + get_title_height() + active_index * get_item_height()));
            item->render(font_cache, render_position);
            active_index++;
        }
    }
}

void c_debug_menu_sandbox_object_properties::check_for_shape_change(void)
{
    switch (m_properties.boundary_shape)
    {
    case _multiplayer_object_boundary_shape_unused:
        m_radius.set_active(false);
        m_width.set_active(false);
        m_top.set_active(false);
        m_bottom.set_active(false);
        m_length.set_active(false);
        break;
    case _multiplayer_object_boundary_shape_sphere:
        m_radius.set_active(true);
        m_width.set_active(false);
        m_top.set_active(false);
        m_bottom.set_active(false);
        m_length.set_active(false);
        break;
    case _multiplayer_object_boundary_shape_cylinder:
        m_radius.set_active(true);
        m_width.set_active(false);
        m_top.set_active(true);
        m_bottom.set_active(true);
        m_length.set_active(false);
        break;
    case _multiplayer_object_boundary_shape_box:
        m_radius.set_active(false);
        m_width.set_active(true);
        m_top.set_active(true);
        m_bottom.set_active(true);
        m_length.set_active(true);
        break;
    }
}

void c_debug_menu_sandbox_object_properties::apply_properties(void)
{
    c_sandbox_action action;
    switch (m_physics_mode)
    {
    case _sandbox_physics_mode_normal:
        m_properties.placement_flags.set(_variant_placement_fixed_bit, false);
        m_properties.placement_flags.set(_variant_placement_phased_bit, false);
        break;
    case _sandbox_physics_mode_fixed:
        m_properties.placement_flags.set(_variant_placement_fixed_bit, true);
        m_properties.placement_flags.set(_variant_placement_phased_bit, false);
        break;
    case _sandbox_physics_mode_phased:
        m_properties.placement_flags.set(_variant_placement_fixed_bit, true);
        m_properties.placement_flags.set(_variant_placement_phased_bit, true);
        break;
    }

    action.construct_edit_object_properties(m_player_index, m_object_index, &m_properties);
    action.execute();
}

void s_sandbox_physics_mode_string_resolver::to_string(e_sandbox_physics_mode value, c_static_string<64> * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(249, (long)value >= (long)c_sandbox_physics_mode::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(249, (long)value < (long)c_sandbox_physics_mode::k_maximum_value_plus_one);
    value = static_cast<e_sandbox_physics_mode>(PIN(value, 0, k_sandbox_physics_mode_count - 1));
    buffer->set(g_sandbox_physics_mode_strings[value]);
}

void c_debug_menu_item_type_sandbox_megalo_label::notify_left(void)
{
    c_game_engine_sandbox_variant const * variant = current_game_variant()->get_sandbox_variant();
    if (variant->get_label_string_count() == 0)
    {
        *m_value = NONE;
    }
    else
    {
        long filter_index = *m_value == NONE ? NONE : find_current_filter_index(reinterpret_cast<char const *>(game_engine_get_runtime_map_variant()->m_megalo_labels.get(*m_value)));
        if (filter_index == NONE)
        {
            filter_index = variant->get_label_string_count() - 1;
        }
        else
        {
            filter_index--;
        }

        if (filter_index != NONE)
        {
            char const * label = variant->get_label_string(filter_index);
            *m_value = static_cast<short>(game_engine_get_runtime_map_variant()->m_megalo_labels.find(reinterpret_cast<utf8 const *>(label)));
        }
        else
        {
            *m_value = NONE;
        }
    }
}

long find_current_filter_index(char const * label_string)
{
    c_game_engine_sandbox_variant const * sandbox_variant = current_game_variant()->get_sandbox_variant();
    long result = NONE;
    for (long index = 0; index < sandbox_variant->get_label_string_count(); index++)
    {
        char const * label = sandbox_variant->get_label_string(index);
        if (strncmp(label_string, label, 32) == 0)
        {
            result = index;
            break;
        }
    }
    return result;
}

void c_debug_menu_item_type_sandbox_megalo_label::notify_right(void)
{
    c_game_engine_sandbox_variant const * variant = current_game_variant()->get_sandbox_variant();
    if (variant->get_label_string_count() == 0)
    {
        *m_value = NONE;
    }
    else
    {
        long filter_index = *m_value == NONE ? NONE : find_current_filter_index(reinterpret_cast<char const *>(game_engine_get_runtime_map_variant()->m_megalo_labels.get(*m_value)));
        if (filter_index == variant->get_label_string_count() - 1)
        {
            filter_index = NONE;
        }
        else
        {
            filter_index++;
        }

        if (filter_index != NONE)
        {
            char const * label = variant->get_label_string(filter_index);
            *m_value = static_cast<short>(game_engine_get_runtime_map_variant()->m_megalo_labels.find(reinterpret_cast<utf8 const *>(label)));
        }
        else
        {
            *m_value = NONE;
        }
    }
}

void c_debug_menu_item_type_sandbox_megalo_label::to_string(char * buffer, long buffer_size)
{
    c_map_variant const * map_variant = game_engine_get_runtime_map_variant();
    if (*m_value == NONE)
    {
        csnzprintf(buffer, buffer_size, "NONE");
    }
    else if (VALID_INDEX(*m_value, map_variant->m_megalo_labels.count()))
    {
        csnzprintf(buffer, buffer_size, "%s", map_variant->m_megalo_labels.get(*m_value));
    }
    else
    {
        csnzprintf(buffer, buffer_size, "INVALID");
    }
}
