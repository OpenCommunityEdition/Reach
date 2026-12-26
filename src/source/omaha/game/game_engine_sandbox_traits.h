#pragma once
#ifndef __GAME_ENGINE_SANDBOX_TRAITS_H__
#define __GAME_ENGINE_SANDBOX_TRAITS_H__

/* ---------- headers */

#include "omaha\game\game_engine_player_traits_structures.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_sandbox_variant_flags
{
    _sandbox_variant_open_channel_voice_bit = 0,
    _sandbox_variant_requires_all_objects_bit = 1,
    k_sandbox_variant_flag_count = 2
};

bool const k_default_sandbox_open_channel_voice = true;
short const k_minimum_sandbox_respawn_time = 0;
short const k_default_sandbox_respawn_time = 5;
short const k_maximum_sandbox_respawn_time = 60;
long const k_sandbox_edit_mode_bit_count = 2;
long const k_sandbox_respawn_time_bit_count = 6;

/* ---------- definitions */

struct s_game_engine_sandbox_variant_definition :
    s_game_engine_base_variant_definition
{
    enum
    {
        k_number_of_sandbox_respawn_time_presets = 12
    };

    unsigned long flags;
    short edit_mode;
    short respawn_time;
    long player_traits;
};

class c_game_engine_sandbox_variant :
    public c_game_engine_custom_variant
{
public:
    enum e_sandbox_edit_mode_settings
    {
        _sandbox_edit_mode_all_players = 0,
        _sandbox_edit_mode_leader_only,
        k_number_of_sandbox_edit_mode_settings
    };

protected:
    virtual long get_game_engine_name_string_id(void) const;
    virtual long get_game_engine_default_description_string_id(void) const;

public:
    c_game_engine_sandbox_variant(void)
    {
    }

    virtual void initialize(void);
    virtual void validate(void);
    virtual void encode(c_bitstream * packet) const;
    virtual void decode(c_bitstream * packet);

    virtual bool can_add_to_recent_list(void) const
    {
        return false;
    }

    virtual long get_score_to_win_round(void) const
    {
        return 0;
    }

    virtual bool can_be_cast_to(e_game_engine_type game_engine_type, void const ** out_variant) const
    {
        if (game_engine_type == _game_engine_type_sandbox)
        {
            *out_variant = this;
            return true;
        }

        *out_variant = NULL;
        return false;
    }

    bool is_valid(void) const;
    void set(c_game_engine_sandbox_variant const * variant);
    void set(s_game_engine_sandbox_variant_definition const * variant_definition);

    bool get_open_channel_voice(void) const
    {
        return m_flags.test(_sandbox_variant_open_channel_voice_bit);
    }

    long get_label_string_count(void) const;
    char const * get_label_string(long label_index) const;
    void set_open_channel_voice(bool enabled);
    bool get_requires_all_objects(void) const
    {
        return m_flags.test(_sandbox_variant_requires_all_objects_bit);
    }
    e_sandbox_edit_mode_settings get_edit_mode(void) const;
    void set_edit_mode(e_sandbox_edit_mode_settings value);
    short get_respawn_time(void) const;
    void set_respawn_time(short value);
    c_player_traits const * get_player_traits(void) const;
    c_player_traits * get_player_traits_writeable(void);
    void set_player_traits(c_player_traits const * traits);
    void set_player_traits(s_game_engine_player_traits const * traits);

private:
    c_flags_no_init<e_sandbox_variant_flags, unsigned char, k_sandbox_variant_flag_count, s_default_enum_string_resolver> m_flags; // 0xF7A8
    c_enum<e_sandbox_edit_mode_settings, char, _sandbox_edit_mode_all_players, k_number_of_sandbox_edit_mode_settings, s_default_enum_string_resolver> m_edit_mode; // 0xF7A9
    short m_respawn_time; // 0xF7AA
    c_player_traits m_player_traits; // 0xF7AC
};

/* ---------- prototypes */

extern void sandbox_load_label_strings_from_megalo_engine(char const * name);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_SANDBOX_TRAITS_H__
