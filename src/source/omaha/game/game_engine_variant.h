#ifndef __GAME_ENGINE_VARIANT_H__
#define __GAME_ENGINE_VARIANT_H__
#pragma once

/* ---------- headers */

#include "blamlib\megalogamengine_user_defined_options.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum e_game_engine_type
{
    _game_engine_type_none = 0,
    _game_engine_type_campaign = 1,
    _game_engine_type_sandbox = 1,
    _game_engine_type_custom = 2,
    _game_engine_type_forge = 2,
    _game_engine_type_megalo = 3,
    _game_engine_type_survival = 4,
    _game_engine_type_5 = 5,
    k_game_engine_type_count = 6
};

/* ---------- definitions */

class c_bitstream;
struct s_content_item_metadata;
class c_game_engine_map_override_options;
enum e_map_id;
struct s_custom_game_engine_definition;
struct utf8;

struct s_game_engine_base_variant_definition
{
    unsigned char m_base_data[0x50];
};

class c_game_engine_miscellaneous_options
{
public:
    void set_round_limit(unsigned char round_limit);
    void set_round_time_limit_minutes(unsigned char minutes);
    void set_teams_enabled(bool enabled);

private:
    unsigned char m_data[0x08];
};

class c_game_engine_respawn_options
{
public:
    void set_initial_loadout_selection_time_seconds(unsigned char seconds);

private:
    unsigned char m_data[0x38];
};

class c_game_engine_social_options
{
public:
    enum e_game_engine_social_options_flags
    {
        _game_engine_social_options_friendly_fire_enabled_bit = 0,
        _game_engine_social_options_betrayal_booting_enabled_bit = 1,
        k_game_engine_social_options_flag_count = 5,
    };

    bool get_betrayal_booting_enabled(void) const;
    void set_observers_enabled(bool enabled);

private:
    c_flags_no_init<e_game_engine_social_options_flags, short, k_game_engine_social_options_flag_count, s_default_enum_string_resolver> m_flags;
    unsigned short m_reserved;
};

class c_game_engine_base_variant
{
public:
    c_game_engine_social_options const * get_social_options(void) const;
    c_game_engine_map_override_options const * get_map_override_options(void) const;
    s_content_item_metadata const * get_metadata(void) const;
    wchar_t const * get_name(void) const;
    void set(c_game_engine_base_variant const * variant);
    void set(s_game_engine_base_variant_definition const * variant_definition, e_game_engine_type engine_type);

protected:
    virtual long get_game_engine_name_string_id(void) const;
    virtual long get_game_engine_default_description_string_id(void) const;

public:
    virtual void initialize(void);
    virtual void validate(void);
    virtual void encode(c_bitstream * packet) const;
    virtual void decode(c_bitstream * packet);
    virtual bool lossy_compare(c_game_engine_base_variant * other);
    virtual bool can_add_to_recent_list(void) const;
    virtual bool fire_teams_enabled(void) const;
    virtual long get_score_to_win_round(void) const;
    virtual void set_score_to_win_round(long score_to_win_round);

protected:
    unsigned char m_metadata[0x2B0];
    c_game_engine_miscellaneous_options m_miscellaneous_options; // 0x2B4
    c_game_engine_respawn_options m_respawn_options; // 0x2BC
    c_game_engine_social_options m_social_options; // 0x2F4
};

class c_game_engine_custom_variant :
    public c_game_engine_base_variant
{
public:
    virtual void initialize(void);
    virtual void encode(c_bitstream * packet) const;
    virtual void decode(c_bitstream * packet);
    bool is_valid(void) const;
    virtual bool fire_teams_enabled(void) const;
    virtual long get_score_to_win_round(void) const;
    virtual void set_score_to_win_round(long score_to_win_round);

    s_custom_game_engine_definition const * get_game_engine(void) const;
    bool allowed_on_default_map(e_map_id map_id) const;
    s_user_defined_option * get_user_defined_option(long user_defined_option_index);
    long get_user_defined_option_value(long user_defined_option_index) const;
    void set_user_defined_option_value(long user_defined_option_index, long value);
    long get_user_defined_option_value_index(long user_defined_option_index) const;
    void set_user_defined_option_value_index(long user_defined_option_index, long value_index);
    utf8 const * get_string(long string_index) const;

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

protected:
    unsigned char m_custom_data[0x60C4 - 0x2F8];
    c_static_stack<s_user_defined_option, k_maximum_user_defined_options> user_defined_options; // 0x60C4
    s_static_array<short, k_maximum_user_defined_options> user_defined_option_values; // 0x6388
    unsigned char m_custom_data_63A8[0xF714 - 0x63A8];
    long m_category_index; // 0xF714
    unsigned char m_custom_data_F718[0xF7A6 - 0xF718];
    bool m_fire_teams_enabled; // 0xF7A6
    unsigned char m_custom_data_F7A7[0xF7A8 - 0xF7A7];
};

class c_game_variant
{
public:
    c_game_variant(void);
    void encode(c_bitstream * packet) const;
    bool decode(c_bitstream * packet);
    void copy_from_and_validate(c_game_variant const * source);
    bool is_equal_to(c_game_variant const * other) const;
    bool lossy_compare(c_game_variant * other);
    e_game_engine_type get_game_engine_index(void) const;
    c_game_engine_base_variant const * get_active_variant(void) const;
    c_game_engine_custom_variant const * get_custom_variant(void) const;
    bool is_custom_variant(void) const;
    unsigned __int64 get_unique_id(void) const;
    void set_game_engine_index(e_game_engine_type game_engine_index);
    c_game_engine_custom_variant * get_custom_variant_writeable(void);
    void copy_from_unsafe(c_game_variant const * source);

private:
    unsigned char m_data[0xF804];
};

/* ---------- prototypes */

extern c_game_variant const * current_game_variant(void);
extern bool game_engine_variant_is_valid(c_game_variant const * variant);
extern void game_engine_variant_describe_invalidity(c_game_variant const * variant);
extern bool game_engine_variant_has_teams(c_game_variant const * variant);
extern c_game_variant * build_default_game_variant(c_game_variant * out_variant, e_game_engine_type game_engine_type);

enum e_map_id;
extern long game_engine_variant_get_maximum_team_count(c_game_variant const * variant, e_map_id map_id);

#endif // __GAME_ENGINE_VARIANT_H__
