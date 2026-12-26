#ifndef __MEGALOGAMENGINE_EXPLICIT_TEAM_H__
#define __MEGALOGAMENGINE_EXPLICIT_TEAM_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_constants.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_explicit_team.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

class c_explicit_team
{
public:
    enum e_explicit_team_type
    {
        _explicit_team_type_none = _multiplayer_team_designator_none,
        _explicit_team_type_named_team_0 = _multiplayer_team_designator_0,
        _explicit_team_type_named_team_1,
        _explicit_team_type_named_team_2,
        _explicit_team_type_named_team_3,
        _explicit_team_type_named_team_4,
        _explicit_team_type_named_team_5,
        _explicit_team_type_named_team_6,
        _explicit_team_type_named_team_7,
        _explicit_team_type_named_team_8,
        _explicit_team_type_global_team_variable_0,
        _explicit_team_type_global_team_variable_1,
        _explicit_team_type_global_team_variable_2,
        _explicit_team_type_global_team_variable_3,
        _explicit_team_type_global_team_variable_4,
        _explicit_team_type_global_team_variable_5,
        _explicit_team_type_global_team_variable_6,
        _explicit_team_type_global_team_variable_7,
        _explicit_team_type_current_team,
        _explicit_team_type_hud_player_team,
        _explicit_team_type_hud_target_team,
        k_explicit_team_type_count
    };

    e_multiplayer_team_designator get_team_designator(void) const;
    void set_value(e_multiplayer_team_designator team_designator) const;
    bool is_writeable(void) const;
    bool is_networked(s_custom_game_engine_definition const * definition) const;
    void initialize_from_global_variable(long variable_index);
    void initialize_from_team_designator(e_multiplayer_team_designator team_designator);
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    bool operator==(c_explicit_team const & other) const
    {
        return m_type == other.m_type;
    }

    bool is_named_team(void) const
    {
        return m_type >= _explicit_team_type_none &&
            m_type <= _explicit_team_type_named_team_8;
    }

    bool is_global_team_variable(void) const
    {
        return m_type >= _explicit_team_type_global_team_variable_0 &&
            m_type <= _explicit_team_type_global_team_variable_7;
    }

private:
    long get_global_team_variable_index(void) const
    {
#line 48
        assert_tag_debug_untracked_jul_11_2011(48, is_global_team_variable());
        return m_type - _explicit_team_type_global_team_variable_0;
    }

    c_enum_no_init<e_explicit_team_type, char, _explicit_team_type_none, k_explicit_team_type_count> m_type; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MEGALOGAMENGINE_EXPLICIT_TEAM_H__
