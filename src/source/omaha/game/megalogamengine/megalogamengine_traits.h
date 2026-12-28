#ifndef __MEGALOGAMENGINE_TRAITS_H__
#define __MEGALOGAMENGINE_TRAITS_H__
#pragma once

/* ---------- headers */

#include "blamlib\game_variant_macro_hell.h"
#include "blamlib\megalogamengine.h"
#include "blamlib\megalogamengine_map_permissions.h"
#include "blamlib\megalogamengine_user_defined_options.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\game_engine_player_rating_parameters.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\megalogamengine\string_table.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game/megalogamengine/megalogamengine_traits.h"

/* ---------- constants */

enum
{
    k_megalo_encoding_version = 106,
    k_maximum_megalo_strings = 112,
    k_maximum_player_trait_options = 16,
    k_maximum_megalo_engine_icons = 31,
    k_maximum_megalo_engine_categories = 31,
    k_user_defined_option_value_bits = 10,
    k_megalo_string_table_buffer_size = 19456,
    k_megalo_name_buffer_size = 384,
    k_megalo_description_buffer_size = 3072
};

/* ---------- definitions */

enum e_game_engine_category;

class c_game_engine_custom_variant :
    public c_game_engine_base_variant
{
protected:
    friend class c_object_filter;

    virtual long get_game_engine_name_string_id(void) const;
    virtual long get_game_engine_default_description_string_id(void) const;

public:
    c_game_engine_custom_variant(void)
    {
    }

    virtual void initialize(void);
    virtual void validate(void);
    virtual void encode(c_bitstream * packet) const;
    virtual void decode(c_bitstream * packet);

    virtual bool fire_teams_enabled(void) const
    {
        return m_fire_teams_enabled;
    }

    virtual long get_score_to_win_round(void) const
    {
        return m_score_to_win_round;
    }

    virtual void set_score_to_win_round(long score_to_win_round)
    {
        m_score_to_win_round = static_cast<unsigned short>(score_to_win_round);
    }

    virtual bool get_rules_are_symmetric(void) const;

    virtual bool can_be_cast_to(e_game_engine_type game_engine_type, void const ** out_variant) const
    {
        *out_variant = game_engine_type == _game_engine_type_megalogamengine ? this : NULL;
        return *out_variant != NULL;
    }

    virtual long game_statistics_count(void) const
    {
        return m_game_engine.m_statistics.count();
    }

    virtual long get_game_statistic_name_string_offset(e_language language, long statistic_index) const
    {
        return get_string_offset(m_game_engine.m_statistics[statistic_index].get_name_string_index());
    }

    virtual utf8 const * get_game_statistic_name_string(e_language language, long statistic_index) const
    {
        return get_string(m_game_engine.m_statistics[statistic_index].get_name_string_index());
    }

    virtual void format_game_statistic_value_for_display(long statistic_index, long value, c_static_wchar_string<1024> * buffer) const
    {
        m_game_engine.m_statistics[statistic_index].format_value_for_display(value, buffer);
    }

    virtual long compare_players_by_statistic(long statistic_index, long value_a, long value_b) const
    {
        return m_game_engine.m_statistics[statistic_index].sorts_players() ?
            m_game_engine.m_statistics[statistic_index].compare(value_a, value_b) : 0;
    }

    virtual long compare_teams_by_statistic(long statistic_index, long value_a, long value_b) const
    {
        return m_game_engine.m_statistics[statistic_index].sorts_teams() ?
            m_game_engine.m_statistics[statistic_index].compare(value_a, value_b) : 0;
    }

    virtual bool scoreboard_should_show_player_rating(void) const
    {
        return m_player_rating_parameters.flags.test(_game_engine_player_rating_show_in_scoreboard_bit);
    }

    bool is_valid(void) const;
    void copy_label_strings_from(c_game_engine_custom_variant const * other);
    bool allowed_on_default_map(e_map_id map_id) const;

    s_user_defined_option const * get_user_defined_option(long user_defined_option_index) const;
    s_user_defined_option * get_user_defined_option(long user_defined_option_index);
    long get_user_defined_option_value(long user_defined_option_index) const;
    void set_user_defined_option_value(long user_defined_option_index, long value);
    long get_user_defined_option_value_index(long user_defined_option_index) const;
    void set_user_defined_option_value_index(long user_defined_option_index, long user_defined_option_value_index);

    bool is_user_defined_option_locked(long user_defined_option_index) const
    {
        return m_user_defined_options_locked.test(user_defined_option_index);
    }

    bool is_user_defined_option_hidden(long user_defined_option_index) const
    {
        return m_user_defined_options_hidden.test(user_defined_option_index);
    }

    bool is_base_variant_parameter_locked(e_game_variant_parameter parameter) const
    {
        return m_base_variant_parameters_locked.test(parameter);
    }

    bool is_base_variant_parameter_hidden(e_game_variant_parameter parameter) const
    {
        return m_base_variant_parameters_hidden.test(parameter);
    }

    bool is_base_variant_options_menu_hidden(e_game_engine_category parent_category, e_game_engine_category category) const;

    s_player_trait_option const * get_player_trait_option(long player_trait_index) const
    {
        return player_trait_options.get(player_trait_index);
    }

    c_player_traits const * get_player_traits(long player_trait_index) const
    {
        return &player_trait_options.get(player_trait_index)->player_traits;
    }

    c_player_traits * get_player_traits(long player_trait_index)
    {
        return &player_trait_options.get(player_trait_index)->player_traits;
    }

    long get_string_offset(long string_index) const;
    utf8 const * get_string(long string_index) const;
    utf8 const * get_engine_base_name(void) const;
    utf8 const * get_engine_name(void) const;
    utf8 const * get_engine_description(void) const;
    utf8 const * get_category_name(void) const;

    s_custom_game_engine_definition const * get_game_engine(void) const
    {
        return &m_game_engine;
    }

    s_game_engine_player_rating_parameters const * get_player_rating_parameters(void) const
    {
        return &m_player_rating_parameters;
    }

    long get_engine_icon_index(void) const
    {
        return m_engine_icon_index;
    }

    void set_fire_teams_enabled(bool fire_teams_enabled)
    {
        m_fire_teams_enabled = fire_teams_enabled;
    }

    long get_category_index(void) const
    {
        return m_category_index;
    }

    long user_defined_option_count(void) const
    {
        return user_defined_options.count();
    }

    long player_trait_count(void) const
    {
        return player_trait_options.count();
    }

protected:
    c_string_table<k_maximum_megalo_strings, k_megalo_string_table_buffer_size> m_string_table; // 0x734
    unsigned long m_encoding_version; // 0x5DBC
    c_static_stack<s_player_trait_option, k_maximum_player_trait_options> player_trait_options; // 0x5DC0
    c_static_stack<s_user_defined_option, k_maximum_user_defined_options> user_defined_options; // 0x60C4
    s_static_array<short, k_maximum_user_defined_options> user_defined_option_values; // 0x6388
    s_custom_game_engine_definition m_game_engine; // 0x63A8
    long m_base_name_string_index; // 0xE668
    c_big_flags_typed<e_game_variant_parameter, k_number_of_game_variant_parameters> m_base_variant_parameters_locked; // 0xE66C
    c_big_flags_typed<e_game_variant_parameter, k_number_of_game_variant_parameters> m_base_variant_parameters_hidden; // 0xE70C
    c_big_flags<k_maximum_user_defined_options> m_user_defined_options_locked; // 0xE7AC
    c_big_flags<k_maximum_user_defined_options> m_user_defined_options_hidden; // 0xE7B0
    c_string_table<1, k_megalo_name_buffer_size> m_engine_name; // 0xE7B4
    c_string_table<1, k_megalo_description_buffer_size> m_engine_description; // 0xE954
    c_string_table<1, k_megalo_name_buffer_size> m_category_name; // 0xF574
    long m_category_index; // 0xF714
    long m_engine_icon_index; // 0xF718
    c_megalogamengine_map_permissions m_map_permissions; // 0xF71C
    s_game_engine_player_rating_parameters m_player_rating_parameters; // 0xF764
    unsigned short m_score_to_win_round; // 0xF7A4
    bool m_fire_teams_enabled; // 0xF7A6
    bool m_symmetric_gametype; // 0xF7A7
};

/* ---------- prototypes */

extern unsigned long megalo_get_current_encoding_version(void);

/* ---------- globals */

/* ---------- public code */

inline long c_game_engine_custom_variant::get_user_defined_option_value_index(long user_defined_option_index) const
{
    assert_tag_debug_untracked_jul_11_2011(67, !user_defined_options[user_defined_option_index].is_ranged_option);
    return user_defined_option_values[user_defined_option_index];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MEGALOGAMENGINE_TRAITS_H__
