#ifndef __MEGALOGAMENGINE_VARIANT_VARIABLE_H__
#define __MEGALOGAMENGINE_VARIANT_VARIABLE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_timer_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_custom_variable_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_object_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_player_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_team_reference.h"
#include "omaha\game\megalogamengine\megalogamengine_variable_values.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_variant_variable.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

struct s_variant_variable
{
public:
    c_enum<e_variable_type, unsigned char, _variable_type_number, k_variable_type_count> get_type(void) const
    {
        return type;
    }

    c_custom_variable_reference const * get_numeric(void) const
    {
#line 29
        assert_tag_debug_untracked_jul_11_2011(29, type==_variable_type_number);
        return &m_numeric;
    }

    c_player_reference const * get_player(void) const
    {
#line 32
        assert_tag_debug_untracked_jul_11_2011(32, type==_variable_type_player);
        return &m_player;
    }

    c_team_reference const * get_team(void) const
    {
#line 35
        assert_tag_debug_untracked_jul_11_2011(35, type==_variable_type_team);
        return &m_team;
    }

    c_object_reference const * get_object(void) const
    {
#line 38
        assert_tag_debug_untracked_jul_11_2011(38, type==_variable_type_object);
        return &m_object;
    }

    c_custom_timer_reference const * get_timer(void) const
    {
#line 41
        assert_tag_debug_untracked_jul_11_2011(41, type==_variable_type_timer);
        return &m_timer;
    }

    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    union
    {
        c_custom_variable_reference m_numeric;
        c_player_reference m_player;
        c_object_reference m_object;
        c_team_reference m_team;
        c_custom_timer_reference m_timer;
    };
    c_enum<e_variable_type, unsigned char, _variable_type_number, k_variable_type_count> type; // 0x3
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MEGALOGAMENGINE_VARIANT_VARIABLE_H__

