/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\ai\\activities.cpp"

#include <string.h>

#include "omaha\ai\activities.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\ai\actors.h"
#include "omaha\ai\behavior.h"
#include "omaha\ai\squad_definitions.h"
#include "omaha\ai\squads.h"
#include "omaha\ai\stimulus.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\motor\action_system.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long const g_activity_names[k_activity_count] =
{
    0x0000014d,
    0x000000ad,
    0x0000036a,
    0x000000b2,
    0x00000464,
    0x00000465,
    0x000000ae,
    0x0000036b,
    0x0000036c,
    0x0000036d,
    0x0000036e,
    0x0000036f,
    0x00000370,
    0x00000371,
    0x00000372,
    0x0000003f,
    0x00000040,
    0x00000373,
    0x00000374,
    0x00000375,
    0x00000376,
    0x00000274,
    0x00000377,
    0x00000378,
    0x00000379,
    0x0000037a,
    0x0000037d,
    0x0000037f,
    0x0000037b,
    0x0000037c,
    0x0000037e,
};

e_ai_posture const g_activity_posture_variants[k_activity_count][k_max_activity_variants] =
{
    { (e_ai_posture)0 },
    { (e_ai_posture)0 },
    { (e_ai_posture)0 },
    { (e_ai_posture)0 },
    { (e_ai_posture)0 },
    { (e_ai_posture)0 },
    { (e_ai_posture)1 },
    { (e_ai_posture)2, (e_ai_posture)3 },
    { (e_ai_posture)5, (e_ai_posture)6, (e_ai_posture)7, (e_ai_posture)8 },
    { (e_ai_posture)9, (e_ai_posture)10 },
    { (e_ai_posture)11 },
    { (e_ai_posture)12 },
    { (e_ai_posture)13, (e_ai_posture)14 },
    { (e_ai_posture)15, (e_ai_posture)16 },
    { (e_ai_posture)17 },
    { (e_ai_posture)18 },
    { (e_ai_posture)19 },
    { (e_ai_posture)20 },
    { (e_ai_posture)21 },
    { (e_ai_posture)22 },
    { (e_ai_posture)23, (e_ai_posture)24 },
    { (e_ai_posture)25, (e_ai_posture)26 },
    { (e_ai_posture)27 },
    { (e_ai_posture)28 },
    { (e_ai_posture)29, (e_ai_posture)30 },
    { (e_ai_posture)31, (e_ai_posture)53 },
    { (e_ai_posture)47 },
    { (e_ai_posture)48, (e_ai_posture)49 },
    { (e_ai_posture)32, (e_ai_posture)33, (e_ai_posture)34, (e_ai_posture)35, (e_ai_posture)36 },
    { (e_ai_posture)37, (e_ai_posture)38, (e_ai_posture)39, (e_ai_posture)40 },
    { (e_ai_posture)50, (e_ai_posture)51, (e_ai_posture)52 },
};

s_activity_info const g_activity_info[k_activity_count] =
{
    { _activity_type_none, _activity_default_stand, _activity_exit_active, _activity_weapon_default },
    { _activity_type_behavior, _activity_default_stand, _activity_exit_active, _activity_weapon_default },
    { _activity_type_behavior, _activity_default_stand, _activity_exit_active, _activity_weapon_default },
    { _activity_type_behavior, _activity_default_crouch, _activity_exit_active, _activity_weapon_default },
    { _activity_type_behavior, _activity_default_stand, _activity_exit_active, _activity_weapon_drawn },
    { _activity_type_behavior, _activity_default_crouch, _activity_exit_active, _activity_weapon_drawn },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_drawn },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_drawn },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_active, _activity_weapon_drawn },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_bumped_by_player, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_stand, _activity_exit_active, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_never, _activity_weapon_stowed },
    { _activity_type_posture, _activity_default_crouch, _activity_exit_bumped_by_player, _activity_weapon_stowed },
};

s_posture_info const g_posture_info[k_ai_posture_count] =
{
    { (e_ai_posture)0, 0x0000014d, (e_posture_category)0, -1, true, false, false },
    { (e_ai_posture)1, 0x000003b4, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)2, 0x000003b2, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)3, 0x000003b3, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)4, 0x000003a0, (e_posture_category)0, 43, true, false, false },
    { (e_ai_posture)5, 0x0000039a, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)6, 0x0000039b, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)7, 0x0000039c, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)8, 0x0000039d, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)9, 0x00000466, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)10, 0x0000039e, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)11, 0x0000039f, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)12, 0x000003a1, (e_posture_category)0, -1, true, false, false },
    { (e_ai_posture)13, 0x000003a2, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)14, 0x000003a3, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)15, 0x000003c3, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)16, 0x000003c4, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)17, 0x000003c2, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)18, 0x000003c1, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)19, 0x000003c0, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)20, 0x000003bf, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)21, 0x000003be, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)22, 0x000000ac, (e_posture_category)0, 43, true, false, false },
    { (e_ai_posture)23, 0x000003ad, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)24, 0x000003ae, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)25, 0x000003af, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)26, 0x000003b0, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)27, 0x000003b1, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)28, 0x000003bd, (e_posture_category)0, 42, false, false, false },
    { (e_ai_posture)29, 0x000003bb, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)30, 0x000003bc, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)31, 0x000003ba, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)32, 0x000003b5, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)33, 0x000003b6, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)34, 0x000003b7, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)35, 0x000003b8, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)36, 0x000003b9, (e_posture_category)0, -1, false, false, false },
    { (e_ai_posture)37, 0x000003a6, (e_posture_category)0, 40, true, true, true },
    { (e_ai_posture)38, 0x000003a7, (e_posture_category)0, 40, true, true, true },
    { (e_ai_posture)39, 0x000003a8, (e_posture_category)0, 40, true, true, true },
    { (e_ai_posture)40, 0x000003a9, (e_posture_category)0, 40, false, true, true },
    { (e_ai_posture)41, 0x00000468, (e_posture_category)0, -1, false, true, true },
    { (e_ai_posture)42, 0x00000469, (e_posture_category)0, -1, false, true, true },
    { (e_ai_posture)43, 0x0000046a, (e_posture_category)0, -1, false, true, true },
    { (e_ai_posture)44, 0x0000046b, (e_posture_category)0, -1, false, true, true },
    { (e_ai_posture)45, 0x0000046c, (e_posture_category)0, -1, false, true, true },
    { (e_ai_posture)46, 0x0000046d, (e_posture_category)0, -1, false, true, true },
    { (e_ai_posture)47, 0x000003ab, (e_posture_category)0, -1, true, false, false },
    { (e_ai_posture)48, 0x000003ac, (e_posture_category)0, -1, true, false, false },
    { (e_ai_posture)49, 0x00000467, (e_posture_category)0, -1, true, false, false },
    { (e_ai_posture)50, 0x000003c6, (e_posture_category)0, 41, true, true, true },
    { (e_ai_posture)51, 0x000003c7, (e_posture_category)0, 41, true, true, true },
    { (e_ai_posture)52, 0x000003c8, (e_posture_category)0, 41, true, true, true },
    { (e_ai_posture)53, 0x000003aa, (e_posture_category)0, -1, true, false, false },
};

short g_activity_exit_combat_status[k_activity_exit_count] =
{
    NUMBER_OF_ACTOR_COMBAT_STATUS_LEVELS,
    _actor_combat_status_alert,
    _actor_combat_status_certain,
    NUMBER_OF_ACTOR_COMBAT_STATUS_LEVELS,
};

short g_variant_counts[k_activity_count];

/* ---------- public code */

void activities_initialize(void)
{
    for (short activity_index = 0; activity_index < k_activity_count; activity_index++)
    {
        e_ai_posture const * variant_list = g_activity_posture_variants[activity_index];
        g_variant_counts[activity_index] = 0;

        for (short variant_index = 0; variant_index < k_max_activity_variants; variant_index++)
        {
            if (variant_list[variant_index] == _ai_posture_none)
            {
                break;
            }
            else
            {
                g_variant_counts[activity_index] = g_variant_counts[activity_index] + 1;
                assert_tag_debug_untracked_jul_11_2011(82, VALID_COUNT(g_variant_counts[activity_index],k_max_activity_variants));
            }
        }
    }
}

s_posture_info const * posture_info_get(e_ai_posture posture_index)
{
    assert_tag_debug_untracked_jul_11_2011(93, VALID_INDEX(posture_index, k_ai_posture_count));

    return &g_posture_info[posture_index];
}

e_ai_posture posture_get_by_name(long name)
{
    e_ai_posture result = _ai_posture_none;

    for (short posture_index = 0; posture_index < k_ai_posture_count; posture_index++)
    {
        if (g_posture_info[posture_index].posture_name == name)
        {
            result = static_cast<e_ai_posture>(posture_index);
        }
    }

    return result;
}

s_posture_info const * posture_info_get_by_name(long name)
{
    s_posture_info const * result = NULL;
    e_ai_posture posture_index = posture_get_by_name(name);

    if (posture_index != _ai_posture_none)
    {
        result = posture_info_get(posture_index);
    }

    return result;
}

long activity_get_posture_name(long activity_index, long variant_index)
{
    long result = 0;

    if (VALID_INDEX(activity_index, k_activity_count))
    {
        e_ai_posture const * variant_list = g_activity_posture_variants[activity_index];

        assert_tag_debug_untracked_jul_11_2011(135, VALID_COUNT(g_variant_counts[activity_index], NUMBEROF(g_activity_posture_variants[activity_index])));

        if (VALID_INDEX(variant_index, g_variant_counts[activity_index]))
        {
            e_ai_posture posture = variant_list[variant_index];

            if (posture > _ai_posture_none)
            {
                s_posture_info const * info = posture_info_get(posture);
                result = info->posture_name;
            }
        }
        else
        {
            result = g_activity_names[activity_index];
        }
    }

    return result;
}

bool activity_index_get_by_name(long name, short * activity_index_ref, short * variant_index_ref)
{
    bool found = false;

    for (short activity_index = 0; !found && activity_index < k_activity_count; activity_index++)
    {
        if (name == g_activity_names[activity_index])
        {
            if (activity_index_ref != NULL)
            {
                *activity_index_ref = activity_index;
            }

            if (variant_index_ref != NULL)
            {
                *variant_index_ref = NONE;
            }

            found = true;
        }
        else
        {
            e_ai_posture const * variant_list = g_activity_posture_variants[activity_index];

            assert_tag_debug_untracked_jul_11_2011(175, VALID_COUNT(g_variant_counts[activity_index], NUMBEROF(g_activity_posture_variants[activity_index])));

            for (short variant_index = 0; !found && variant_index < g_variant_counts[activity_index]; variant_index++)
            {
                s_posture_info const * posture_info = posture_info_get(variant_list[variant_index]);

                if (posture_info->posture_name == name)
                {
                    if (activity_index_ref != NULL)
                    {
                        *activity_index_ref = activity_index;
                    }

                    if (variant_index_ref != NULL)
                    {
                        *variant_index_ref = variant_index;
                    }

                    found = true;
                }
            }
        }
    }

    return found;
}

bool actor_activity_set(long actor_index, long activity_name, short point_set_index, e_patrol_definition_types patrol_definition_type)
{
    short activity_index = NONE;
    short variant_index = NONE;
    bool result = false;

    if (activity_index_get_by_name(activity_name, &activity_index, &variant_index))
    {
        result = actor_activity_set(
            actor_index,
            activity_index,
            variant_index,
            point_set_index,
            patrol_definition_type);
    }

    return result;
}

bool actor_activity_set(long actor_index, short activity_index, short variant_index, short point_set_index, e_patrol_definition_types patrol_definition_type)
{
    actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(224, actor->meta.unit_index != NONE);

    if (actor_stimulus_test(actor_index, _stimulus_activity))
    {
        generate_event(_event_warning, "design:ai: actor already running an activity");
    }
    else
    {
        if (activity_index > _activity_none && activity_index < k_activity_count)
        {
            if (g_activity_info[activity_index].type == _activity_type_posture)
            {
                if (g_variant_counts[activity_index] > 0)
                {
                    if (!VALID_INDEX(variant_index, g_variant_counts[activity_index]))
                    {
                        variant_index = 0;
                    }

                    result = true;
                }
            }
            else
            {
                variant_index = NONE;
                result = true;
            }
        }

        if (result)
        {
            actor->activity.activity_index = activity_index;
            actor->activity.variant_index = variant_index;
            actor->activity.point_set_index = point_set_index;
            actor->activity.patrol_definition_type = patrol_definition_type;

            c_stimulus_payload payload;
            payload.set(_stimulus_activity, _desire_important);
            stimulus_register_on_actor(&payload, actor_index);
        }
    }

    return result;
}

void actor_activity_reset(long actor_index)
{
    actor_datum * actor = DATUM_GET(actor_data, actor_datum, actor_index);

    actor->activity.activity_index = NONE;
    actor->activity.variant_index = NONE;
    actor->activity.point_set_index = NONE;

    if (actor->activity.stimulus_ref != NONE)
    {
        stimulus_ref_remove(actor->activity.stimulus_ref);
        actor->activity.stimulus_ref = NONE;
    }
}

s_tag_block const * actor_get_patrol_block(long actor_index, short * mode_ref)
{
    actor_datum const * actor = DATUM_GET(actor_data, actor_datum, actor_index);
    s_tag_block const * result = NULL;

    assert_tag_debug_untracked_jul_11_2011(296, actor->meta.unit_index != NONE);

    if (mode_ref != NULL)
    {
        *mode_ref = NONE;
    }

    if (actor->activity.activity_index > _activity_none && actor->activity.point_set_index != NONE)
    {
        if (actor->meta.squad_index != NONE)
        {
            s_squad_definition const * squad = static_cast<s_squad_definition const *>(
                tag_block_get_element_with_size(
                    &global_scenario_get()->squads,
                    DATUM_INDEX_TO_ABSOLUTE_INDEX(actor->meta.squad_index),
                    sizeof(s_squad_definition)));

            switch (actor->activity.patrol_definition_type)
            {
            case _patrol_definition_fire_team:
                if (VALID_INDEX(actor->meta.fire_team_index, squad->fire_teams.count))
                {
                    s_fire_team_definition * fire_team = static_cast<s_fire_team_definition *>(
                        tag_block_get_element_with_size(
                            &squad->fire_teams,
                            actor->meta.fire_team_index,
                            sizeof(s_fire_team_definition)));

                    result = &fire_team->patrol_points;

                    if (mode_ref != NULL)
                    {
                        *mode_ref = fire_team->patrol_mode;
                    }
                }
                break;

            case _patrol_definition_cell:
                if (VALID_INDEX(actor->meta.cell_index, squad->get_cell_count()))
                {
                    s_cell_definition * cell = squad->get_cell(actor->meta.cell_index);

                    result = &cell->patrol_points;

                    if (mode_ref != NULL)
                    {
                        *mode_ref = cell->patrol_mode;
                    }
                }
                break;

            case _patrol_definition_spawn_point:
                if (VALID_INDEX(actor->meta.spawn_point_index, squad->spawn_points.count))
                {
                    s_spawn_point_definition * spawn_point = static_cast<s_spawn_point_definition *>(
                        tag_block_get_element_with_size(
                            &squad->spawn_points,
                            actor->meta.spawn_point_index,
                            sizeof(s_spawn_point_definition)));

                    result = &spawn_point->patrol_points;

                    if (mode_ref != NULL)
                    {
                        *mode_ref = spawn_point->patrol_mode;
                    }
                }
                break;
            }
        }
    }

    return result;
}

void activity_handle_spawn_point_change(short squad_index, short spawn_point_index)
{
    actor_datum const * actor;
    s_squad_definition const * squad_def = static_cast<s_squad_definition const *>(
        tag_block_get_element_with_size(
            &global_scenario_get()->squads,
            DATUM_INDEX_TO_ABSOLUTE_INDEX(squad_index),
            sizeof(s_squad_definition)));

    s_spawn_point_definition * spawn_point = static_cast<s_spawn_point_definition *>(
        tag_block_get_element_with_size(
            &squad_def->spawn_points,
            spawn_point_index,
            sizeof(s_spawn_point_definition)));

    squad_actor_iterator iterator;
    squad_actor_iterator_new(&iterator, squad_index, true);

    while ((actor = squad_actor_iterator_next(&iterator)) != NULL)
    {
        if (actor->meta.spawn_point_index == spawn_point_index)
        {
            if (actor->meta.unit_index != NONE
                && actor_executing(iterator.current_actor_index, _activity_behavior)
                && static_cast<s_object_data const *>(object_get_and_verify_type(actor->meta.unit_index, static_cast<unsigned long>(-1)))->parent_object_index == NONE)
            {
                short variant_index = NONE;
                short activity_index = NONE;
                long activity_name = 0;
                short pointset_index = NONE;
                e_patrol_definition_types patrol_source_type = static_cast<e_patrol_definition_types>(NONE);
                s_cell_definition * cell_def = NULL;
                s_fire_team_definition * fireteam_definition = NULL;

                if (actor->meta.cell_index != NONE)
                {
                    cell_def = squad_def->get_cell(actor->meta.cell_index);
                }

                if (actor->meta.fire_team_index != NONE && VALID_INDEX(actor->meta.fire_team_index, squad_def->fire_teams.count))
                {
                    fireteam_definition = static_cast<s_fire_team_definition *>(
                        tag_block_get_element_with_size(
                            &squad_def->fire_teams,
                            actor->meta.fire_team_index,
                            sizeof(s_fire_team_definition)));
                }

                if (spawn_point->activity_name != 0)
                {
                    activity_name = spawn_point->activity_name;
                }
                else if (cell_def != NULL && cell_def->activity_name != 0)
                {
                    activity_name = cell_def->activity_name;
                }
                else if (fireteam_definition != NULL && fireteam_definition->activity_name != 0)
                {
                    activity_name = fireteam_definition->activity_name;
                }

                if (spawn_point->point_set_index != NONE)
                {
                    pointset_index = spawn_point->point_set_index;
                    patrol_source_type = _patrol_definition_spawn_point;
                }
                else if (cell_def != NULL && cell_def->point_set_index != NONE)
                {
                    pointset_index = cell_def->point_set_index;
                    patrol_source_type = _patrol_definition_cell;
                }
                else if (fireteam_definition != NULL && fireteam_definition->point_set_index != NONE)
                {
                    pointset_index = fireteam_definition->point_set_index;
                    patrol_source_type = _patrol_definition_fire_team;
                }

                if (activity_name != 0 && activity_index_get_by_name(activity_name, &activity_index, &variant_index))
                {
                    if (g_activity_info[activity_index].type == _activity_type_posture || activity_index == _activity_sleep)
                    {
                        if (actor->activity.activity_index != activity_index || actor->activity.variant_index != variant_index)
                        {
                            real_point3d position;
                            ai_point_get_position(&spawn_point->position, &position);

                            vector3d facing;
                            vector3d_from_euler_angles2d(&facing, &spawn_point->facing_angles);
                            facing.k = 0.0f;

                            if (normalize3d(&facing) > 0.0f)
                            {
                                object_set_position(
                                    actor->meta.unit_index,
                                    &position,
                                    &facing,
                                    global_up3d,
                                    NULL);
                            }

                            if (actor_activity_set(
                                iterator.current_actor_index,
                                activity_index,
                                variant_index,
                                pointset_index,
                                patrol_source_type))
                            {
                                bool set_posture = false;

                                if (actor_executing(iterator.current_actor_index, _posture_behavior)
                                    && g_activity_info[actor->activity.activity_index].type == _activity_type_posture
                                    && VALID_INDEX(actor->activity.activity_index, NUMBEROF(g_activity_posture_variants))
                                    && VALID_INDEX(actor->activity.variant_index, NUMBEROF(g_activity_posture_variants[actor->activity.activity_index])))
                                {
                                    e_ai_posture posture = g_activity_posture_variants[actor->activity.activity_index][actor->activity.variant_index];
                                    s_posture_info const * info = posture_info_get(posture);

                                    if (info != NULL)
                                    {
                                        action_request request;
                                        request.type = _action_posture;
                                        request.posture.point_and_alignment_valid = false;
                                        request.posture.mode_name = info->posture_name;
                                        request.posture.immediate = true;
                                        request.posture.use_posture_physics = info->use_posture_physics;

                                        set_posture = action_submit(actor->meta.unit_index, &request);
                                    }
                                }

                                if (!set_posture)
                                {
                                    short layer_index = actor_executing_layer(iterator.current_actor_index, _activity_behavior);

                                    if (layer_index != NONE)
                                    {
                                        c_behavior_state reset_data;
                                        memset(&reset_data, 0, sizeof(reset_data));
                                        behavior_change(iterator.current_actor_index, layer_index, _activity_behavior, &reset_data);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            return;
        }
    }
}

/* ---------- private code */
