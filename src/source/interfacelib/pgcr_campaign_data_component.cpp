/* ---------- headers */

#include "interfacelib\pgcr_campaign_data_component.h"

#include <stdlib.h>
#include <string.h>

#include "foundation\baselib\algorithms\qsort.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\campaign_metagame.h"
#include "omaha\game\campaign_metagame_definitions.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_results.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\internal\player_reward_persistence.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\game\player_rewards\player_medals.h"
#include "omaha\interface\cui\cui_color_preset.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\interface\user_interface_session.h"
#include "omaha\main\levels.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\unicode.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_pgcr_campaign_data_component_type_name = 0x001000E2,
    k_pgcr_campaign_data_component_category = 9,

    k_pgcr_page_title_enemies_killed = 132271,
    k_pgcr_page_title_killed_by = 132272,
    k_pgcr_page_title_vehicles_destroyed = 132273,
};

/* ---------- definitions */

/* ---------- prototypes */

extern long get_bungienet_user_background_bitmap_frame(c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> flags);
extern bool pgcr_multi_player_weapon_compare(long a, long b, void * context);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_pgcr_campaign_data_component>::g_instance =
{
    NULL,
    k_pgcr_campaign_data_component_type_name,
    k_pgcr_campaign_data_component_category,
    cui_component_create<c_pgcr_campaign_data_component>,
    cui_component_clone<c_pgcr_campaign_data_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_pgcr_campaign_data_component>::g_instance(NULL, 0);

/* ---------- public code */

s_pgcr_enemy_to_category_mapping const * pgcr_enemy_to_category_mapping_try_and_get(void)
{
    s_pgcr_enemy_to_category_mapping const * result = NULL;
    s_user_interface_tag_globals const * globals = user_interface_tag_globals_try_and_get();
    if (globals != NULL && globals->pgcr_enemy_to_category_mapping_tag_index != NONE)
    {
        result = static_cast<s_pgcr_enemy_to_category_mapping const *>(tag_get('pcec', globals->pgcr_enemy_to_category_mapping_tag_index));
    }
    return result;
}

int __cdecl commendation_compare(void const * a, void const * b)
{
    c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const * lhs = static_cast<c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const *>(a);
    c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const * rhs = static_cast<c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const *>(b);
    if (lhs->awarded_count > rhs->awarded_count)
    {
        return -1;
    }
    else if (lhs->awarded_count < rhs->awarded_count)
    {
        return 1;
    }
    else if (lhs->commendation_level < rhs->commendation_level)
    {
        return -1;
    }
    else if (lhs->commendation_level > rhs->commendation_level)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int __cdecl medal_compare(void const * a, void const * b)
{
    c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const * lhs = static_cast<c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const *>(a);
    c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const * rhs = static_cast<c_pgcr_campaign_data_component::s_pgcr_player_commendation_or_medal const *>(b);
    if (lhs->awarded_count > rhs->awarded_count)
    {
        return -1;
    }
    else if (lhs->awarded_count < rhs->awarded_count)
    {
        return 1;
    }
    else if (lhs->commendation_medal_sprite_index < rhs->commendation_medal_sprite_index)
    {
        return -1;
    }
    else if (lhs->commendation_medal_sprite_index > rhs->commendation_medal_sprite_index)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

c_pgcr_campaign_data_component::c_pgcr_campaign_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_pgcr_campaign_data_component>::get(),
        c_cui_class_property_table<c_pgcr_campaign_data_component>::get_instance())
{
    initialise_data(&m_pgcr_data);
}

c_pgcr_campaign_data_component::c_pgcr_campaign_data_component(c_pgcr_campaign_data_component const & other) :
    c_cui_object_component(other),
    m_team_names(other.m_team_names),
    m_pgcr_data(other.m_pgcr_data)
{
}

c_pgcr_campaign_data_component::s_pgcr_data::s_pgcr_data(void)
{
}

c_pgcr_campaign_data_component::s_pgcr_player::s_pgcr_player(void)
{
}

c_pgcr_campaign_data_component::s_pgcr_team::s_pgcr_team(void)
{
}

/* ---------- private code */

void c_pgcr_campaign_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        update_items(update_context);
    }
}

void c_pgcr_campaign_data_component::update_items(c_cui_update_context * update_context)
{
    c_game_results const * game_results = user_interface_networking_get_final_game_results();
    s_pgcr_enemy_to_category_mapping const * mapping = pgcr_enemy_to_category_mapping_try_and_get();
    if (game_results != NULL && mapping != NULL)
    {
        m_team_names.update(reinterpret_cast<c_game_variant const *>(game_results->game_variant_data));
        initialise_data(&m_pgcr_data);
        fill_data(&m_pgcr_data, mapping, game_results);
        sort_pages(&m_pgcr_data);
    }
}

void c_pgcr_campaign_data_component::fill_data(s_pgcr_data * data, s_pgcr_enemy_to_category_mapping const * mapping, c_game_results const * game_results)
{
    s_pgcr_page * desc;
    s_pgcr_game_details * group = &data->game_details;
    group->time = static_cast<long>(*reinterpret_cast<__int64 const *>(game_results->m_pad_00006 + (0x10 - 0x06)) - *reinterpret_cast<__int64 const *>(game_results->m_pad_00006 + (0x08 - 0x06)));
    group->map_id = game_results->map_id_enum;
    group->score = static_cast<long>(game_results->stat_faec);
    group->par_score = static_cast<long>(game_results->stat_faf0);
    group->difficulty = game_results->difficulty;
    group->difficulty_multiplier = campaign_metagame_scenario_difficulty_multiplier_get(group->difficulty);
    group->is_team_game = game_results->has_teams;
    group->round = game_results->stat_fafc;
    group->set = game_results->stat_faf8;
    group->wave = game_results->stat_fb00;
    group->time_multiplier = game_results->stat_fae8;

    s_level_datum inner;
    if (levels_try_and_get_campaign_map(game_results->map_id_enum, &inner)
        || levels_try_and_get_firefight_map(game_results->map_id_enum, &inner))
    {
        ustrncpy(group->map_variant_name, inner.name, 32);
    }
    else
    {
        ustrncpy(group->map_variant_name, L"", 32);
    }

    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> skulls;
    if (reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_game_engine_index() == 3)
    {
        skulls = *reinterpret_cast<c_flags<e_game_skulls, unsigned long, k_game_skulls_count> const *>(&game_results->campaign_skulls);
    }
    else if (reinterpret_cast<c_game_variant const *>(game_results->game_variant_data)->get_game_engine_index() == 4)
    {
        skulls = *reinterpret_cast<c_flags<e_game_skulls, unsigned long, k_game_skulls_count> const *>(&game_results->survival_skulls);
    }
    else
    {
        skulls.clear();
    }
    group->skull_multiplier = campaign_metagame_scenario_skull_multiplier_get(skulls);
    group->skull_count = 0;
    for (long i = 0; i < k_game_skulls_count; i++)
    {
        e_game_skulls skull = static_cast<e_game_skulls>(i);
        if (skulls.test(skull) && static_cast<unsigned long>(group->skull_count) < 8)
        {
            s_pgcr_skull * last = &group->skulls[group->skull_count];
            last->skull = skull;
            last->multiplier = campaign_metagame_scenario_skull_multiplier_get(skull);
            group->skull_count++;
        }
    }

    for (unsigned long i = 0; i < k_maximum_players; i++)
    {
        if (game_results->players[i].exists)
        {
            add_player(&m_pgcr_data, i, mapping, game_results);
        }
    }

    if (game_results->has_teams)
    {
        for (unsigned long i = 0; i < k_maximum_players; i++)
        {
            if (game_results->teams[i].exists)
            {
                add_team(&m_pgcr_data, i, game_results);
            }
        }
        if (game_results->game_mode != 3 && data->team_count <= 1)
        {
            data->team_count = 0;
            group->is_team_game = false;
        }
    }

    sort_rows(&m_pgcr_data, game_results);

    desc = &data->pages[0];
    initialise_page(desc, k_pgcr_page_title_enemies_killed);
    fill_page(desc, _pgcr_stat_type_kills, game_results, &mapping->enemy_categories);

    desc = &data->pages[1];
    initialise_page(desc, k_pgcr_page_title_killed_by);
    fill_page(desc, _pgcr_stat_type_deaths, game_results, &mapping->enemy_categories);

    desc = &data->pages[2];
    initialise_page(desc, k_pgcr_page_title_vehicles_destroyed);
    fill_page(desc, _pgcr_stat_type_kills, game_results, &mapping->vehicle_categories);
}

void c_pgcr_campaign_data_component::fill_page(s_pgcr_page * page, e_pgcr_stat_type stat_type, c_game_results const * game_results, s_tag_block const * categories)
{
    memset(page->columns, 0, sizeof(s_pgcr_column));
    for (long i = 0; i < categories->count; i++)
    {
        if (i >= 0 && static_cast<unsigned long>(i) < 128)
        {
            s_pgcr_enemy_to_category_list const * category = static_cast<s_pgcr_enemy_to_category_list const *>(tag_block_get_element_with_size(categories, i, sizeof(s_pgcr_enemy_to_category_list)));
            add_column(page, category);
            fill_column(page, i, stat_type, game_results, category);
        }
    }
    sort_columns(page);
}

void c_pgcr_campaign_data_component::fill_column(s_pgcr_page * page, long column_index, e_pgcr_stat_type stat_type, c_game_results const * game_results, s_pgcr_enemy_to_category_list const * category)
{
    long row_index = 0;
    for (unsigned long i = 0; i < k_maximum_players; i++)
    {
        if (game_results->players[i].exists && row_index >= 0 && static_cast<unsigned long>(row_index) < 16)
        {
            fill_cell(page, i, column_index, row_index, stat_type, game_results, category);
            row_index++;
        }
    }
}

void c_pgcr_campaign_data_component::fill_cell(s_pgcr_page * page, long player_index, long column_index, long row_index, e_pgcr_stat_type stat_type, c_game_results const * game_results, s_pgcr_enemy_to_category_list const * category)
{
    long prev_block;
    long * prev_work;
    long prev_label = 16;
    long prev_amount = 0;
    s_game_results_player_statistics const * prev_box = &game_results->player_statistics[player_index];
    prev_work = &page->columns[column_index].stats[row_index];
    prev_block = (stat_type == _pgcr_stat_type_deaths) ? -1 : 1;
    *prev_work = 0;

    for (long i = 0; i < category->player_types.count; i++)
    {
        c_enum_no_init<e_pgcr_player_type, char, 0, k_pgcr_player_type_count> const * entry =
            static_cast<c_enum_no_init<e_pgcr_player_type, char, 0, k_pgcr_player_type_count> const *>(tag_block_get_element_with_size(&category->player_types, i, 4));
        switch (stat_type)
        {
        case _pgcr_stat_type_kills:
            switch (*entry)
            {
            case _pgcr_player_type_spartan:
                prev_label = 17;
                break;
            case _pgcr_player_type_elite:
                prev_label = 16;
                break;
            }
            break;
        case _pgcr_stat_type_deaths:
            switch (*entry)
            {
            case _pgcr_player_type_spartan:
                prev_label = 15;
                break;
            case _pgcr_player_type_elite:
                prev_label = 18;
                break;
            }
            break;
        }
        *prev_work += prev_block * prev_box->statistics[prev_label].value;
    }

    switch (stat_type)
    {
    case _pgcr_stat_type_kills:
        prev_amount = 0;
        break;
    case _pgcr_stat_type_deaths:
        prev_amount = 1;
        break;
    }
    for (long i = 0; i < category->enemy_types.count; i++)
    {
        struct s_enemy_entry
        {
            c_enum_no_init<e_campaign_metagame_bucket_type, char, 0, k_campaign_metagame_bucket_type_count> type;
            c_enum_no_init<e_campaign_metagame_bucket_class, char, 0, k_campaign_metagame_bucket_class_count> bucket_class;
        };
        s_enemy_entry const * entry = static_cast<s_enemy_entry const *>(tag_block_get_element_with_size(&category->enemy_types, i, 4));
        long prev_mark, prev_ref;
        if (entry->type >= 0 && entry->type < k_campaign_metagame_bucket_type_count)
        {
            prev_mark = entry->type;
            prev_ref = prev_mark + 1;
        }
        else
        {
            prev_mark = 0;
            prev_ref = k_campaign_metagame_bucket_type_count;
        }

        long prev_award, prev_test;
        if (entry->bucket_class >= 0 && entry->bucket_class < k_campaign_metagame_bucket_class_count)
        {
            prev_award = entry->bucket_class;
            prev_test = prev_award + 1;
        }
        else
        {
            prev_award = 0;
            prev_test = k_campaign_metagame_bucket_class_count;
        }

        if (row_index >= 0 && static_cast<unsigned long>(row_index) < 4)
        {
            s_integer_statistic const * prev_position;
            for (long prev_member = prev_mark; prev_member < prev_ref; prev_member++)
            {
                for (long prev_cell = prev_award; prev_cell < prev_test; prev_cell++)
                {
                    prev_position = reinterpret_cast<s_game_results_enemy_statistics const *>(game_results->m_pad_17C48 + (0x18048 - 0x17C48))[row_index].buckets[prev_member][prev_cell];
                    *prev_work += prev_block * prev_position[prev_amount].value;
                }
            }
        }
    }

    if (*prev_work != 0)
    {
        page->has_stat[row_index] = true;
    }
}

void c_pgcr_campaign_data_component::initialise_data(s_pgcr_data * data)
{
    memset(data, 0, sizeof(s_pgcr_data));
    data->player_count = 0;
    data->team_count = 0;
    data->page_order_count = 0;
    s_pgcr_player * player;
    for (unsigned long i = 0; i < 16; i++)
    {
        player = &data->players[i];
        player->configuration_ptr = &player->configuration;
    }
}

void c_pgcr_campaign_data_component::initialise_page(s_pgcr_page * page, long title)
{
    page->name = title;
    page->column_count = 0;
    page->column_order_count = 0;
    memset(page->has_stat, 0, 1);
}

void c_pgcr_campaign_data_component::add_column(s_pgcr_page * page, s_pgcr_enemy_to_category_list const * category)
{
    if (page->column_count >= 0 && static_cast<unsigned long>(page->column_count) < 128)
    {
        page->columns[page->column_count].name = category->name;
        page->columns[page->column_count].sprite_index = category->sprite_index;
        page->columns[page->column_count].is_player_column = category->flags.test(_pgcr_enemy_to_category_entry_flag_0);
        memset(page->columns[page->column_count].stats, 0, sizeof(page->columns[page->column_count].stats));
        page->column_count++;
    }
}

void c_pgcr_campaign_data_component::add_team(s_pgcr_data * data, long team_index, c_game_results const * game_results)
{
    s_game_results_player_statistics const * player_stats;
    s_game_results_player_data const * player_data;
    wchar_t const * team_name = NULL;
    s_pgcr_team * team = &data->teams[data->team_count++];
    team->name.clear();
    if (m_team_names.get(static_cast<e_multiplayer_team>(team_index), &team_name))
    {
        team->name.set(team_name);
    }
    team->team_index = team_index;
    team->score = 0;
    team->kills = 0;
    team->deaths = 0;

    for (unsigned long i = 0; i < k_maximum_players; i++)
    {
        if (game_results->players[i].exists)
        {
            player_data = &game_results->players[i];
            player_stats = &game_results->player_statistics[i];
            if (reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->host.team_index == static_cast<e_multiplayer_team>(team->team_index))
            {
                team->score += player_data->score;
                team->kills += player_stats->statistics[8].value;
                team->deaths += player_stats->statistics[10].value;
            }
        }
    }
}

void c_pgcr_campaign_data_component::add_player(s_pgcr_data * data, long player_index, s_pgcr_enemy_to_category_mapping const * mapping, c_game_results const * game_results)
{
    s_pgcr_player * pgcr_player = &data->players[data->player_count];
    s_game_results_player_data const * player_data = &game_results->players[player_index];
    s_game_results_player_statistics const * player_stats = &game_results->player_statistics[player_index];
    memset(pgcr_player, 0, sizeof(s_pgcr_player));
    pgcr_player->configuration = *reinterpret_cast<s_player_configuration const *>(player_data->configuration_data);
    pgcr_player->configuration_ptr = &pgcr_player->configuration;
    pgcr_player->identifier = *reinterpret_cast<s_player_identifier const *>(player_data->identifier);
    pgcr_player->team_index = reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->host.team_index;
    pgcr_player->score = player_data->score;
    pgcr_player->kills = player_stats->statistics[8].value;
    pgcr_player->deaths = player_stats->statistics[10].value;
    pgcr_player->kill_death_spread = pgcr_player->kills - pgcr_player->deaths;
    pgcr_player->assists = player_stats->statistics[9].value;
    pgcr_player->betrayals = player_stats->statistics[11].value;
    pgcr_player->headshots = game_results_count_damage_statistic(player_index, _game_results_damage_statistic_headshots, static_cast<e_damage_reporting_breakdown_type>(1));
    pgcr_player->stat_14c = player_stats->statistics[12].value;
    pgcr_player->spree = player_stats->statistics[13].value;
    pgcr_player->stat_154 = player_stats->statistics[14].value;
    pgcr_player->ringspeak_frame = _ringspeak_bitmap_frame_none;
    pgcr_player->background_bitmap_frame = get_bungienet_user_background_bitmap_frame(
        *reinterpret_cast<c_flags<e_bungienet_user_flags, unsigned short, k_bungienet_user_flag_count> const *>(&pgcr_player->configuration.client.bungienet_user_flags));
    pgcr_player->left_game = true;

    s_user_interface_session_player_index session_player;
    if (user_interface_interactive_session_get_player_index(reinterpret_cast<s_player_identifier const *>(player_data->identifier), &session_player))
    {
        e_controller_index controller_index = user_interface_interactive_session_is_local_player(&session_player)
            ? user_interface_interactive_session_get_controller_index(&session_player)
            : k_no_controller;
        e_user_interface_voice_state voice_state = user_interface_voice_get_player_state(static_cast<e_controller_index>(255), &session_player);
        pgcr_player->left_game = false;
        pgcr_player->ringspeak_frame = user_interface_get_ringspeak_bitmap_frame(controller_index, voice_state);
    }

    cui_color_preset_get_player_text_tint(reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->client.change_color_index[0], &pgcr_player->base_text_tint_color);
    cui_color_preset_get_player_bitmap_tint(reinterpret_cast<s_player_configuration const *>(player_data->configuration_data)->client.change_color_index[0], &pgcr_player->base_bitmap_tint_color);

    {
        e_multiplayer_team display_team = static_cast<e_multiplayer_team>(pgcr_player->team_index);
        e_multiplayer_team render_team_color = _multiplayer_team_none;
        c_game_variant const * game_variant = reinterpret_cast<c_game_variant const *>(game_results->game_variant_data);
        if (display_team != _multiplayer_team_none)
        {
            cui_color_preset_get_team_text_tint(game_variant, display_team, &pgcr_player->team_text_tint_color);
            cui_color_preset_get_team_bitmap_tint(game_variant, display_team, &pgcr_player->team_bitmap_tint_color);
        }
        else
        {
            pgcr_player->team_text_tint_color = pgcr_player->base_text_tint_color;
            pgcr_player->team_bitmap_tint_color = pgcr_player->base_bitmap_tint_color;
        }

        game_results_get_visible_model_and_team(game_results, static_cast<e_multiplayer_team>(pgcr_player->configuration.host.team_index), pgcr_player->configuration.client.appearance.player_model_choice, &display_team, &pgcr_player->configuration.client.appearance.player_model_choice);
        if (game_results->game_mode == 3)
        {
            render_team_color = display_team;
        }
        game_engine_variant_get_player_and_team_colors(game_variant, pgcr_player->configuration.client.appearance.player_model_choice, render_team_color, false, pgcr_player->configuration.client.change_color_index, pgcr_player->model_tint_colors);
    }

    pgcr_player->points_gained = pgcr_player->score;
    pgcr_player->points_lost = 0;
    pgcr_player->medal_count = 0;
    add_player_commendations(pgcr_player, player_index, game_results);
    add_player_medals(pgcr_player, player_index, game_results);
    add_player_best_kill(pgcr_player, player_index, mapping, game_results);
    add_player_best_weapon(pgcr_player, player_index, game_results);
    data->player_count++;
}

void c_pgcr_campaign_data_component::add_player_commendations(s_pgcr_player * player, long player_index, c_game_results const * game_results)
{
    s_user_interface_session_player_index session_player_index;
    s_game_results_player_data const * player_data = &game_results->players[player_index];
    if (user_interface_interactive_session_get_player_index(reinterpret_cast<s_player_identifier const *>(&player_data->identifier), &session_player_index)
        && user_interface_interactive_session_is_local_player(&session_player_index))
    {
        s_game_results_player_statistics const * stat_ptr = &game_results->player_statistics[player_index];
        long delta_val;
        long saved_count = player->medal_count;
        e_controller_index ctrl_id = user_interface_interactive_session_get_controller_index(&session_player_index);
        {
            s_commendation_definition const * commendation;
            long statistic_index;
            for (statistic_index = 14; statistic_index <= 141; statistic_index++)
            {
                delta_val = (stat_ptr->statistics + 19)[statistic_index].value;
                if (delta_val > 0 && player->medal_count >= 0 && static_cast<unsigned long>(player->medal_count) < 256)
                {
                    s_commendation_globals_definition const * table_ptr = commendation_globals_try_and_get();
                    long def_idx = statistic_index - 14;
                    if (table_ptr != NULL && def_idx >= 0 && def_idx < table_ptr->commendations.count)
                    {
                        commendation = static_cast<s_commendation_definition const *>(tag_block_get_element_with_size(&table_ptr->commendations, def_idx, sizeof(s_commendation_definition)));
                        if (commendation != NULL)
                        {
                            long current_progress = reward_persistence_commendation_get_progress(ctrl_id, def_idx);
                            long previous_progress = current_progress - delta_val;
                            e_commendation_progression_level previous_level = commendation_definition_get_progress_level(commendation, current_progress);
                            e_commendation_progression_level current_level = commendation_definition_get_progress_level(commendation, previous_progress);
                            if (current_level < previous_level)
                            {
                                player->medals[player->medal_count].type = _pgcr_award_type_commendation;
                                player->medals[player->medal_count].name = commendation->name;
                                player->medals[player->medal_count].description = commendation->description_text;
                                player->medals[player->medal_count].awarded_count = current_progress;
                                player->medals[player->medal_count].commendation_level = previous_level;
                                player->medals[player->medal_count].commendation_medal_sprite_index = commendation->medal_sprite_index;
                                player->medals[player->medal_count].commendation_game_type_sprite_index = commendation->game_type_sprite_index;
                                player->medal_count++;
                            }
                        }
                    }
                }
            }
        }
        long added = player->medal_count - saved_count;
        if (added > 0)
        {
            qsort(&player->medals[saved_count], added, sizeof(s_pgcr_player_commendation_or_medal), commendation_compare);
        }
    }
}

void c_pgcr_campaign_data_component::add_player_medals(s_pgcr_player * player, long player_index, c_game_results const * game_results)
{
    s_game_results_player_statistics const * p_stats = &game_results->player_statistics[player_index];
    long base_count = player->medal_count;
    long earned;
    for (short i = 0; i < 128; i++)
    {
        earned = (p_stats->statistics + 161)[i].value;
        if (earned > 0 && player->medal_count >= 0 && static_cast<unsigned long>(player->medal_count) < 256)
        {
            s_game_medal_definition const * params = game_medal_definition_get(i);
            player->medals[player->medal_count].type = _pgcr_award_type_medal;
            player->medals[player->medal_count].name = params->name;
            player->medals[player->medal_count].description = params->description;
            player->medals[player->medal_count].awarded_count = earned;
            player->medals[player->medal_count].commendation_medal_sprite_index = static_cast<unsigned char>(params->sequence_index);
            player->medal_count++;
        }
    }
    long delta_count = player->medal_count - base_count;
    if (delta_count > 0)
    {
        qsort(&player->medals[base_count], delta_count, sizeof(s_pgcr_player_commendation_or_medal), medal_compare);
    }
}

void c_pgcr_campaign_data_component::add_player_best_kill(s_pgcr_player * player, long player_index, s_pgcr_enemy_to_category_mapping const * mapping, c_game_results const * game_results)
{
    s_game_results_player_data const * player_data = &game_results->players[player_index];
    player->best_kill_name = NONE;
    player->best_kill_sprite_index = NONE;
    player->best_kill_points = 0;
    if (player_data->best_kill_kills > 0)
    {
        player->best_kill_points = player_data->best_kill_kills;

        s_tag_block const * blocks[2];
        blocks[0] = &mapping->enemy_categories;
        blocks[1] = &mapping->vehicle_categories;

        for (unsigned long block_index = 0; block_index < 2; block_index++)
        {
            for (long i = 0; i < blocks[block_index]->count; i++)
            {
                s_pgcr_enemy_to_category_list const * category = static_cast<s_pgcr_enemy_to_category_list const *>(tag_block_get_element_with_size(blocks[block_index], i, sizeof(s_pgcr_enemy_to_category_list)));
                for (long j = 0; j < category->enemy_types.count; j++)
                {
                    struct s_enemy_entry
                    {
                        c_enum_no_init<e_campaign_metagame_bucket_type, char, 0, k_campaign_metagame_bucket_type_count> type;
                        c_enum_no_init<e_campaign_metagame_bucket_class, char, 0, k_campaign_metagame_bucket_class_count> bucket_class;
                    };
                    s_enemy_entry const * entry = static_cast<s_enemy_entry const *>(tag_block_get_element_with_size(&category->enemy_types, j, 4));
                    if (entry->type < 0 || entry->type >= k_campaign_metagame_bucket_type_count
                        || entry->type == static_cast<e_campaign_metagame_bucket_type>(player_data->best_kill_bucket_type))
                    {
                        if (entry->bucket_class < 0 || entry->bucket_class >= k_campaign_metagame_bucket_class_count
                            || entry->bucket_class == static_cast<e_campaign_metagame_bucket_class>(player_data->best_kill_bucket_class))
                        {
                            player->best_kill_name = category->name;
                            player->best_kill_sprite_index = category->sprite_index;
                            break;
                        }
                    }
                }
            }
        }
    }
}

void c_pgcr_campaign_data_component::add_player_best_weapon(s_pgcr_player * player, long player_index, c_game_results const * game_results)
{
    long prev_spare[k_damage_reporting_type_count];
    long prev_metric_val = 0;
    s_game_results_player_statistics const * next_data = &game_results->player_statistics[player_index];
    player->best_weapon_name = 1;
    player->best_weapon_sprite_index = NONE;
    player->best_weapon_kills = 0;
    short prev_other;
    short next_desc;
    s_game_results_damage_statistic const * next_stream;
    for (prev_other = 0; prev_other < k_damage_reporting_type_count; prev_other++)
    {
        prev_spare[prev_metric_val++] = prev_other;
    }
    if (prev_metric_val > 0)
    {
        qsort_4byte(prev_spare, prev_metric_val, reinterpret_cast<bool (*)(long, long, void const *)>(pgcr_multi_player_weapon_compare), const_cast<s_game_results_player_statistics *>(next_data));
        next_stream = reinterpret_cast<s_game_results_damage_statistic const *>(reinterpret_cast<unsigned char const *>(next_data) + 0x2C8 + sizeof(s_game_results_damage_statistic) * prev_spare[0]);
        next_desc = next_stream->stats[1].value;
        if (next_desc > 0)
        {
            player->best_weapon_name = g_damage_reporting_type_string_list[prev_spare[0]];
            player->best_weapon_sprite_index = static_cast<short>(prev_spare[0]);
            player->best_weapon_kills = next_desc;
        }
    }
}

void c_pgcr_campaign_data_component::sort_pages(s_pgcr_data * data)
{
    data->page_order_count = 0;
    for (long i = 0; static_cast<unsigned long>(i) < 3; i++)
    {
        if (data->pages[i].column_order_count > 0 || i == 0)
        {
            data->page_order[data->page_order_count++] = i;
        }
    }
}

void c_pgcr_campaign_data_component::sort_columns(s_pgcr_page * page)
{
    page->column_order_count = 0;
    for (long i = 0; i < page->column_count; i++)
    {
        bool has_data = false;
        for (unsigned long j = 0; j < k_maximum_players; j++)
        {
            if (page->columns[i].stats[j] != 0)
            {
                has_data = true;
                break;
            }
        }
        if (has_data)
        {
            page->column_order[page->column_order_count++] = i;
        }
    }
}

void c_pgcr_campaign_data_component::sort_rows(s_pgcr_data * data, c_game_results const * game_results)
{
    long prev_round;
    long prev_prior = 0;
    s_static_array<long, k_maximum_players> prev_bias;
    s_static_array<long, k_maximum_players> next_item;
    s_static_array<long, k_maximum_players> prev_link;
    s_static_array<long, k_maximum_players> prev_edge;

    for (long i = 0; static_cast<unsigned long>(i) < k_maximum_players; i++)
    {
        if (game_results->players[i].exists)
        {
            prev_bias[i] = prev_prior;
            next_item[prev_prior] = i;
            prev_prior++;
        }
    }
    if (prev_prior > 0)
    {
        game_results_post_game_sort_player_indices_for_game_results(&next_item[0], prev_prior, game_results);
    }

    prev_round = 0;
    if (data->game_details.is_team_game)
    {
        for (long i = 0; static_cast<unsigned long>(i) < k_maximum_players; i++)
        {
            if (game_results->teams[i].exists)
            {
                prev_link[i] = prev_round;
                prev_edge[prev_round] = i;
                prev_round++;
            }
        }
        if (prev_round > 0)
        {
            game_results_post_game_sort_team_indices_for_game_results(&prev_edge[0], prev_round, game_results);
        }
    }

    data->row_count = 0;
    for (long t = 0; t < prev_round || (!data->game_details.is_team_game && t == 0); t++)
    {
        long volume = 0;
        long item = 0;
        if (data->row_count >= 0 && static_cast<unsigned long>(data->row_count) < 32 && data->game_details.is_team_game)
        {
            volume = prev_edge[t];
            item = prev_link[volume];
            data->rows[data->row_count].team_index = static_cast<short>(item);
            data->rows[data->row_count].player_index = NONE;
            data->row_count++;
        }
        for (long p = 0; p < prev_prior; p++)
        {
            long player_idx = next_item[p];
            long player_row = prev_bias[player_idx];
            if (data->row_count >= 0 && static_cast<unsigned long>(data->row_count) < 32
                && (!data->game_details.is_team_game || data->players[player_row].team_index == data->teams[item].team_index))
            {
                data->rows[data->row_count].player_index = static_cast<short>(player_row);
                data->rows[data->row_count].team_index = NONE;
                data->row_count++;
            }
        }
    }
}
