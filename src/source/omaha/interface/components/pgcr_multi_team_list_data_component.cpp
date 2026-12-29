/* ---------- headers */

#include "omaha\interface\components\pgcr_multi_team_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_traits_structures.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\user_interface_networking.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\pgcr_multi_team_list_data_component.cpp"

/* ---------- constants */

enum
{
    k_pgcr_multi_team_list_data_component_type_name = 0x001000EA,
    k_pgcr_multi_team_list_data_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_pgcr_multi_team_list_data_component_properties[] =
{
    {
        { 0x000E032F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_multi_team_list_data_component,
            long,
            &c_pgcr_multi_team_list_data_component::get_item_count>,
        0
    },
    {
        { 0x000E0624, _cui_property_type_const_wchar_ptr, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_multi_team_list_data_component,
            &c_pgcr_multi_team_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_multi_team_list_data_component,
            wchar_t const *,
            &c_pgcr_multi_team_list_data_component::get_item_count,
            &c_pgcr_multi_team_list_data_component::get_team_name>,
        0
    },
    {
        { 0x000E0625, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_multi_team_list_data_component,
            &c_pgcr_multi_team_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_multi_team_list_data_component,
            long,
            &c_pgcr_multi_team_list_data_component::get_item_count,
            &c_pgcr_multi_team_list_data_component::get_team_place>,
        0
    },
    {
        { 0x000E0627, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_multi_team_list_data_component,
            &c_pgcr_multi_team_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<
            c_pgcr_multi_team_list_data_component,
            long,
            &c_pgcr_multi_team_list_data_component::get_item_count,
            &c_pgcr_multi_team_list_data_component::get_team_score>,
        0
    },
    {
        { 0x000E03CC, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_multi_team_list_data_component,
            long,
            &c_pgcr_multi_team_list_data_component::get_map_id>,
        0
    },
    {
        { 0x000E03D0, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_multi_team_list_data_component,
            wchar_t const *,
            &c_pgcr_multi_team_list_data_component::get_map_variant_name>,
        0
    },
    {
        { 0x000E0284, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_multi_team_list_data_component,
            wchar_t const *,
            &c_pgcr_multi_team_list_data_component::get_game_variant_name>,
        0
    },
    {
        { 0x000E0281, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_pgcr_multi_team_list_data_component,
            long,
            &c_pgcr_multi_team_list_data_component::get_game_variant_icon_index>,
        0
    },
    {
        { 0x000E062A, _cui_property_type_argb_color, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_multi_team_list_data_component,
            &c_pgcr_multi_team_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<
            c_pgcr_multi_team_list_data_component,
            argb_color,
            &c_pgcr_multi_team_list_data_component::get_item_count,
            &c_pgcr_multi_team_list_data_component::get_team_text_tint_color>,
        0
    },
    {
        { 0x000E061F, _cui_property_type_argb_color, 2, 0 },
        cui_object_component_get_property_element_count<
            c_pgcr_multi_team_list_data_component,
            &c_pgcr_multi_team_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<
            c_pgcr_multi_team_list_data_component,
            argb_color,
            &c_pgcr_multi_team_list_data_component::get_item_count,
            &c_pgcr_multi_team_list_data_component::get_team_bitmap_tint_color>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_multi_team_list_data_component>::g_instance =
{
    0,
    k_pgcr_multi_team_list_data_component_type_name,
    k_pgcr_multi_team_list_data_component_category,
    &cui_component_create<c_pgcr_multi_team_list_data_component>,
    &cui_component_clone<c_pgcr_multi_team_list_data_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_multi_team_list_data_component>::g_instance(
    g_pgcr_multi_team_list_data_component_properties,
    sizeof(g_pgcr_multi_team_list_data_component_properties) / sizeof(g_pgcr_multi_team_list_data_component_properties[0]));

/* ---------- public code */

c_pgcr_multi_team_list_data_component::c_pgcr_multi_team_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_pgcr_multi_team_list_data_component>::get(),
        c_cui_class_property_table<c_pgcr_multi_team_list_data_component>::get_instance()),
    m_item_count(0)
{
    memset(&m_team_indices, 0, sizeof(m_team_indices));
}

c_pgcr_multi_team_list_data_component::c_pgcr_multi_team_list_data_component(c_pgcr_multi_team_list_data_component const & other) :
    c_cui_object_component(other),
    m_team_indices(other.m_team_indices),
    m_team_text_tint_colors(other.m_team_text_tint_colors),
    m_team_bitmap_tint_colors(other.m_team_bitmap_tint_colors),
    m_team_names(other.m_team_names),
    m_item_count(other.m_item_count)
{
}

long c_pgcr_multi_team_list_data_component::get_item_count(void) const
{
    return m_item_count;
}

wchar_t const * c_pgcr_multi_team_list_data_component::get_team_name(long element_index) const
{
    if (element_index < 0 || element_index >= m_item_count)
    {
        return 0;
    }
    e_multiplayer_team team_index = static_cast<e_multiplayer_team>(m_team_indices[element_index]);
    return m_team_names.get(team_index);
}

long c_pgcr_multi_team_list_data_component::get_team_place(long element_index) const
{
    if (element_index < 0 || element_index >= m_item_count)
    {
        return -1;
    }
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    return game_results->teams[m_team_indices[element_index]].standing + 1;
}

long c_pgcr_multi_team_list_data_component::get_team_score(long element_index) const
{
    if (element_index < 0 || element_index >= m_item_count)
    {
        return -1;
    }
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    return game_results->teams[m_team_indices[element_index]].score;
}

long c_pgcr_multi_team_list_data_component::get_map_id(void) const
{
    long map_id = -1;
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    if (game_results != 0)
    {
        map_id = game_results->map_id;
    }
    return map_id;
}

wchar_t const * c_pgcr_multi_team_list_data_component::get_map_variant_name(void) const
{
    wchar_t const * map_variant_name = 0;
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    if (game_results != 0)
    {
        map_variant_name = game_results->map_variant_name;
    }
    return map_variant_name;
}

wchar_t const * c_pgcr_multi_team_list_data_component::get_game_variant_name(void) const
{
    wchar_t const * variant_name = 0;
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    if (game_results != 0)
    {
        variant_name = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_active_variant()->get_name();
    }
    return variant_name;
}

long c_pgcr_multi_team_list_data_component::get_game_variant_icon_index(void) const
{
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    long icon_index = -1;
    if (game_results != 0)
    {
        c_game_variant const * game_variant = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data);
        if (game_variant->get_game_engine_index() == _game_engine_type_megalogamengine
            || game_variant->get_game_engine_index() == _game_engine_type_sandbox)
        {
            icon_index = game_variant->get_custom_variant()->get_engine_icon_index();
        }
    }
    return icon_index;
}

void c_pgcr_multi_team_list_data_component::get_team_text_tint_color(long element_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(342, out_tint_color);
    *out_tint_color = m_team_text_tint_colors[element_index];
}

void c_pgcr_multi_team_list_data_component::get_team_bitmap_tint_color(long element_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(351, out_tint_color);
    *out_tint_color = m_team_bitmap_tint_colors[element_index];
}

/* ---------- private code */

void c_pgcr_multi_team_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_pgcr_multi_team_list_data_component::update_items(c_cui_update_context * update_context)
{
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    clear_items();
    if (game_results != 0)
    {
        for (unsigned long team_index = 0; team_index < k_maximum_team_count; team_index++)
        {
            if (game_results->teams[team_index].exists)
            {
                add_item(team_index);
            }
        }
        if (m_item_count > 0)
        {
            game_results_post_game_sort_team_indices_for_game_results(&m_team_indices[0], m_item_count, game_results);
        }
        c_game_variant const * game_variant = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data);
        m_team_names.update(game_variant);
        for (long item_index = 0; item_index < m_item_count; item_index++)
        {
            long team_index = m_team_indices[item_index];
            cui_color_preset_get_team_text_tint(game_variant, team_index, &m_team_text_tint_colors[item_index]);
            cui_color_preset_get_team_bitmap_tint(game_variant, team_index, &m_team_bitmap_tint_colors[item_index]);
        }
    }
}

void c_pgcr_multi_team_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

void c_pgcr_multi_team_list_data_component::add_item(long team_index)
{
    if (m_item_count >= 0 && m_item_count < m_team_indices.get_count())
    {
        m_team_indices[m_item_count] = team_index;
        m_item_count++;
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
