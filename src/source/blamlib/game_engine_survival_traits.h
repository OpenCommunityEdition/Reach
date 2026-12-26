#pragma once
#ifndef __GAME_ENGINE_SURVIVAL_TRAITS_H__
#define __GAME_ENGINE_SURVIVAL_TRAITS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\ai\ai_traits.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_option.h"
#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_maximum_survival_possible_wave_squads = 12,
    k_survival_rounds_per_set = 3,
    k_survival_custom_skull_count = 3
};

enum e_survival_variant_flags
{
    _survival_variant_enable_scenario_hazards_bit = 0,
    _survival_variant_generator_defend_all_bit,
    _survival_variant_generator_random_spawn_bit,
    _survival_variant_enable_weapon_drops_bit,
    _survival_variant_enable_ammo_crates_bit,
    k_survival_variant_flag_count
};

enum e_survival_wave_flags
{
    _survival_wave_delivered_via_dropship_bit = 0,
    k_survival_wave_flag_count
};

enum e_wave_squad_advance_type
{
    _wave_squad_advance_type_random = 0,
    _wave_squad_advance_type_sequential,
    k_wave_squad_advance_type_count = 2
};

/* ---------- definitions */

struct s_survival_wave_properties_definition
{
    c_flags_no_init<e_survival_wave_flags, unsigned char, k_survival_wave_flag_count> flags;
    c_enum_no_init<e_wave_squad_advance_type, unsigned char, 0, k_wave_squad_advance_type_count> squad_advance_type;
    s_tag_block possible_squads;
};

struct s_survival_round_properties_definition
{
    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> skull_flags;
    s_survival_wave_properties_definition initial_wave;
    s_survival_wave_properties_definition primary_wave;
    s_survival_wave_properties_definition boss_wave;
};

struct s_survival_bonus_round_properties_definition
{
    c_flags_no_init<e_game_skulls, unsigned long, k_game_skulls_count> skull_flags;
    short duration_seconds;
    s_survival_wave_properties_definition wave;
};

struct s_custom_skull_definition
{
    long spartan_traits_name;
    long elite_traits_name;
    long ai_traits_name;
};

struct s_survival_variant_settings
{
    c_flags_no_init<e_survival_variant_flags, unsigned char, k_survival_variant_flag_count> flags; // 0x50
    c_enum_no_init<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> campaign_difficulty_level;
    unsigned char unused[2];
    unsigned char set_count; // 0x54
    char bonus_lives_awarded;
    short bonus_target;
    short bonus_lives_on_elite_player_death;
    short extra_life_score_target;
    short shared_team_life_count;
    short elite_life_count;
    short maximum_lives;
    short generator_count;
    long spartan_traits_name; // 0x64
    long elite_traits_name;
    long ai_traits_name;
    s_tag_block elite_respawn_options; // 0x70
    s_tag_block sets;
    s_tag_block rounds;
    s_survival_bonus_round_properties_definition bonus_round; // 0x94
    s_tag_block custom_skulls; // 0xAC
};

struct s_game_engine_survival_variant_definition :
    s_game_engine_base_variant_definition
{
    union
    {
        s_survival_variant_settings survival;
    unsigned char m_survival_data[0xB8 - 0x50]; // 0x50
    };
};

struct c_skull_flags_game_engine_option_metadata
{
    typedef unsigned long t_storage_type;
    typedef unsigned long t_return_type;

    enum
    {
        k_minimum_value = 0,
        k_maximum_value = FLAG(k_game_skulls_count),
        k_default_value = 0
    };

    static char const * get_name(void);
};

struct s_survival_set_properties
{
    void initialize(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_game_engine_option<c_skull_flags_game_engine_option_metadata> skull_flags;
};

struct s_survival_wave_properties
{
    void initialize(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    struct c_wave_squad_count_game_engine_option_metadata
    {
        typedef char t_storage_type;
        typedef char t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = k_maximum_survival_possible_wave_squads,
            k_default_value = 0
        };

        static char const * get_name(void);
    };

    struct c_possible_wave_squad_game_engine_option_metadata
    {
        typedef char t_storage_type;
        typedef char t_return_type;

        enum
        {
            k_minimum_value = -1,
            k_maximum_value = 128,
            k_default_value = -1
        };

        static char const * get_name(void);
    };

    c_flags<e_survival_wave_flags, unsigned char, k_survival_wave_flag_count, s_default_enum_string_resolver> flags; // 0x0
    c_enum<e_wave_squad_advance_type, unsigned char, 0, k_wave_squad_advance_type_count, s_default_enum_string_resolver> squad_advance_type; // 0x1
    c_game_engine_option<c_wave_squad_count_game_engine_option_metadata> squad_count; // 0x2
    c_game_engine_option<c_possible_wave_squad_game_engine_option_metadata> possible_squads[k_maximum_survival_possible_wave_squads]; // 0x3
};

struct s_survival_round_properties
{
    void initialize(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    c_game_engine_option<c_skull_flags_game_engine_option_metadata> skull_flags; // 0x0
    s_survival_wave_properties initial_wave; // 0x4
    s_survival_wave_properties primary_wave; // 0x13
    s_survival_wave_properties boss_wave; // 0x22
};

struct s_survival_bonus_round_properties
{
    void initialize(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    struct c_duration_seconds_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 3600,
            k_default_value = 0
        };

        static char const * get_name(void);
    };

    c_game_engine_option<c_duration_seconds_game_engine_option_metadata> duration_seconds; // 0x0
    c_game_engine_option<c_skull_flags_game_engine_option_metadata> skull_flags; // 0x4
    s_survival_wave_properties wave; // 0x8
};

struct s_custom_skull
{
    void initialize(void);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);
    void set(s_custom_skull_definition const * definition);

    c_player_traits const * get_spartan_traits(void) const
    {
        return &m_spartan_traits;
    }

    c_player_traits const * get_elite_traits(void) const
    {
        return &m_elite_traits;
    }

    c_ai_traits const * get_ai_traits(void) const
    {
        return &m_ai_traits;
    }

    c_player_traits * get_spartan_traits_writeable(void)
    {
        return &m_spartan_traits;
    }

    c_player_traits * get_elite_traits_writeable(void)
    {
        return &m_elite_traits;
    }

    c_ai_traits * get_ai_traits_writeable(void)
    {
        return &m_ai_traits;
    }

    c_player_traits m_spartan_traits; // 0x0
    c_player_traits m_elite_traits; // 0x2C
    c_ai_traits m_ai_traits; // 0x58
};

extern long survival_mode_get_wave_template_definition_name(long wave_template_index);
extern long survival_mode_find_wave_template_definition_by_name(long name);

class c_game_engine_survival_variant :
    public c_game_engine_base_variant
{
public:
    struct c_campaign_difficulty_level_game_engine_option_metadata
    {
        typedef e_campaign_difficulty_level t_storage_type;
        typedef e_campaign_difficulty_level t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 4,
            k_default_value = 1
        };

        static char const * get_name(void);
    };

    struct c_set_count_game_engine_option_metadata
    {
        typedef unsigned char t_storage_type;
        typedef unsigned char t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 200,
            k_default_value = 0
        };

        static char const * get_name(void);
    };

    struct c_bonus_lives_awarded_game_engine_option_metadata
    {
        typedef char t_storage_type;
        typedef char t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 10,
            k_default_value = 4
        };

        static char const * get_name(void);
    };

    struct c_bonus_target_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 32767,
            k_default_value = 10000
        };

        static char const * get_name(void);
    };

    struct c_bonus_lives_on_elite_player_death_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 32767,
            k_default_value = 10
        };

        static char const * get_name(void);
    };

    struct c_shared_team_life_count_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = -1,
            k_maximum_value = 100,
            k_default_value = 10
        };

        static char const * get_name(void);
    };

    struct c_elite_life_count_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = -1,
            k_maximum_value = 100,
            k_default_value = 10
        };

        static char const * get_name(void);
    };

    struct c_extra_life_score_target_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 32767,
            k_default_value = 10000
        };

        static char const * get_name(void);
    };

    struct c_maximum_lives_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = -1,
            k_maximum_value = 99,
            k_default_value = 25
        };

        static char const * get_name(void);
    };

    struct c_generator_count_game_engine_option_metadata
    {
        typedef short t_storage_type;
        typedef short t_return_type;

        enum
        {
            k_minimum_value = 0,
            k_maximum_value = 3,
            k_default_value = 0
        };

        static char const * get_name(void);
    };

    virtual void initialize(void);
    virtual void encode(c_bitstream * packet) const;
    virtual void decode(c_bitstream * packet);

    virtual bool can_be_cast_to(e_game_engine_type game_engine_type, void const ** out_variant) const
    {
        *out_variant = game_engine_type == _game_engine_type_survival ? this : NULL;
        return *out_variant != NULL;
    }

    virtual c_game_engine_respawn_options const * get_team_respawn_options(e_multiplayer_team team) const;
    c_game_engine_respawn_options const * get_team_respawn_options(e_campaign_team team) const;

    c_player_traits const * get_spartan_traits(void) const
    {
        return &m_spartan_traits;
    }

    c_player_traits const * get_elite_traits(void) const
    {
        return &m_elite_traits;
    }

    c_ai_traits const * get_ai_traits(void) const
    {
        return &m_ai_traits;
    }

    s_custom_skull const * get_custom_skull_traits(long custom_skull_index) const
    {
        return &m_custom_skulls[custom_skull_index];
    }

    e_campaign_difficulty_level get_campaign_difficulty_level(void) const
    {
        return m_campaign_difficulty_level.get_value();
    }

    short get_extra_life_score_target(void) const
    {
        return m_extra_life_score_target.get_value();
    }

    c_game_engine_respawn_options const * get_elite_respawn_options(void) const
    {
        return &m_elite_respawn_options;
    }

    unsigned char get_set_count(void) const
    {
        return m_set_count.get_value();
    }

    char get_bonus_lives_awarded(void) const
    {
        return m_bonus_lives_awarded.get_value();
    }

    short get_bonus_lives_on_elite_player_death(void) const
    {
        return m_bonus_lives_on_elite_player_death.get_value();
    }

    short get_bonus_target(void) const
    {
        return m_bonus_target.get_value();
    }

    short get_shared_team_life_count(void) const
    {
        return m_shared_team_life_count.get_value();
    }

    short get_elite_life_count(void) const
    {
        return m_elite_life_count.get_value();
    }

    short get_maximum_lives(void) const
    {
        return m_maximum_lives.get_value();
    }

    short get_generator_count(void) const
    {
        return m_generator_count.get_value();
    }

    bool get_enable_scenario_hazards(void) const
    {
        return m_flags.test(_survival_variant_enable_scenario_hazards_bit);
    }

    bool get_enable_weapon_drops(void) const
    {
        return m_flags.test(_survival_variant_enable_weapon_drops_bit);
    }

    bool get_enable_ammo_crates(void) const
    {
        return m_flags.test(_survival_variant_enable_ammo_crates_bit);
    }

    bool get_generator_defend_all(void) const
    {
        return m_flags.test(_survival_variant_generator_defend_all_bit);
    }

    bool get_generator_random_spawn(void) const
    {
        return m_flags.test(_survival_variant_generator_random_spawn_bit);
    }

    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> get_round_skulls(long round_index) const
    {
        return m_rounds[round_index].skull_flags.get_value();
    }

    c_flags<e_game_skulls, unsigned long, k_game_skulls_count> get_bonus_round_skulls(void) const
    {
        return m_bonus_round.skull_flags.get_value();
    }

    short get_bonus_round_duration(void) const
    {
        return m_bonus_round.duration_seconds.get_value();
    }

    c_enum<e_wave_squad_advance_type, unsigned char, 0, k_wave_squad_advance_type_count, s_default_enum_string_resolver> get_wave_squad_advance_type(long wave_index) const
    {
        return get_wave_properties(wave_index)->squad_advance_type;
    }

    long get_wave_squad_type_count(long wave_index) const
    {
        return get_wave_properties(wave_index)->squad_count.get_value();
    }

    char get_wave_squad_type(long wave_index, long squad_index) const
    {
        return get_wave_properties(wave_index)->possible_squads[squad_index].get_value();
    }

    long get_wave_squad_type_name(long wave_index, long squad_index) const
    {
        return survival_mode_get_wave_template_definition_name(get_wave_squad_type(wave_index, squad_index));
    }

    bool get_wave_uses_dropship(long wave_index) const
    {
        return get_wave_properties(wave_index)->flags.test(_survival_wave_delivered_via_dropship_bit);
    }

    void set(s_game_engine_survival_variant_definition const * definition);
    void set_spartan_traits(s_game_engine_player_traits const * traits);
    void set_elite_traits(s_game_engine_player_traits const * traits);
    void set_ai_traits(s_game_engine_ai_traits const * traits);
    void set_bonus_lives_awarded(char lives);
    void set_bonus_target(short target);
    void set_bonus_lives_on_elite_player_death(short lives);
    void set_shared_team_life_count(short count);
    void set_enable_scenario_hazards(bool enabled);
    void set_enable_weapon_drops(bool enabled);
    void set_enable_ammo_crates(bool enabled);

    void set_campaign_difficulty_level(e_campaign_difficulty_level level)
    {
        m_campaign_difficulty_level.set_value(level);
    }

    void set_set_count(unsigned char count)
    {
        m_set_count.set_value(count);
    }

    void set_elite_life_count(short count)
    {
        m_elite_life_count.set_value(count);
    }

    void set_extra_life_score_target(short score_target)
    {
        m_extra_life_score_target.set_value(score_target);
    }

    void set_maximum_lives(short lives)
    {
        m_maximum_lives.set_value(lives);
    }

    void set_generator_count(short count)
    {
        m_generator_count.set_value(count);
    }

    void set_generator_defend_all(bool enabled)
    {
        m_flags.set(_survival_variant_generator_defend_all_bit, enabled);
    }

    void set_generator_random_spawn(bool enabled)
    {
        m_flags.set(_survival_variant_generator_random_spawn_bit, enabled);
    }

    c_player_traits * get_spartan_traits_writeable(void)
    {
        return &m_spartan_traits;
    }

    c_player_traits * get_elite_traits_writeable(void)
    {
        return &m_elite_traits;
    }

    c_ai_traits * get_ai_traits_writeable(void)
    {
        return &m_ai_traits;
    }

    c_game_engine_respawn_options * get_elite_respawn_options_writeable(void)
    {
        return &m_elite_respawn_options;
    }

    s_custom_skull * get_custom_skull_traits_writeable(long custom_skull_index)
    {
        return &m_custom_skulls[custom_skull_index];
    }

    void set_round_skull(long round_index, e_game_skulls skull, bool enabled)
    {
        SET_FLAG(m_rounds[round_index].skull_flags.get_value_writeable(), skull, enabled);
    }

    void set_bonus_round_skull(long round_index, e_game_skulls skull, bool enabled)
    {
        SET_FLAG(m_bonus_round.skull_flags.get_value_writeable(), skull, enabled);
    }

    void set_bonus_round_duration(short duration_seconds)
    {
        m_bonus_round.duration_seconds.set_value(duration_seconds);
    }

    void set_wave_uses_dropship(long wave_index, bool uses_dropship)
    {
        get_wave_properties_writeable(wave_index)->flags.set(_survival_wave_delivered_via_dropship_bit, uses_dropship);
    }

    void set_wave_squad_advance_type(long wave_index, c_enum<e_wave_squad_advance_type, unsigned char, 0, k_wave_squad_advance_type_count, s_default_enum_string_resolver> squad_advance_type)
    {
        get_wave_properties_writeable(wave_index)->squad_advance_type = squad_advance_type;
    }

    void set_wave_squad_type_name(long wave_index, long squad_index, long squad_type_name)
    {
        get_wave_properties_writeable(wave_index)->possible_squads[squad_index].set_value(static_cast<char>(survival_mode_find_wave_template_definition_by_name(squad_type_name)));
    }

protected:
    void set_wave_properties(s_survival_wave_properties_definition const * definition, s_survival_wave_properties * properties);
    s_survival_wave_properties const * get_wave_properties(long wave_index) const;
    s_survival_wave_properties * get_wave_properties_writeable(long wave_index);

    c_flags<e_survival_variant_flags, unsigned char, k_survival_variant_flag_count, s_default_enum_string_resolver> m_flags; // 0x734
    c_game_engine_option<c_campaign_difficulty_level_game_engine_option_metadata> m_campaign_difficulty_level; // 0x738
    c_game_engine_option<c_set_count_game_engine_option_metadata> m_set_count; // 0x73C
    c_game_engine_option<c_bonus_lives_awarded_game_engine_option_metadata> m_bonus_lives_awarded; // 0x73D
    c_game_engine_option<c_bonus_target_game_engine_option_metadata> m_bonus_target; // 0x73E
    c_game_engine_option<c_bonus_lives_on_elite_player_death_game_engine_option_metadata> m_bonus_lives_on_elite_player_death; // 0x740
    s_static_array<s_survival_round_properties, k_survival_rounds_per_set> m_rounds; // 0x744
    s_survival_bonus_round_properties m_bonus_round; // 0x7E0
    c_player_traits m_spartan_traits; // 0x7F8
    c_player_traits m_elite_traits; // 0x824
    c_ai_traits m_ai_traits; // 0x850
    s_static_array<s_custom_skull, k_survival_custom_skull_count> m_custom_skulls; // 0x85C
    c_game_engine_respawn_options m_elite_respawn_options; // 0x988
    c_game_engine_option<c_shared_team_life_count_game_engine_option_metadata> m_shared_team_life_count; // 0x9C0
    c_game_engine_option<c_elite_life_count_game_engine_option_metadata> m_elite_life_count; // 0x9C2
    c_game_engine_option<c_extra_life_score_target_game_engine_option_metadata> m_extra_life_score_target; // 0x9C4
    c_game_engine_option<c_maximum_lives_game_engine_option_metadata> m_maximum_lives; // 0x9C6
    c_game_engine_option<c_generator_count_game_engine_option_metadata> m_generator_count; // 0x9C8
};

/* ---------- prototypes */

extern long survival_wave_get_round(long wave_index);
extern bool survival_wave_is_bonus(long wave_index);
extern bool survival_wave_is_initial(long wave_index);
extern bool survival_wave_is_boss(long wave_index);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_SURVIVAL_TRAITS_H__

