#ifndef __NETWORK_STORAGE_MATCHMAKING_FILE_DEFINITIONS_H__
#define __NETWORK_STORAGE_MATCHMAKING_FILE_DEFINITIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "omaha\game\megalogamengine\string_table.h"
#include "omaha\game\player_configuration.h"
#include "omaha\memory\static_arrays.h"

#include <string.h>
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\game\\network_storage_matchmaking_file_definitions.h"

/* ---------- constants */

enum
{
    k_post_match_max_countdown_timer_seconds = 127,
    k_hopper_voice_configuration_count = 4,
    k_live_account_access_count = 3,
    k_hopper_query_configuration_count = 4,
    k_hopper_query_latency_desirability_count = 2,
    k_hopper_jackpot_configuration_count = 3,
    k_hopper_configuration_count = 32,
    k_hopper_category_count = 16,
    k_hopper_description_count = 64,
    k_game_set_entry_count = 256,
};

enum e_hopper_voice_configuration
{
    _hopper_voice_configuration_0 = 0,
    _hopper_voice_configuration_1 = 1,
    _hopper_voice_configuration_2 = 2,
    _hopper_voice_configuration_3 = 3,
};

enum e_hopper_game_type
{
    _hopper_game_type_none = 0,
    _hopper_game_type_1 = 1,
    _hopper_game_type_2 = 2,
    k_hopper_game_type_count = 3,
};

enum e_hopper_query_type
{
    _hopper_query_type_team_best = 0,
    _hopper_query_type_team_acceptible = 1,
    _hopper_query_type_individual_best = 2,
    _hopper_query_type_individual_acceptible = 3,
    k_hopper_query_type_count = 4,
};

enum e_hopper_query_weight
{
    _hopper_query_weight_average_party_mu = 0,
    _hopper_query_weight_min_party_skill = 1,
    _hopper_query_weight_max_party_skill = 2,
    _hopper_query_weight_average_party_skill = 3,
    _hopper_query_weight_social_motivation = 4,
    _hopper_query_weight_social_tone = 5,
    _hopper_query_weight_social_chattiness = 6,
    _hopper_query_weight_social_teamwork = 7,
    _hopper_query_weight_locality_x = 8,
    _hopper_query_weight_locality_y = 9,
    _hopper_query_weight_locality_z = 10,
    _hopper_query_weight_language = 11,
    _hopper_query_weight_average_grade = 12,
    _hopper_query_weight_dlc_1 = 13,
    _hopper_query_weight_dlc_2 = 14,
    _hopper_query_weight_dlc_3 = 15,
    _hopper_query_weight_has_guests = 16,
    k_hopper_query_weight_count = 17,
};

enum e_hopper_voting_configuration_flags
{
    _hopper_voting_configuration_vote_counts_visible_bit = 1,
    _hopper_voting_configuration_votes_required_bit = 2,
    k_hopper_voting_configuration_flags_count = 3,
};

enum e_campaign_difficulty_level;
enum e_game_skulls;
enum e_map_id;

enum e_hopper_player_investment_category
{
    k_hopper_player_investment_category_count = 3
};

enum e_hopper_team_allegiance
{
    k_hopper_team_allegiance_count = 8
};

enum e_posse_formation
{
    _posse_formation_disabled = 0,
    _posse_formation_team = 1,
    _posse_formation_allied_team = 2,
    _posse_formation_group = 3,
    k_posse_formation_count = 4
};

enum e_hopper_voice_configuration;
enum e_game_engine_team_options_model_override_type;

enum e_game_set_replicated_data_flags
{
    k_game_set_replicated_data_flags_count = 1,
};

/* ---------- definitions */

struct s_hopper_query_latency_desirability_configuration
{
    unsigned long unknown0;
    unsigned long unknown4;
    unsigned long unknown8;
};

struct s_hopper_query_configuration
{
    s_hopper_query_configuration(void)
    {
        memset(this, 0, sizeof(*this));
    }

    union
    {
        unsigned long unknown0;
        long desired_skill_range; // 0x00
    };
    bool average_skill_restricted; // 0x04
    unsigned char unknown5[3];
    union
    {
        unsigned long unknown8;
        long average_skill_range; // 0x08
    };
    bool average_mu_restricted; // 0x0C
    unsigned char unknownD[3];
    union
    {
        unsigned long unknown10;
        float average_mu_range; // 0x10
    };
    bool locality_restricted; // 0x14
    unsigned char unknown15[3];
    union
    {
        unsigned long unknown18;
        float locality_range_x; // 0x18
    };
    union
    {
        unsigned long unknown1C;
        float locality_range_y; // 0x1C
    };
    union
    {
        unsigned long unknown20;
        float locality_range_z; // 0x20
    };
    bool language_restricted; // 0x24
    bool language_preference_allowed; // 0x25
    unsigned char unknown26[2];
    union
    {
        unsigned long unknown28;
        long initial_latency_threshold_ms; // 0x28
    };
    union
    {
        unsigned long unknown2C;
        long latency_threshold_increment_ms; // 0x2C
    };
    union
    {
        unsigned long unknown30;
        long latency_threshold_increment_queries; // 0x30
    };
    bool final_query_ignores_latency; // 0x34
    unsigned char unknown35[3];
    s_static_array<s_hopper_query_latency_desirability_configuration, 2> latency_desirability; // 0x38
    s_static_array<float, 17> weights; // 0x50 (148B total)
};

struct s_hopper_jackpot_configuration
{
    long weight; // 0x0
    long minimum; // 0x4
    long maximum; // 0x8
};

struct s_hopper_voting_configuration
{
    s_hopper_voting_configuration(void)
    {
        memset(this, 0, sizeof(*this));
    }

    long number_of_displayed_voting_categories; // 0x0
    long number_of_votes_per_peer; // 0x4
    long number_of_allowed_voting_rounds; // 0x8
    long number_of_allowed_veto_rounds; // 0xC
    long number_of_allowed_load_failures; // 0x10
    long voting_time_seconds; // 0x14
    c_flags<e_hopper_voting_configuration_flags, unsigned char, 3> flags; // 0x18
};
extern e_multiplayer_team operator++(e_multiplayer_team & value, int);

struct s_hopper_universal_configuration
{
    struct s_per_team_data
    {
        union
        {
            unsigned long unknown0;
            long minimum_team_size; // 0x0
        };
        unsigned long unknown4;
        unsigned long unknown8;
        unsigned long unknownC;
    };

    unsigned char padding0[0x34];
    unsigned short unknown34;
    unsigned short unknown36;
    unsigned char padding38[1];
    c_enum<e_hopper_player_investment_category, unsigned char, 0, k_hopper_player_investment_category_count> player_investment_category; // 0x39
    unsigned char padding3A[2];
    unsigned long unknown3C;
    unsigned long unknown40;
    unsigned char padding44[4];
    unsigned __int64 unknown48;
    unsigned __int64 unknown50;
    unsigned long unknown58;
    unsigned long unknown5C;
    unsigned long unknown60;
    unsigned long unknown64;
    unsigned long unknown68;
    unsigned long unknown6C;
    unsigned long unknown70;
    unsigned long unknown74;
    unsigned long unknown78;
    unsigned long unknown7C;
    long hopper_access_bit; // 0x80
    long account_type_access; // 0x84
    unsigned char padding88[0x10];
    s_hopper_voting_configuration voting_configuration; // 0x98
    bool is_hopper_ranked; // 0xB4
    bool arbitrated; // 0xB5
    unsigned char paddingB6[1];
    bool opponents_visible; // 0xB7
    unsigned char paddingB8[1];
    bool even_season_parity; // 0xB9?
    unsigned char paddingBA[2];
    long arena_season_start; // 0xBC
    long arena_season_end; // 0xC0
    bool arena_season_override; // 0xC4?
    bool high_score_leaderboard; // 0xC5
    unsigned char paddingC6[2];
    union
    {
        unsigned long unknownC8;
        c_enum_no_init<e_posse_formation, e_posse_formation, _posse_formation_disabled, k_posse_formation_count> posse_formation; // 0xC8
    };
    long post_match_countdown_time_seconds; // 0xCC
    bool hosts_required_on_multiple_teams; // 0xD0
    unsigned char paddingD1[3];
    unsigned long unknownD4;
    unsigned long unknownD8;
    unsigned long unknownDC;
    bool team_matching_enabled; // 0xE0
    unsigned char paddingE1[3];
    unsigned long unknownE4;
    union
    {
        unsigned long unknownE8;
        long gather_start_game_early_seconds; // 0xE8
    };
    union
    {
        unsigned long unknownEC;
        long gather_give_up_seconds; // 0xEC
    };
    unsigned char paddingF0[0x14];
    unsigned long unknown104;
    unsigned long unknown108;
    bool ffa_scoring_for_leaderboard_writes; // 0x10C
    bool modify_skill_update_weight_with_game_quality; // 0x10D
    unsigned char padding10E[2];
    unsigned long unknown110;
    unsigned long unknown114;
    union
    {
        unsigned long unknown118;
        float trueskill_tau_dynamics_factor; // 0x118
    };
    unsigned long unknown11C;
    long pre_match_voice_configuration; // 0x120
    long in_match_voice_configuration; // 0x124
    long post_match_voice_configuration; // 0x128
    bool restrict_open_channel; // 0x12C
    unsigned char padding12D[3];
    long unknown130;
    s_static_array<s_hopper_query_configuration, 4> queries; // 0x134 (592B -> 0x384)
    c_enum<e_hopper_game_type, unsigned char, _hopper_game_type_none, k_hopper_game_type_count> games_game_type; // 0x384
    unsigned char padding385[3];
    union
    {
        unsigned long unknown388;
        long minimum_player_count; // 0x388
    };
    unsigned long unknown38C;
    unsigned long unknown390;
    union
    {
        unsigned long unknown394;
        long minimum_team_count; // 0x394
    };
    unsigned long unknown398;
    s_static_array<s_per_team_data, 8> per_team_data; // 0x39C (128B -> 0x41C)
    unsigned long unknown41C;
    unsigned long unknown420;
    unsigned long unknown424;
    unsigned char padding428[4];
    unsigned long unknown42C;
    unsigned long unknown430;
    s_static_array<s_hopper_jackpot_configuration, 3> jackpots; // 0x434 (36B -> 0x458)
};

class c_hopper_configuration : public s_hopper_universal_configuration
{
public:
    bool uses_arena_lsp_stats(void) const;
    bool is_active_for_current_arena_season(void) const;
    unsigned short get_hopper_identifier(void) const;
    long get_xlast_index(void) const;
    bool is_ranked(void) const
    {
        return is_hopper_ranked;
    }
    bool require_hosts_on_multiple_teams(void) const;
    bool get_games_use_syncronous_networking(void) const;
    bool get_games_are_campaign(void) const;
    bool get_games_are_firefight(void) const;
    bool should_modify_skill_update_weight_with_game_quality(void) const;
    long roll_jackpot(void) const;
    bool is_team_matching_enabled(void) const;
    long get_maximum_player_count(void) const;
    long get_maximum_team_size(e_multiplayer_team team) const;
    long get_team_matchmaking_team_size(void) const
    {
        long team_size = 0;
        if (is_team_matching_enabled())
        {
            team_size = get_maximum_team_size(get_first_valid_team());
        }
        return team_size;
    }
    e_multiplayer_team get_first_valid_team(void) const
    {
        e_multiplayer_team first_valid_team = _multiplayer_team_none;
        c_flags<e_multiplayer_team, unsigned long, 16> valid_team_mask = get_valid_team_mask();
        if (is_team_based())
        {
            for (e_multiplayer_team team_index = _multiplayer_team_first; team_index <= _multiplayer_team_last; team_index++)
            {
                if (valid_team_mask.test(team_index))
                {
                    first_valid_team = team_index;
                    break;
                }
            }
        }
        else
        {
            for (e_multiplayer_team team_index = _multiplayer_team_first; team_index <= k_network_multiplayer_team_maximum - 1; team_index++)
            {
                if (valid_team_mask.test(team_index))
                {
                    first_valid_team = team_index;
                    break;
                }
            }
        }
        return first_valid_team;
    }
    long get_gather_give_up_seconds(void) const
    {
        return gather_give_up_seconds;
    }
    long get_gather_start_game_early_seconds(void) const
    {
        return gather_start_game_early_seconds;
    }
    long get_minimum_player_count(void) const
    {
        long player_count = 0;
        if (is_team_based())
        {
            c_flags<e_multiplayer_team, unsigned long, 16> valid_team_mask = get_valid_team_mask();
            c_flags<e_multiplayer_team, unsigned long, 16> used_team_mask;
            long counted_team_count = 0;
            long hopper_team_count = get_minimum_team_count();
            while (counted_team_count < hopper_team_count)
            {
                long smallest_team_index = NONE;
                long smallest_team_size = 0;
                for (e_multiplayer_team team_index = _multiplayer_team_first; team_index <= _multiplayer_team_last; team_index++)
                {
                    if (valid_team_mask.test(team_index) && !used_team_mask.test(team_index))
                    {
                        long team_size = get_minimum_team_size(team_index);
                        if (smallest_team_index == NONE || team_size < smallest_team_size)
                        {
                            smallest_team_index = team_index;
                            smallest_team_size = team_size;
                        }
                    }
                }
                assert_tag_debug_untracked_jul_11_2011(983, smallest_team_index != NONE);
                player_count += smallest_team_size;
                used_team_mask.set(static_cast<e_multiplayer_team>(smallest_team_index), true);
                counted_team_count++;
            }
        }
        else
        {
            player_count = minimum_player_count;
        }
        return player_count;
    }
    long get_minimum_team_count(void) const
    {
        long team_count = 0;
        if (is_team_based())
        {
            team_count = minimum_team_count;
        }
        else
        {
            team_count = get_minimum_player_count();
        }
        return team_count;
    }
    long get_minimum_team_size(e_multiplayer_team hopper_team_index) const
    {
        long team_size = 0;
        if (is_team_based())
        {
            assert_tag_debug_untracked_jul_11_2011(1156, get_team_valid(hopper_team_index));
            team_size = per_team_data[hopper_team_index].minimum_team_size;
        }
        else
        {
            team_size = 1;
        }
        return team_size;
    }
    long get_jackpot_minimum_time_seconds(void) const
    {
        return unknown430;
    }
    bool uses_ffa_scoring_for_leaderboard_writes(void) const
    {
        return ffa_scoring_for_leaderboard_writes;
    }
    e_game_engine_team_options_model_override_type get_ffa_model_override(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(1208, !is_team_based());
        return static_cast<e_game_engine_team_options_model_override_type>(unknown390);
    }
    e_hopper_team_allegiance get_team_allegiance(e_multiplayer_team team) const
    {
        assert_tag_debug_untracked_jul_11_2011(1199, is_team_based());
        assert_tag_debug_untracked_jul_11_2011(1200, get_team_valid(team));
        return static_cast<e_hopper_team_allegiance>(per_team_data[team].unknownC);
    }
    e_game_engine_team_options_model_override_type get_team_model_override(e_multiplayer_team team) const
    {
        assert_tag_debug_untracked_jul_11_2011(1190, is_team_based());
        assert_tag_debug_untracked_jul_11_2011(1191, get_team_valid(team));
        return static_cast<e_game_engine_team_options_model_override_type>(per_team_data[team].unknown8);
    }
    bool uses_high_score_leaderboard(void) const
    {
        return high_score_leaderboard;
    }
    bool are_opponents_visible(void) const
    {
        return opponents_visible;
    }
    c_enum<e_hopper_player_investment_category, unsigned char, 0, k_hopper_player_investment_category_count> get_player_investment_category(void) const
    {
        return player_investment_category;
    }
    bool get_restrict_open_channel(void) const
    {
        return restrict_open_channel;
    }
    e_hopper_voice_configuration get_post_match_voice_configuration(void) const
    {
        return static_cast<e_hopper_voice_configuration>(post_match_voice_configuration);
    }
    e_hopper_voice_configuration get_in_match_voice_configuration(void) const
    {
        return static_cast<e_hopper_voice_configuration>(in_match_voice_configuration);
    }
    e_hopper_voice_configuration get_pre_match_voice_configuration(void) const
    {
        return static_cast<e_hopper_voice_configuration>(pre_match_voice_configuration);
    }
    long get_trueskill_draw_probability(void) const
    {
        return unknown11C;
    }
    float get_trueskill_tau_dynamics_factor(void) const
    {
        return trueskill_tau_dynamics_factor;
    }
    long get_repeated_opponents_skill_throttle_stop(void) const
    {
        return unknownDC;
    }
    long get_repeated_opponents_skill_throttle_start(void) const
    {
        return unknownD8;
    }
    long get_repeated_opponents_to_consider_for_penalty(void) const
    {
        return unknownD4;
    }
    e_posse_formation get_posse_formation(void) const
    {
        return posse_formation;
    }
    long get_post_match_countdown_time_seconds(void) const
    {
        return post_match_countdown_time_seconds;
    }
    long get_image_index(void) const
    {
        return unknown3C;
    }
    short get_hopper_category_identifier(void) const
    {
        return unknown36;
    }
    bool get_team_valid(e_multiplayer_team team) const;
    bool are_guests_allowed(void) const;
    bool is_arbitrated(void) const;
    bool is_team_based(void) const;
    utf8 const * get_name(void) const;
    unsigned char get_hopper_equivalency_id(void) const;
    unsigned char get_hopper_category_index(void) const;
    c_flags<e_multiplayer_team, unsigned long, 16> get_valid_team_mask(void) const;
    c_enum<e_hopper_game_type, unsigned char, 0, k_hopper_game_type_count> get_games_game_type(void) const;
    float get_trueskill_beta_performance_variation(void) const;
    s_hopper_voting_configuration const * get_voting_configuration(void) const;
    long get_minimum_local_player_count(void) const;
    long get_maximum_local_player_count(void) const;
    long get_minimum_party_size(void) const;
    long get_maximum_party_size(void) const;
    long get_maximum_team_count(void) const;
    long get_maximum_team_imbalance(void) const;
    enum e_undersized_party_split_permissions get_undersized_party_split_permissions(void) const;
    bool is_big_squad_restriction_enabled(void) const;
    long get_big_squad_size_threshold(void) const;
};

inline bool c_hopper_configuration::is_team_matching_enabled(void) const
{
    return team_matching_enabled;
}

inline bool c_hopper_configuration::require_hosts_on_multiple_teams(void) const
{
    return hosts_required_on_multiple_teams;
}

inline bool c_hopper_configuration::get_games_use_syncronous_networking(void) const
{
    return get_games_are_campaign() || get_games_are_firefight();
}

inline bool c_hopper_configuration::get_games_are_campaign(void) const
{
    return games_game_type == _hopper_game_type_2;
}

inline bool c_hopper_configuration::get_games_are_firefight(void) const
{
    return games_game_type == _hopper_game_type_1;
}

inline bool c_hopper_configuration::should_modify_skill_update_weight_with_game_quality(void) const
{
    return modify_skill_update_weight_with_game_quality;
}

inline bool c_hopper_configuration::is_arbitrated(void) const
{
    return arbitrated;
}

struct s_hopper_category
{
    unsigned short unknown0;
    unsigned char padding2[0x20];
    unsigned short unknown22;
    unsigned char padding24[0x20];
}; // 68B

struct s_hopper_configuration_table
{
    enum
    {
        k_chunk_type = 'mhcf',
        k_chunk_major_version = 27,
    };

    s_hopper_configuration_table(void);

    unsigned long unknown0;
    unsigned long unknown4;
    s_hopper_category categories[k_hopper_category_count]; // 0x008 (1088B -> 0x448)
    c_hopper_configuration configurations[k_hopper_configuration_count]; // 0x448 (35584B -> 0x8F48)
};

struct s_game_hopper_description
{
    unsigned short identifier; // 0x0
    unsigned char padding2[2];
    long description_type; // 0x4
    utf8 description[256]; // 0x8
}; // 264B

struct s_game_hopper_description_table
{
    enum
    {
        k_chunk_type = 'mhdf',
        k_chunk_major_version = 3,
    };

    long hopper_description_count; // 0x0
    s_game_hopper_description hopper_descriptions[k_hopper_description_count]; // 0x4
}; // 16900B

struct s_game_set_replicated_data
{
    c_flags<e_game_set_replicated_data_flags, unsigned char, 1> flags; // 0x0
    short game_set_entry_index; // 0x2
    long leaderboard_column_index; // 0x4
    float cookie_earn_scaling_factor; // 0x8
    float cookie_winner_bonus_scaling_factor; // 0xC
    float cookie_performance_scaling_factor; // 0x10
}; // 20B

struct s_game_set_entry_campaign_and_survival_data
{
    bool campaign_options_valid; // 0x0
    unsigned char m_pad_01[3];
    e_campaign_difficulty_level difficulty; // 0x4
    unsigned char m_pad_08[4];
    c_flags<e_game_skulls, unsigned long, 17> initial_skulls; // 0xC
}; // 16B

struct s_game_set_file
{
    bool valid; // 0x0
    unsigned char m_pad_01[0x10];
    char name[32]; // 0x11
    unsigned char hash[20]; // 0x31
}; // 0x45

struct s_game_set_entry
{
    unsigned long unknown0;
    unsigned long unknown4;
    unsigned long unknown8;
    unsigned long unknownC;
    unsigned long unknown10;
    unsigned long unknown14;
    unsigned long unknown18;
    bool campaign_options_valid; // 0x1C
    unsigned char padding1D[3];
    unsigned long unknown20;
    unsigned char padding24[4];
    unsigned long unknown28;
    unsigned short padding2C;
    unsigned short unknown2E;
    unsigned long unknown30;
    unsigned long unknown34;
    unsigned long unknown38;
    unsigned long unknown3C;
    unsigned char padding40[4];
    unsigned long unknown44;
    s_game_set_file game_variant_file; // 0x48
    s_game_set_file map_variant_file; // 0x8D
    unsigned char paddingD2[2];
}; // 212B

struct s_game_set
{
    s_game_set(void);

    long game_entry_count; // 0x0
    s_game_set_entry entries[k_game_set_entry_count]; // 0x4 (54272B -> 0xD404)
};

class c_bitstream;
class c_game_variant;

/* ---------- prototypes */

extern long multiplayer_game_hopper_pack_hopper_file(void * buffer, long buffer_size, s_hopper_configuration_table const * configuration_table);
extern bool multiplayer_game_hopper_unpack_hopper_file(void const * buffer, long bytes_read, s_hopper_configuration_table * configuration_table);
extern long multiplayer_game_hopper_pack_hopper_description(void * buffer, long buffer_size, s_game_hopper_description_table const * description_table);
extern bool multiplayer_game_hopper_unpack_hopper_description(void const * buffer, long bytes_read, s_game_hopper_description_table * description_table);
extern long multiplayer_game_hopper_pack_game_set(void * buffer, long buffer_size, s_game_set const * game_set);
extern bool multiplayer_game_hopper_unpack_game_set(void const * buffer, long bytes_read, s_game_set * game_set);
extern long multiplayer_game_hopper_pack_game_variant(void * buffer, long buffer_size, c_game_variant const * game_variant);
extern bool multiplayer_game_hopper_unpack_game_variant(void const * buffer, long bytes_read, c_game_variant * game_variant);
extern void multiplayer_game_hopper_encode(c_bitstream * packet, s_hopper_configuration_table const * configuration_table);
extern void multiplayer_game_hopper_byte_swap_BE(s_hopper_configuration_table * configuration_table, bool encode);
extern bool multiplayer_game_hopper_decode(c_bitstream * packet, s_hopper_configuration_table * configuration_table);
extern void multiplayer_game_hopper_description_encode(c_bitstream * packet, s_game_hopper_description_table const * description_table);
extern bool multiplayer_game_hopper_description_decode(c_bitstream * packet, s_game_hopper_description_table * description_table);
extern void multiplayer_game_set_replicated_data_encode(c_bitstream * packet, s_game_set_replicated_data const * replicated_data);
extern void multiplayer_game_set_encode(c_bitstream * packet, s_game_set const * game_set);
extern void multiplayer_game_set_byte_swap_BE(s_game_set * game_set);
extern bool multiplayer_game_set_replicated_data_decode(c_bitstream * packet, s_game_set_replicated_data * replicated_data);
extern bool multiplayer_game_set_decode(c_bitstream * packet, s_game_set * game_set);
extern void network_verify_packed_game_variant_file(char const * filename);
extern void network_packed_game_variant_file_juju(char const * filename, bool load);
extern void network_load_and_use_packed_game_variant_file(char const * filename);
extern void network_verify_packed_map_variant_file(char const * filename);
extern void network_packed_map_variant_file_juju(char const * filename, bool load);
extern void network_load_and_use_packed_map_variant_file(char const * filename);
extern void multiplayer_game_hopper_voting_configuration_encode(c_bitstream * packet, s_hopper_voting_configuration const * configuration);
extern bool multiplayer_game_hopper_voting_configuration_decode(c_bitstream * packet, s_hopper_voting_configuration * configuration);
extern bool multiplayer_game_hopper_game_type_uses_game_variants(c_enum<e_hopper_game_type, unsigned char, 0, 3> game_type);
extern bool multiplayer_game_hopper_game_type_uses_map_variants(c_enum<e_hopper_game_type, unsigned char, 0, 3> game_type);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __NETWORK_STORAGE_MATCHMAKING_FILE_DEFINITIONS_H__
