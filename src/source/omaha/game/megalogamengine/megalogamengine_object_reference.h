#pragma once
#ifndef __MEGALOGAMENGINE_OBJECT_REFERENCE_H__
#define __MEGALOGAMENGINE_OBJECT_REFERENCE_H__

/* ---------- headers */

#include "omaha\game\megalogamengine\megalogamengine_explicit_object.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_player.h"
#include "omaha\game\megalogamengine\megalogamengine_explicit_team.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

class c_object_reference
{
public:
    enum e_object_reference_type
    {
        _object_reference_type_explicit_object = 0,
        _object_reference_type_player_variable,
        _object_reference_type_object_variable,
        _object_reference_type_team_variable,
        _object_reference_type_explicit_player_unit,
        _object_reference_type_player_player_variable_unit,
        _object_reference_type_object_player_variable_unit,
        _object_reference_type_team_player_variable_unit,
        k_object_reference_type_count
    };

    long get_object_index(void) const;
    long get_player_index(void) const;
    void set_value(long object_index) const;
    bool is_writeable(void) const;
    bool is_networked(s_custom_game_engine_definition const * definition) const;
    bool is_player_reference(void) const;
    void initialize_from_global_variable(long variable_index);
    bool operator==(c_object_reference const & other) const;
    bool operator!=(c_object_reference const & other) const;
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
    c_enum_no_init<e_object_reference_type, unsigned char, _object_reference_type_explicit_object, k_object_reference_type_count> m_type; // 0x2
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_OBJECT_REFERENCE_H__
