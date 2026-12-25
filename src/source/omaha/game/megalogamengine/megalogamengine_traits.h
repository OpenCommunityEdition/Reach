#ifndef __MEGALOGAMENGINE_TRAITS_H__
#define __MEGALOGAMENGINE_TRAITS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_variant.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game/megalogamengine/megalogamengine_traits.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline long c_game_engine_custom_variant::get_user_defined_option_value_index(long user_defined_option_index) const
{
    assert_tag_debug_untracked_jul_11_2011(67, !user_defined_options[user_defined_option_index].is_ranged_option);
    return user_defined_option_values[user_defined_option_index];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MEGALOGAMENGINE_TRAITS_H__

