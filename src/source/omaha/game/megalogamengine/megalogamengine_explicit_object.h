#ifndef __MEGALOGAMENGINE_EXPLICIT_OBJECT_H__
#define __MEGALOGAMENGINE_EXPLICIT_OBJECT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\game\\megalogamengine\\megalogamengine_explicit_object.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_custom_game_engine_definition;

class c_explicit_object
{
public:
    enum e_explicit_object_type
    {
        _explicit_object_type_none = 0,
        _explicit_object_type_global_object_variable_0,
        _explicit_object_type_global_object_variable_1,
        _explicit_object_type_global_object_variable_2,
        _explicit_object_type_global_object_variable_3,
        _explicit_object_type_global_object_variable_4,
        _explicit_object_type_global_object_variable_5,
        _explicit_object_type_global_object_variable_6,
        _explicit_object_type_global_object_variable_7,
        _explicit_object_type_global_object_variable_8,
        _explicit_object_type_global_object_variable_9,
        _explicit_object_type_global_object_variable_10,
        _explicit_object_type_global_object_variable_11,
        _explicit_object_type_global_object_variable_12,
        _explicit_object_type_global_object_variable_13,
        _explicit_object_type_global_object_variable_14,
        _explicit_object_type_global_object_variable_15,
        _explicit_object_type_current_object,
        _explicit_object_type_hud_target_object,
        _explicit_object_type_killed_object,
        _explicit_object_type_killer_object,
        k_explicit_object_type_count
    };

    long get_object_index(void) const;
    void set_value(long object_index) const;
    void initialize_from_global_variable(long variable_index);
    bool is_writeable(void) const;
    bool is_networked(s_custom_game_engine_definition const * definition) const;
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

    bool operator==(c_explicit_object const & other) const
    {
        return m_type == other.m_type;
    }

private:
    bool is_global_object_variable(void) const
    {
        return m_type >= _explicit_object_type_global_object_variable_0 &&
            m_type <= _explicit_object_type_global_object_variable_15;
    }

    long get_global_object_variable_index(void) const
    {
#line 45
        assert_tag_debug_untracked_jul_11_2011(45, is_global_object_variable());
        return m_type - _explicit_object_type_global_object_variable_0;
    }

    c_enum_no_init<e_explicit_object_type, char, _explicit_object_type_none, k_explicit_object_type_count> m_type; // 0x0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MEGALOGAMENGINE_EXPLICIT_OBJECT_H__
