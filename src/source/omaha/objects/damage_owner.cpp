/* ---------- headers */

#include "omaha\objects\damage_owner.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_allegiance.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\objects\object_types.h"
#include "omaha\objects\objects.h"
#include "omaha\units\units.h"
#include "omaha\units\vehicles.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\damage_owner.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_damage_owner const private_damage_owner_unknown =
{
    NONE,
    NONE,
    c_game_team(),
    0,
    {}
};
s_damage_owner const *const global_damage_owner_unknown = &private_damage_owner_unknown;

/* ---------- public code */

void damage_owner_set(s_damage_owner * damage_owner, long damage_owner_object_index, long damage_owner_player_index, c_game_team damage_owner_team_index)
{
    memset(damage_owner, 0, sizeof(*damage_owner));
    damage_owner->owner_object_index = damage_owner_object_index;
    damage_owner->owner_player_index = damage_owner_player_index;
    damage_owner->owner_team_index = damage_owner_team_index;
}

void assert_damage_owner_valid(s_damage_owner const * damage_owner)
{
    if (damage_owner->owner_object_index != NONE)
    {
        void * object = object_try_and_get_and_verify_type(damage_owner->owner_object_index, static_cast<unsigned long>(NONE));
        (void)object;
    }
    if (damage_owner->owner_player_index != NONE)
    {
        void * player = datum_try_and_get(player_data, damage_owner->owner_player_index);
        (void)player;
    }
    {
        bool team_valid = damage_owner->owner_team_index.is_valid();
        (void)team_valid;
    }
}

void damage_owner_handle_deleted_object(s_damage_owner * damage_owner, long deleted_object_index)
{
    if (damage_owner->owner_object_index == deleted_object_index)
    {
        damage_owner->owner_object_index = NONE;
        if (damage_owner->owner_player_index == NONE)
        {
            *damage_owner = *global_damage_owner_unknown;
        }
    }
}

void damage_compute_damage_owner_from_object_index(long object_index, s_damage_owner * damage_owner)
{
    if (object_index != NONE)
    {
        vassert_tag_debug_untracked_jul_11_2011(
            93,
            object_try_and_get_and_verify_type(object_index, static_cast<unsigned long>(NONE)) != NULL,
            "DAMAGE WARNING: tried to compute a damage owner from an invalid object index");

        object_datum const * object = static_cast<object_datum const *>(object_get_and_verify_type_const(object_index, static_cast<unsigned long>(NONE)));
        bool object_controller_found = false;
        if ((FLAG(object->object.m_object_identifier.get_type()) & _object_type_mask_unit) != 0)
        {
            object_datum const * unit = object;
            if ((FLAG(object->object.m_object_identifier.get_type()) & _object_type_mask_vehicle) != 0
                && vehicle_get_auto_turret_damage_owner(object_index, damage_owner))
            {
                object_controller_found = true;
            }
            else if (unit->unit.motion_control_unit_index != NONE)
            {
                object_controller_found = true;
                damage_compute_damage_owner_from_object_index(unit->unit.motion_control_unit_index, damage_owner);
            }
            else if (unit->unit.m_unknown_1BC != NONE || unit->unit.m_unknown_1CC != NONE)
            {
                object_controller_found = true;
                damage_owner_set(damage_owner, object_index, unit->unit.m_unknown_1CC, *reinterpret_cast<c_game_team const *>(unit->unit.team));
            }
        }
        if (!object_controller_found)
        {
            object_get_damage_owner(object_index, damage_owner);
        }
    }
    else
    {
        *damage_owner = *global_damage_owner_unknown;
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
