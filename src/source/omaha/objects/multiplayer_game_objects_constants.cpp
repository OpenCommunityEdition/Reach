#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\multiplayer_game_objects_constants.cpp"

/* ---------- headers */

#include "omaha\objects\multiplayer_game_objects_constants.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- globals */

char const * g_multiplayer_object_boundary_shape_names[k_multiplayer_object_boundary_shape_count] =
{
    "unused",
    "sphere",
    "cylinder",
    "box",
};

char const * g_multiplayer_object_type_names[k_multiplayer_object_type_count] =
{
    "ordinary",
    "weapon",
    "grenade",
    "projectile",
    "powerup",
    "equipment",
    "ammo pack",
    "light land vehicle",
    "heavy land vehicle",
    "flying vehicle",
    "turret",
    "device",
    "teleporter 2way",
    "teleporter sender",
    "teleporter receiver",
    "player spawn location",
    "player respawn zone",
    "secondary objective",
    "primary objective",
    "named location area",
    "danger zone",
    "fireteam 1 respawn zone",
    "fireteam 2 respawn zone",
    "fireteam 3 respawn zone",
    "fireteam 4 respawn zone",
    "safe volume",
    "kill volume",
    "cinematic camera position",
};

s_string_list_definition multiplayer_object_boundary_shape =
{
    "multiplayer_object_boundary_shape", k_multiplayer_object_boundary_shape_count, g_multiplayer_object_boundary_shape_names,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 64 }
};

s_string_list_definition multiplayer_object_type =
{
    "multiplayer_object_type", k_multiplayer_object_type_count, g_multiplayer_object_type_names,
    0, 0, { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 65 }
};

/* ---------- public code */

void s_multiplayer_object_boundary_shape_string_resolver::to_string(e_multiplayer_object_boundary_shape value, c_static_string<64> * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(73, (long)value >= (long)c_multiplayer_object_boundary_shape::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(73, (long)value < (long)c_multiplayer_object_boundary_shape::k_maximum_value_plus_one);
    value = static_cast<e_multiplayer_object_boundary_shape>(PIN(value, c_multiplayer_object_boundary_shape::k_minimum_value, c_multiplayer_object_boundary_shape::k_maximum_value_plus_one - 1));
    buffer->set(g_multiplayer_object_boundary_shape_names[value]);
}

void s_multiplayer_object_type_string_resolver::to_string(e_multiplayer_object_type value, c_static_string<64> * buffer)
{
    assert_tag_debug_untracked_jul_11_2011(77, (long)value >= (long)c_multiplayer_object_type::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(77, (long)value < (long)c_multiplayer_object_type::k_maximum_value_plus_one);
    value = static_cast<e_multiplayer_object_type>(PIN(value, c_multiplayer_object_type::k_minimum_value, c_multiplayer_object_type::k_maximum_value_plus_one - 1));
    buffer->set(g_multiplayer_object_type_names[value]);
}
