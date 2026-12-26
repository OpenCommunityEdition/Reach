#pragma once
#ifndef __MEGALOGAMENGINE_PLAYER_REFERENCE_H__
#define __MEGALOGAMENGINE_PLAYER_REFERENCE_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_explicit_object.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_player.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_team.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

class c_player_reference
{
public:
    enum e_player_reference_type
    {
        _player_reference_type_explicit_player = 0,
        _player_reference_type_player_variable,
        _player_reference_type_object_variable,
        _player_reference_type_team_variable,
        k_player_reference_type_count
    };

    long get_player_index(void) const;
    void set_value(long player_index) const;
    bool resolve_references(void);
    bool is_writeable(void) const;
    bool is_networked(s_custom_game_engine_definition const * definition) const;
    void initialize_from_global_variable(long variable_index);
    bool operator==(c_player_reference const & other) const;
    bool operator!=(c_player_reference const & other) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    union
    {
        c_explicit_player m_explicit_player;
        c_explicit_object m_explicit_object;
        c_explicit_team m_explicit_team;
    }; // 0x0
    unsigned char m_variable_index; // 0x1
    c_enum_no_init<e_player_reference_type, unsigned char, _player_reference_type_explicit_player, k_player_reference_type_count> m_type; // 0x2
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_PLAYER_REFERENCE_H__
