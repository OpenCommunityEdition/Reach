/* ---------- headers */

#include <stdlib.h>
#include <string.h>

#include "omaha\interface\components\pgcr_multi_medal_list_data_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_rewards\player_medals.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_argb_color_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_emblem_info_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_identifier_property.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\pgcr_multi_medal_list_data_component.cpp"

/* ---------- constants */

enum
{
    k_pgcr_multi_medal_list_data_component_type_name = 0x001000E6,
    k_pgcr_multi_medal_list_data_component_category = 9,

    k_property_item_count = 0x000E032F,
    k_property_medal_type = 0x000E0431,
    k_property_medal_name = 0x000E042F,
    k_property_medal_count = 0x000E042A,
    k_property_medal_sprite_index = 0x000E0430,
    k_property_player_configuration = 0x000E049D,
    k_property_emblem_info = 0x000E01FC,
    k_property_player_identifier = 0x000E04B4,
    k_property_player_base_text_tint_color = 0x000E0494,
    k_property_player_base_bitmap_tint_color = 0x000E0493,
    k_property_player_team_text_tint_color = 0x000E04F8,
    k_property_player_team_bitmap_tint_color = 0x000E04F6,
    k_property_player_text_tint_color = 0x000E04FA,
    k_property_player_bitmap_tint_color = 0x000E0495,
};

enum e_medal_class
{
    _medal_class_spree = 0,
    _medal_class_multikill = 1,
    _medal_class_style = 2,
    _medal_class_weapon = 3,
    _medal_class_vehicle = 4,
    _medal_class_objective = 5,
    _medal_class_rare = 6,
    k_medal_class_count = 7,
};

/* ---------- definitions */

typedef c_enum_no_init<e_medal_class, unsigned char, 0, k_medal_class_count> t_medal_class_enum;

/* ---------- prototypes */

static c_game_results const * get_game_results(void);
static s_game_results_player_data const * get_player_data(c_game_results const * game_results, long player_index);
static s_game_results_player_data const * get_player_data(long player_index);
static int __cdecl medal_record_compare(void const * lhs, void const * rhs);

/* ---------- globals */

static s_cui_object_property_table_entry g_pgcr_multi_medal_list_data_component_properties[] =
{
    {
        { k_property_item_count, _cui_property_type_long, 2, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_pgcr_multi_medal_list_data_component, long, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        NULL,
    },
    {
        { k_property_medal_type, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_medal_list_data_component, unsigned char, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_medal_type>,
        NULL,
    },
    {
        { k_property_medal_name, _cui_property_type_const_wchar_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_medal_list_data_component, wchar_t const *, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_medal_name>,
        NULL,
    },
    {
        { k_property_medal_count, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_medal_list_data_component, long, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_medal_count>,
        NULL,
    },
    {
        { k_property_medal_sprite_index, _cui_property_type_long, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_medal_list_data_component, long, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_medal_sprite_index>,
        NULL,
    },
    {
        { k_property_player_configuration, _cui_property_type_player_configuration_ptr, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_return_value<c_pgcr_multi_medal_list_data_component, s_player_configuration const *, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_configuration>,
        NULL,
    },
    {
        { k_property_emblem_info, _cui_property_type_emblem_info, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, s_emblem_info, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_emblem_info>,
        NULL,
    },
    {
        { k_property_player_identifier, _cui_property_type_player_identifier, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_try_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, s_player_identifier, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_identifier>,
        NULL,
    },
    {
        { k_property_player_base_text_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, argb_color, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_base_text_tint_color>,
        NULL,
    },
    {
        { k_property_player_base_bitmap_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, argb_color, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_base_bitmap_tint_color>,
        NULL,
    },
    {
        { k_property_player_team_text_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, argb_color, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_team_text_tint_color>,
        NULL,
    },
    {
        { k_property_player_team_bitmap_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, argb_color, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_team_bitmap_tint_color>,
        NULL,
    },
    {
        { k_property_player_text_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, argb_color, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_text_tint_color>,
        NULL,
    },
    {
        { k_property_player_bitmap_tint_color, _cui_property_type_argb_color, 2, NULL },
        cui_object_component_get_property_element_count<c_pgcr_multi_medal_list_data_component, &c_pgcr_multi_medal_list_data_component::get_item_count>,
        cui_get_array_property_element_by_out_pointer<c_pgcr_multi_medal_list_data_component, argb_color, &c_pgcr_multi_medal_list_data_component::get_item_count, &c_pgcr_multi_medal_list_data_component::get_player_bitmap_tint_color>,
        NULL,
    },
};

s_cui_component_description const c_cui_class_component_description<c_pgcr_multi_medal_list_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_object_component>::get()),
    k_pgcr_multi_medal_list_data_component_type_name,
    k_pgcr_multi_medal_list_data_component_category,
    cui_component_create<c_pgcr_multi_medal_list_data_component>,
    cui_component_clone<c_pgcr_multi_medal_list_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_multi_medal_list_data_component>::g_instance(
    g_pgcr_multi_medal_list_data_component_properties,
    sizeof(g_pgcr_multi_medal_list_data_component_properties) / sizeof(g_pgcr_multi_medal_list_data_component_properties[0]));

/* ---------- public code */

c_pgcr_multi_medal_list_data_component::c_pgcr_multi_medal_list_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_pgcr_multi_medal_list_data_component>::get(),
        c_cui_class_property_table<c_pgcr_multi_medal_list_data_component>::get_instance()),
    m_item_count(0)
{
    memset(&m_items, 0, sizeof(m_items));
}

c_pgcr_multi_medal_list_data_component::c_pgcr_multi_medal_list_data_component(c_pgcr_multi_medal_list_data_component const & other) :
    c_cui_object_component(other),
    m_items(other.m_items),
    m_medal_names(other.m_medal_names),
    m_player_base_text_tint_colors(other.m_player_base_text_tint_colors),
    m_player_base_bitmap_tint_colors(other.m_player_base_bitmap_tint_colors),
    m_player_team_text_tint_colors(other.m_player_team_text_tint_colors),
    m_player_team_bitmap_tint_colors(other.m_player_team_bitmap_tint_colors),
    m_item_count(other.m_item_count)
{
}

unsigned char c_pgcr_multi_medal_list_data_component::get_medal_type(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return 0;
    }
    return m_items[item_index].medal_type;
}

wchar_t const * c_pgcr_multi_medal_list_data_component::get_medal_name(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NULL;
    }
    return m_medal_names[item_index].get_string();
}

long c_pgcr_multi_medal_list_data_component::get_medal_count(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return 0;
    }
    return m_items[item_index].medal_count;
}

long c_pgcr_multi_medal_list_data_component::get_medal_sprite_index(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return 0;
    }
    return m_items[item_index].medal_sprite_index;
}

s_player_configuration const * c_pgcr_multi_medal_list_data_component::get_player_configuration(long item_index) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return NULL;
    }
    s_game_results_player_data const * player_data = get_player_data(m_items[item_index].player_index);
    return reinterpret_cast<s_player_configuration const *>(player_data->configuration_data);
}

bool c_pgcr_multi_medal_list_data_component::get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    s_game_results_player_data const * player_data = get_player_data(m_items[item_index].player_index);
    memcpy(out_emblem_info, reinterpret_cast<unsigned char const *>(player_data) + 0x40, sizeof(s_emblem_info));
    return true;
}

bool c_pgcr_multi_medal_list_data_component::get_player_identifier(long item_index, s_player_identifier * out_player_identifier) const
{
    if (item_index < 0 || item_index >= m_item_count)
    {
        return false;
    }
    s_game_results_player_data const * player_data = get_player_data(m_items[item_index].player_index);
    memcpy(out_player_identifier, reinterpret_cast<unsigned char const *>(player_data) + 0x07, 8);
    return true;
}

void c_pgcr_multi_medal_list_data_component::get_player_base_text_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(556, out_tint_color);
    *out_tint_color = m_player_base_text_tint_colors[item_index];
}

void c_pgcr_multi_medal_list_data_component::get_player_base_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(565, out_tint_color);
    *out_tint_color = m_player_base_bitmap_tint_colors[item_index];
}

void c_pgcr_multi_medal_list_data_component::get_player_team_text_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(574, out_tint_color);
    *out_tint_color = m_player_team_text_tint_colors[item_index];
}

void c_pgcr_multi_medal_list_data_component::get_player_team_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
{
    assert_tag_debug_untracked_jul_11_2011(583, out_tint_color);
    *out_tint_color = m_player_team_bitmap_tint_colors[item_index];
}

void c_pgcr_multi_medal_list_data_component::get_player_text_tint_color(long item_index, argb_color * out_tint_color) const
{
    c_game_results const * game_results = get_game_results();
    if (game_results != NULL && *reinterpret_cast<bool const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD0))
    {
        get_player_team_text_tint_color(item_index, out_tint_color);
    }
    else
    {
        get_player_base_text_tint_color(item_index, out_tint_color);
    }
}

void c_pgcr_multi_medal_list_data_component::get_player_bitmap_tint_color(long item_index, argb_color * out_tint_color) const
{
    c_game_results const * game_results = get_game_results();
    if (game_results != NULL && *reinterpret_cast<bool const *>(reinterpret_cast<unsigned char const *>(game_results) + 0xD0))
    {
        get_player_team_bitmap_tint_color(item_index, out_tint_color);
    }
    else
    {
        get_player_base_bitmap_tint_color(item_index, out_tint_color);
    }
}

/* ---------- protected code */

void c_pgcr_multi_medal_list_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

/* ---------- private code */

void c_pgcr_multi_medal_list_data_component::clear_items(void)
{
    m_item_count = 0;
}

long c_pgcr_multi_medal_list_data_component::add_item(s_medal_record const * record)
{
    long item_index = NONE;
    if (m_item_count >= 0 && m_item_count < m_items.get_count())
    {
        memcpy(&m_items[m_item_count], record, sizeof(s_medal_record));
        item_index = m_item_count;
        m_item_count = m_item_count + 1;
    }
    return item_index;
}

void c_pgcr_multi_medal_list_data_component::update_items(c_cui_update_context * update_context)
{
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    clear_items();
    if (game_results != NULL)
    {
        s_medal_record temp_records[k_maximum_players * s_game_medal_definition::k_maximum_game_medal_definitions];
        short temp_record_count = 0;
        for (short player_index = 0; player_index < k_maximum_players; player_index++)
        {
            if (game_results->players[player_index].exists)
            {
                s_game_results_player_statistics const * statistics = &game_results->player_statistics[player_index];
                for (short medal_index = 0; medal_index < s_game_medal_definition::k_maximum_game_medal_definitions; medal_index++)
                {
                    if ((&statistics->statistics[161])[medal_index].value > 0)
                    {
                        s_game_medal_definition const * medal_definition = game_medal_definition_get(medal_index);
                        assert_tag_debug_untracked_jul_11_2011(377, VALID_INDEX(temp_record_count, NUMBEROF(temp_records)));
                        temp_records[temp_record_count].medal_type = static_cast<unsigned char>(medal_index);
                        temp_records[temp_record_count].player_index = static_cast<unsigned char>(player_index);
                        temp_records[temp_record_count].medal_count = static_cast<short>((&statistics->statistics[161])[medal_index].value);
                        temp_records[temp_record_count].medal_sprite_index = static_cast<unsigned char>(medal_definition->sequence_index);
                        temp_record_count++;
                    }
                }
            }
        }

        if (temp_record_count > 0)
        {
            qsort(temp_records, temp_record_count, sizeof(s_medal_record), medal_record_compare);
        }

        for (short last_medal_class = NONE, record_index = 0; record_index < temp_record_count && m_item_count < 3; record_index++)
        {
            short medal_index = temp_records[record_index].medal_type;
            short medal_class = static_cast<short>(reinterpret_cast<t_medal_class_enum const *>(&game_medal_definition_get(medal_index)->medal_class)->operator e_medal_class());
            if (medal_class != last_medal_class ||
                medal_class >= 6 ||
                (medal_class < 2 && (3 - m_item_count >= temp_record_count - record_index)))
            {
                last_medal_class = medal_class;
                long item_index = add_item(&temp_records[record_index]);
                if (item_index != NONE)
                {
                    s_user_interface_shared_globals const * ui_shared_globals = user_interface_shared_tag_globals_try_and_get();
                    s_game_results_player_data const * player_data = get_player_data(game_results, m_items[item_index].player_index);
                    if (ui_shared_globals != NULL && ui_shared_globals->ui_string_list.index != NONE)
                    {
                        string_list_get_interface_string(ui_shared_globals->ui_string_list.index, game_medal_definition_get(medal_index)->name, &m_medal_names[m_item_count - 1], NULL);
                    }

                    cui_color_preset_get_player_text_tint(
                        reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->client.change_color_index[0],
                        &m_player_base_text_tint_colors[item_index]);
                    cui_color_preset_get_player_bitmap_tint(
                        reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->client.change_color_index[0],
                        &m_player_base_bitmap_tint_colors[item_index]);
                    e_multiplayer_team team = reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->host.team_index;
                    if (team != _multiplayer_team_none)
                    {
                        c_game_variant const * game_variant = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data);
                        cui_color_preset_get_team_text_tint(game_variant, team, &m_player_team_text_tint_colors[item_index]);
                        cui_color_preset_get_team_bitmap_tint(game_variant, team, &m_player_team_bitmap_tint_colors[item_index]);
                    }
                    else
                    {
                        m_player_team_text_tint_colors[item_index] = m_player_base_text_tint_colors[item_index];
                        m_player_team_bitmap_tint_colors[item_index] = m_player_base_bitmap_tint_colors[item_index];
                    }
                }
            }
        }
    }
}

static c_game_results const * get_game_results(void)
{
    return user_interface_networking_get_final_game_results();
}

static s_game_results_player_data const * get_player_data(c_game_results const * game_results, long player_index)
{
    s_game_results_player_data const * player_data = &game_results->players[player_index];
    assert_tag_debug_untracked_jul_11_2011(254, VALID_INDEX(player_index, k_maximum_players));
    assert_tag_debug_untracked_jul_11_2011(255, game_results->players[player_index].exists);
    return player_data;
}

static s_game_results_player_data const * get_player_data(long player_index)
{
    return get_player_data(get_game_results(), player_index);
}

static int __cdecl medal_record_compare(void const * lhs, void const * rhs)
{
    int result = 0;
    c_pgcr_multi_medal_list_data_component::s_medal_record const * left = static_cast<c_pgcr_multi_medal_list_data_component::s_medal_record const *>(lhs);
    c_pgcr_multi_medal_list_data_component::s_medal_record const * right = static_cast<c_pgcr_multi_medal_list_data_component::s_medal_record const *>(rhs);

    if (*reinterpret_cast<t_medal_class_enum const *>(&game_medal_definition_get(left->medal_type)->medal_class) <
        *reinterpret_cast<t_medal_class_enum const *>(&game_medal_definition_get(right->medal_type)->medal_class))
    {
        result = -1;
    }
    else if (*reinterpret_cast<t_medal_class_enum const *>(&game_medal_definition_get(left->medal_type)->medal_class) >
             *reinterpret_cast<t_medal_class_enum const *>(&game_medal_definition_get(right->medal_type)->medal_class))
    {
        result = 1;
    }
    else if (game_medal_definition_get(left->medal_type)->rank > game_medal_definition_get(right->medal_type)->rank)
    {
        result = -1;
    }
    else if (game_medal_definition_get(left->medal_type)->rank < game_medal_definition_get(right->medal_type)->rank)
    {
        result = 1;
    }
    else if (left->medal_count > right->medal_count)
    {
        result = -1;
    }
    else if (left->medal_count < right->medal_count)
    {
        result = 1;
    }
    else if (left->medal_type > right->medal_type)
    {
        result = -1;
    }
    else if (left->medal_type < right->medal_type)
    {
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}
