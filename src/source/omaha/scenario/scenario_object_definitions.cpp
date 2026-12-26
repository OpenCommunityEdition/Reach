#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_object_definitions.cpp"

/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\scenario\scenario.h"
#include "omaha\objects\object_placement.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_scenery.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_editing.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha/memory/wrapped_arrays.h"
#undef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

/* ---------- external definitions */

extern s_string_list_definition light_type_enum_definition;
extern s_string_list_definition teleporter_passability_flags;
extern s_tag_block_definition scenario_object_names_block;
extern s_tag_block_definition scenario_structure_bsp_reference_block;
extern s_tag_block_definition dont_use_me_scenario_environment_object_block;
extern s_block_index_custom_search_definition g_null_custom_search_block_reference;
extern s_tag_struct_definition sound_distance_parameters_struct;
extern s_tag_block_definition g_scenario_editor_folder_block;
extern s_string_list_definition global_multiplayer_team_designator_enum_definition;
extern s_tag_block_definition squads_block;

/* ---------- translators */

void fix_old_object_identifier(e_object_type object_type, s_scenario_object_datum * new_object)
{
    assert_tag_debug_untracked_jul_11_2011(67, new_object);

    long id = new_object->object_id.get_unique_id_direct();
    short bsp_index = new_object->object_id.get_origin_bsp();
    if (id != NONE && bsp_index != NONE)
    {
        new_object->object_id.create_from_structure(object_type, bsp_index, id);
    }
    else
    {
        new_object->object_id.create_from_legacy_scenario(object_type, NONE);
    }
}

template<long k_type, typename t_old, typename t_new, long k_old_version, long k_new_version, long k_version_count>
bool c_tag_field_set_translator<k_type, t_old, t_new, k_old_version, k_new_version, k_version_count>::load_old_type(
    unsigned long version,
    s_tag_field const * old_fields, long old_count, long old_size, void * old_data,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_data)
{
    assert_tag_debug_untracked_jul_11_2011(131, old_count==new_count);
    assert_tag_debug_untracked_jul_11_2011(132, old_count==1);

    if (version != k_old_version)
    {
        halt_tag_debug_untracked_jul_11_2011(137, "halt()");
        return false;
    }

    if (old_size != sizeof(t_old))
    {
        halt_tag_debug_untracked_jul_11_2011(144, "halt()");
        return false;
    }

    if (new_size != sizeof(t_new))
    {
        halt_tag_debug_untracked_jul_11_2011(151, "halt()");
        return false;
    }

    return translate_old_to_new_type(static_cast<t_old *>(old_data), static_cast<t_new *>(new_data));
}

template<long k_type, typename t_old, typename t_new, long k_old_version, long k_new_version, long k_version_count>
bool c_tag_field_set_translator<k_type, t_old, t_new, k_old_version, k_new_version, k_version_count>::load_object_with_old_id_type(
    unsigned long version,
    s_tag_field const * old_fields,
    long old_count,
    long old_size,
    void * old_data,
    s_tag_field const * new_fields,
    long new_count,
    long new_size,
    void * new_data)
{
    assert_tag_debug_untracked_jul_11_2011(163, old_count==new_count);
    assert_tag_debug_untracked_jul_11_2011(164, old_count==1);

    if (version != k_new_version)
    {
        halt_tag_debug_untracked_jul_11_2011(169, "halt()");
        return false;
    }

    if (old_size != sizeof(t_old))
    {
        halt_tag_debug_untracked_jul_11_2011(175, "halt()");
        return false;
    }

    if (new_size != sizeof(t_new))
    {
        halt_tag_debug_untracked_jul_11_2011(182, "halt()");
        return false;
    }

    t_old * input = static_cast<t_old *>(old_data);
    t_new * destination = static_cast<t_new *>(new_data);
    fix_old_object_identifier((e_object_type)k_type, &input->object);
    return translate_old_to_new_type(input, destination);
}

template<long k_type, typename t_old, typename t_new, long k_old_version, long k_new_version, long k_version_count>
bool c_tag_field_set_translator<k_type, t_old, t_new, k_old_version, k_new_version, k_version_count>::translate_old_to_new_type(
    t_old * old_object,
    t_new * new_object)
{
    // The same-type retail translators copy from the second argument into the first.
    memcpy(old_object, new_object, sizeof(t_old));
    return true;
}

bool translate_scenario_object_datum_v1_v2(
    unsigned long old_version,
    s_tag_field const * old_fields,
    long old_field_count,
    long old_size,
    void * old_data,
    s_tag_field const * new_fields,
    long new_field_count,
    long new_size,
    void * new_data)
{
    halt_tag_debug_untracked_jul_11_2011(450, "I fucked over this function. -Bob");

    if (old_version != 0 || old_size != sizeof(s_scenario_object_datum) || new_size != sizeof(s_scenario_object_datum))
    {
        halt_tag_debug_untracked_jul_11_2011(456, "halt()");
        return false;
    }

    memcpy(new_data, old_data, new_size);
    static_cast<s_scenario_object_datum *>(new_data)->editor_folder_index = NONE;
    return true;
}

bool scenario_object_datum_postprocess(long tag_index, void * data, bool for_runtime)
{
    if (!for_runtime)
    {
        s_scenario_object_datum * object = static_cast<s_scenario_object_datum *>(data);
        if (object->node_orientations.count && !object->placement_flags.test(_scenario_object_placement_keep_node_orientations_bit))
        {
            tag_block_resize(&object->node_orientations, 0);
        }

        object->bsp_attachment_flags.clear();
    }
    return true;
}

bool translate_scenario_scenery_v3_v4(
    unsigned long version,
    s_tag_field const * old_fields, long old_count, long old_size, void * old_data,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_data)
{
    if (version != 3 || old_size != sizeof(s_scenario_scenery_v3))
    {
        assert_tag_debug_untracked_jul_11_2011(853, 0);
        return false;
    }

    s_scenario_scenery_v3 * source = static_cast<s_scenario_scenery_v3 *>(old_data);
    s_scenario_scenery * destination = static_cast<s_scenario_scenery *>(new_data);
    memcpy(destination, source, sizeof(s_scenario_object_with_permutation));
    destination->lightmapping_policy = source->scenery.lightmapping_policy;
    destination->pathfinding_policy = source->scenery.pathfinding_policy;
    tag_block_resize(&destination->pathfinding_references, 0);
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_machine, s_scenario_machine_v2, s_scenario_machine, 0, 1, 3>::translate_old_to_new_type(
    s_scenario_machine_v2 * old_object, s_scenario_machine * new_object)
{
    // Retail copies the 120-byte device prefix, reading four bytes past the 116-byte v2 record.
    memcpy(new_object, old_object, sizeof(s_scenario_device));
    new_object->machine_flags = old_object->machine.flags;
    if (tag_block_resize(&new_object->pathfinding_references, 1))
    {
        pathfinding_object_index_list * reference = static_cast<pathfinding_object_index_list *>(
            tag_block_get_element_with_size(&new_object->pathfinding_references, 0, sizeof(pathfinding_object_index_list)));
        reference->bsp_index = 0;
        reference->pathfinding_object_index = old_object->machine.pathfinding_object_reference;
    }
    return true;
}

bool translate_machines_v2_v3(
    unsigned long version,
    s_tag_field const * old_fields, long old_count, long old_size, void * old_data,
    s_tag_field const * new_fields, long new_count, long new_size, void * new_data)
{
    if (version != 2 || old_size != sizeof(s_scenario_machine_v2))
    {
        assert_tag_debug_untracked_jul_11_2011(1540, 0);
        return false;
    }

    s_scenario_machine_v2 * input = static_cast<s_scenario_machine_v2 *>(old_data);
    s_scenario_machine * destination = static_cast<s_scenario_machine *>(new_data);
    return c_tag_field_set_translator<_object_type_machine, s_scenario_machine_v2, s_scenario_machine, 0, 1, 3>::translate_old_to_new_type(input, destination);
}

template<>
bool c_tag_field_set_translator<_object_type_scenery, s_scenario_scenery_v3, s_scenario_scenery, 1, 2, 4>::translate_old_to_new_type(
    s_scenario_scenery_v3 * old_object, s_scenario_scenery * new_object)
{
    memcpy(new_object, old_object, sizeof(s_scenario_object_with_permutation));
    long id = new_object->object.object_id.get_unique_id_direct();
    short bsp_index = new_object->object.object_id.get_origin_bsp();
    new_object->pathfinding_policy = old_object->scenery.pathfinding_policy;
    tag_block_resize(&new_object->pathfinding_references, 0);

    if (id != NONE && bsp_index != NONE)
    {
        new_object->object.object_id.create_from_structure(_object_type_scenery, bsp_index, id);
    }
    else
    {
        new_object->object.object_id.create_from_legacy_scenario(_object_type_scenery, NONE);
    }

    switch (old_object->scenery.lightmapping_policy)
    {
    case 0:
        new_object->lightmapping_policy = 1;
        break;
    case 1:
    case 2:
    case 3:
        new_object->lightmapping_policy = 2;
        break;
    }
    return true;
}

template<long k_type, typename t_old, typename t_new>
void scenario_object_copy(t_new * new_object, t_old * old_object)
{
    new_object->palette_index = old_object->palette_index;
    new_object->name_index = old_object->name_index;
    new_object->object.placement_flags.set_unsafe(old_object->placement_flags);
    new_object->object.position = old_object->position;
    new_object->object.rotation = old_object->rotation;
    new_object->object.manual_bsp_flags = 0;

    if (k_type != -1)
        new_object->object.object_id.create_from_legacy_scenario(static_cast<e_object_type>(k_type), old_object->environment_object_reference);
}

template<long k_type, typename t_old, typename t_new>
void scenario_object_with_permutation_copy(t_new * new_object, t_old * old_object)
{
    scenario_object_copy<k_type>(new_object, old_object);
    memcpy(new_object->permutation.change_colors, old_object->change_colors, sizeof(old_object->change_colors));
}

template<long k_type, typename t_old, typename t_new>
void scenario_unit_copy(t_new * new_object, t_old * old_object)
{
    scenario_object_with_permutation_copy<k_type>(new_object, old_object);
    new_object->unit.body_vitality = old_object->unit.body_vitality;
    new_object->unit.flags = old_object->unit.flags;
}

template<long k_type, typename t_old, typename t_new>
void scenario_device_copy(t_new * new_object, t_old * old_object)
{
    scenario_object_copy<k_type>(new_object, old_object);
    new_object->device.power_group_index = old_object->device.power_group_index;
    new_object->device.position_group_index = old_object->device.position_group_index;
    new_object->device.flags = old_object->device.flags;
}

template<>
bool c_tag_field_set_translator<_object_type_scenery, s_old_scenario_scenery_datum, s_scenario_scenery, 0, 2, 4>::translate_old_to_new_type(
    s_old_scenario_scenery_datum * old_object, s_scenario_scenery * new_object)
{
    scenario_object_with_permutation_copy<_object_type_scenery>(new_object, old_object);
    new_object->pathfinding_policy = old_object->pathfinding_policy;
    switch (old_object->lightmapping_policy)
    {
    case 0:
        new_object->lightmapping_policy = 1;
        break;
    case 1:
    case 2:
    case 3:
        new_object->lightmapping_policy = 2;
        break;
    }
    tag_block_resize(&new_object->pathfinding_references, 0);
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_equipment, s_old_scenario_equipment_datum, s_scenario_equipment, 0, 1, 2>::translate_old_to_new_type(
    s_old_scenario_equipment_datum * old_object, s_scenario_equipment * new_object)
{
    scenario_object_copy<_object_type_equipment>(new_object, old_object);
    new_object->equipment_flags = old_object->equipment_flags;
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_weapon, s_old_scenario_weapon_datum, s_scenario_weapon, 0, 1, 2>::translate_old_to_new_type(
    s_old_scenario_weapon_datum * old_object, s_scenario_weapon * new_object)
{
    scenario_object_with_permutation_copy<_object_type_weapon>(new_object, old_object);
    new_object->rounds_loaded = old_object->rounds_loaded;
    new_object->rounds_left = old_object->rounds_left;
    new_object->weapon_flags.set_unsafe(old_object->weapon_flags);
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_biped, s_old_scenario_biped_datum, s_scenario_biped, 0, 1, 2>::translate_old_to_new_type(
    s_old_scenario_biped_datum * old_object, s_scenario_biped * new_object)
{
    scenario_unit_copy<_object_type_biped>(new_object, old_object);
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_vehicle, s_old_scenario_vehicle_datum, s_scenario_vehicle, 0, 1, 2>::translate_old_to_new_type(
    s_old_scenario_vehicle_datum * old_object, s_scenario_vehicle * new_object)
{
    scenario_unit_copy<_object_type_vehicle>(new_object, old_object);
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_machine, s_old_scenario_machine_datum, s_scenario_machine, 0, 1, 3>::translate_old_to_new_type(
    s_old_scenario_machine_datum * old_object, s_scenario_machine * new_object)
{
    scenario_device_copy<_object_type_machine>(new_object, old_object);
    new_object->machine_flags = old_object->machine_flags;
    if (tag_block_resize(&new_object->pathfinding_references, 1))
    {
        pathfinding_object_index_list * reference = static_cast<pathfinding_object_index_list *>(
            tag_block_get_element_with_size(&new_object->pathfinding_references, 0, sizeof(pathfinding_object_index_list)));
        reference->bsp_index = 0;
        reference->pathfinding_object_index = -1;
    }
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_control, s_old_scenario_control_datum, s_scenario_control, 0, 1, 2>::translate_old_to_new_type(
    s_old_scenario_control_datum * old_object, s_scenario_control * new_object)
{
    scenario_device_copy<_object_type_control>(new_object, old_object);
    new_object->control_flags = old_object->control_flags;
    new_object->control_value = old_object->control_value;
    return true;
}

template<>
bool c_tag_field_set_translator<_object_type_sound_scenery, s_old_scenario_sound_scenery_datum, s_scenario_sound_scenery, 0, 1, 2>::translate_old_to_new_type(
    s_old_scenario_sound_scenery_datum * old_object, s_scenario_sound_scenery * new_object)
{
    scenario_object_copy<_object_type_sound_scenery>(new_object, old_object);
    return true;
}

template<>
bool c_tag_field_set_translator<-1, s_old_scenario_light, s_scenario_light, 0, 1, 2>::translate_old_to_new_type(
    s_old_scenario_light * old_object, s_scenario_light * new_object)
{
    scenario_object_copy<-1>(new_object, old_object);
    new_object->device.flags = 0;
    new_object->device.position_group_index = -1;
    new_object->device.power_group_index = -1;
    new_object->light.type = old_object->type;
    new_object->light.flags = old_object->flags;
    new_object->light.lightmap_type = old_object->lightmap_type;
    new_object->light.lightmap_flags = old_object->lightmap_flags;
    new_object->light.target_point = old_object->target_point;
    new_object->light.width = old_object->width;
    new_object->light.height_scale = old_object->height_scale;
    new_object->light.field_of_view = old_object->field_of_view;
    new_object->light.falloff_distance = old_object->falloff_distance;
    new_object->light.cutoff_distance = old_object->cutoff_distance;
    return true;
}

s_tag_block * scenario_object_block_get_palette_block(long tag_index, s_tag_block * block)
{
    assert_tag_debug_untracked_jul_11_2011(2008, block);
    assert_tag_debug_untracked_jul_11_2011(2009, tag_index!=NONE);

    s_tag_block * found = 0;
    for (long i = 0; i < NUMBER_OF_OBJECT_TYPES; ++i)
    {
        object_type_definition * type = object_type_definition_get(static_cast<e_object_type>(i));
        if (type->scenario_block == block->definition)
        {
            scenario * scenario = static_cast<struct scenario *>(tag_get('scnr', tag_index));
            found = scenario_get_object_type_scenario_palette(scenario, static_cast<e_object_type>(i));
        }
    }

    return found;
}

char *scenario_object_format_proc(long tag_index, __int64 locator, s_tag_block *block, long element_index, char *buffer, long buffer_size)
{
    s_scenario_object const *current = static_cast<s_scenario_object const *>(tag_block_get_element(block, element_index));
    char const *text = NULL;
    if (current->name_index != NONE && tag_get_group_tag(tag_index) == 'scnr')
    {
        scenario const *scenario = static_cast<::scenario const *>(tag_get('scnr', tag_index));
        if (current->name_index < scenario->object_names.count)
        {
            text = string_id_get_string_const(static_cast<scenario_object_name const *>(
                tag_block_get_element_with_size(&scenario->object_names, current->name_index, sizeof(scenario_object_name)))->name);
        }
        else
        {
            text = "<invalid name>";
        }
    }
    else
    {
        text = "";
    }

    csnzprintf(buffer, buffer_size, "%s ", text);

    if (current->palette_index != NONE)
    {
        s_tag_block *target = NULL;
        if (tag_get_group_tag(tag_index) == 'scnr')
        {
            target = scenario_object_block_get_palette_block(tag_index, block);
        }
        else
        {
            c_tag_field_scanner field(block->definition, current);
            field.add_scan_type(_field_short_block_index);
            field.add_scan_type(_field_custom_short_block_index);
            field.add_scan_type(_field_long_block_index);
            field.add_scan_type(_field_custom_long_block_index);
            while (field.next())
            {
                if (field.address() == &current->palette_index)
                    break;
            }
            if (field.address() == &current->palette_index)
            {
                target = tag_block_index_resolve_slow(tag_index, field.field(), current, &current);
            }
        }

        if (target)
        {
            if (current->palette_index < target->count)
            {
                scenario_object_palette_entry const *entry = static_cast<scenario_object_palette_entry const *>(
                    tag_block_get_element_with_size(target, current->palette_index, sizeof(scenario_object_palette_entry)));
                text = strrchr(entry->definition.name, '\\');
                if (text)
                    ++text;
                else
                    text = entry->definition.name;
            }
            else
            {
                text = "BAD";
            }
        }
        else
        {
            text = "<unknown>";
        }
    }
    else
    {
        text = "NONE";
    }

    csstrnzcat(buffer, text, buffer_size);
    return buffer;
}

/* ---------- tag definitions */

static char const * object_location_placement_flags_strings[] =
{
    "not automatically",
    "unused0",
    "unused1",
    "unused2",
    "lock type to env. object",
    "lock transform to env. object",
    "never placed",
    "lock name to env. object",
    "create at rest",
    "store orientations",
    "pvs bound",
    "startup",
};

static s_string_list_definition object_location_placement_flags =
{
    "object_location_placement_flags", NUMBEROF(object_location_placement_flags_strings), object_location_placement_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 254 },
};

static char const * object_transform_flags_strings[] =
{
    "mirrored",
};

static s_string_list_definition object_transform_flags =
{
    "object_transform_flags", NUMBEROF(object_transform_flags_strings), object_transform_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 270 },
};

static char const * scenario_object_active_change_color_flags_strings[] =
{
    "primary",
    "secondary",
    "tertiary",
    "quaternary",
};

static s_string_list_definition scenario_object_active_change_color_flags =
{
    "scenario_object_active_change_color_flags", NUMBEROF(scenario_object_active_change_color_flags_strings), scenario_object_active_change_color_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 275 },
};

char const * object_type_enum_definition_strings[] =
{
    "biped",
    "vehicle",
    "weapon",
    "equipment",
    "terminal",
    "projectile",
    "scenery",
    "machine",
    "control",
    "sound_scenery",
    "crate",
    "creature",
    "giant",
    "effect_scenery",
};

s_string_list_definition object_type_enum_definition =
{
    "object_type_enum_definition", NUMBEROF(object_type_enum_definition_strings), object_type_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 312 },
};

static char const * object_source_enum_definition_strings[] =
{
    "structure",
    "editor",
    "dynamic",
    "legacy",
    "sky",
    "parent",
};

static s_string_list_definition object_source_enum_definition =
{
    "object_source_enum_definition", NUMBEROF(object_source_enum_definition_strings), object_source_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 330 },
};

static char const * scenario_object_bsp_placement_policy_definition_strings[] =
{
    "default",
    "always placed",
    "manual bsp placement",
};

static s_string_list_definition scenario_object_bsp_placement_policy_definition =
{
    "scenario_object_bsp_placement_policy_definition", NUMBEROF(scenario_object_bsp_placement_policy_definition_strings), scenario_object_bsp_placement_policy_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 340 },
};

static char const * game_engine_symmetry_placement_flags_strings[] =
{
    "ignore",
    "symmetric",
    "asymmetric",
};

static s_string_list_definition game_engine_symmetry_placement_flags =
{
    "game_engine_symmetry_placement_flags", NUMBEROF(game_engine_symmetry_placement_flags_strings), game_engine_symmetry_placement_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 515 },
};

char const * global_game_engine_type_flags_strings[] =
{
    "none",
    "sandbox",
    "megalogamengine",
    "campaign",
    "survival",
};

s_string_list_definition global_game_engine_type_flags =
{
    "global_game_engine_type_flags", NUMBEROF(global_game_engine_type_flags_strings), global_game_engine_type_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 524 },
};

static char const * multiplayer_object_remapping_policy_strings[] =
{
    "normal-default",
    "do not replace",
    "only replace",
};

static s_string_list_definition multiplayer_object_remapping_policy =
{
    "multiplayer_object_remapping_policy", NUMBEROF(multiplayer_object_remapping_policy_strings), multiplayer_object_remapping_policy_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 533 },
};

static char const * multiplayer_goal_area_boundary_shape_enum_strings[] =
{
    "unused",
    "sphere",
    "cylinder",
    "box",
};

static s_string_list_definition multiplayer_goal_area_boundary_shape_enum =
{
    "multiplayer_goal_area_boundary_shape_enum", NUMBEROF(multiplayer_goal_area_boundary_shape_enum_strings), multiplayer_goal_area_boundary_shape_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 542 },
};

static char const * multiplayer_teleporter_channel_strings[] =
{
    "alpha",
    "bravo",
    "charlie",
    "delta",
    "echo",
    "foxtrot",
    "golf",
    "hotel",
    "india",
    "juliet",
    "kilo",
    "lima",
    "mike",
    "november",
    "oscar",
    "papa",
    "quebec",
    "romeo",
    "sierra",
    "tango",
    "uniform",
    "victor",
    "whiskey",
    "xray",
    "yankee",
    "zulu",
};

static s_string_list_definition multiplayer_teleporter_channel =
{
    "multiplayer_teleporter_channel", NUMBEROF(multiplayer_teleporter_channel_strings), multiplayer_teleporter_channel_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 544 },
};

static char const * multiplayer_object_placement_spawn_flags_strings[] =
{
    "unique spawn",
    "not initially placed",
    "hide unless megalo required",
    "is shortcut object",
};

static s_string_list_definition multiplayer_object_placement_spawn_flags =
{
    "multiplayer_object_placement_spawn_flags", NUMBEROF(multiplayer_object_placement_spawn_flags_strings), multiplayer_object_placement_spawn_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 591 },
};

static char const * scenery_pathfinding_flags_definition_strings[] =
{
    "DEPRECATED0",
    "DEPRECATED1",
};

static s_string_list_definition scenery_pathfinding_flags_definition =
{
    "scenery_pathfinding_flags_definition", NUMBEROF(scenery_pathfinding_flags_definition_strings), scenery_pathfinding_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 639 },
};

static char const * pathfinding_policy_enum_strings[] =
{
    "Tag Default",
    "Pathfinding DYNAMIC",
    "Pathfinding CUT-OUT",
    "Pathfinding STATIC",
    "Pathfinding NONE",
};

static s_string_list_definition pathfinding_policy_enum =
{
    "pathfinding_policy_enum", NUMBEROF(pathfinding_policy_enum_strings), pathfinding_policy_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 645 },
};

static char const * OLD_scenery_lightmap_policy_enum_strings[] =
{
    "dynamic",
    "per-object (not implemented)",
    "per-vertex",
    "per-pixel",
};

static s_string_list_definition OLD_scenery_lightmap_policy_enum =
{
    "OLD_scenery_lightmap_policy_enum", NUMBEROF(OLD_scenery_lightmap_policy_enum_strings), OLD_scenery_lightmap_policy_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 654 },
};

static char const * scenery_lightmap_policy_enum_strings[] =
{
    "Tag Default",
    "Dynamic",
    "Per-Vertex",
};

static s_string_list_definition scenery_lightmap_policy_enum =
{
    "scenery_lightmap_policy_enum", NUMBEROF(scenery_lightmap_policy_enum_strings), scenery_lightmap_policy_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 662 },
};

static char const * scenario_equipment_flags_definition_strings[] =
{
    "OBSOLETE0",
    "OBSOLETE1",
    "does accelerate (moves due to explosions)",
};

static s_string_list_definition scenario_equipment_flags_definition =
{
    "scenario_equipment_flags_definition", NUMBEROF(scenario_equipment_flags_definition_strings), scenario_equipment_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 952 },
};

static char const * scenario_weapon_datum_flags_strings[] =
{
    "initially at rest (doesn't fall)",
    "obsolete",
    "does accelerate (moves due to explosions)",
};

static s_string_list_definition scenario_weapon_datum_flags =
{
    "scenario_weapon_datum_flags", NUMBEROF(scenario_weapon_datum_flags_strings), scenario_weapon_datum_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1015 },
};

static char const * scenario_unit_datum_flags_strings[] =
{
    "dead",
    "opened",
    "not enterable by player",
};

static s_string_list_definition scenario_unit_datum_flags =
{
    "scenario_unit_datum_flags", NUMBEROF(scenario_unit_datum_flags_strings), scenario_unit_datum_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1098 },
};

char const * requisition_submenu_global_enum_strings[] =
{
    "Weapons",
    "Equipment",
    "Vehicles",
};

s_string_list_definition requisition_submenu_global_enum =
{
    "requisition_submenu_global_enum", NUMBEROF(requisition_submenu_global_enum_strings), requisition_submenu_global_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1240 },
};

static char const * scenario_requisition_palette_presence_strings[] =
{
    "empty palette",
    "full palette",
    "spartan palette",
    "elite palette",
};

static s_string_list_definition scenario_requisition_palette_presence =
{
    "scenario_requisition_palette_presence", NUMBEROF(scenario_requisition_palette_presence_strings), scenario_requisition_palette_presence_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1247 },
};

static char const * device_group_flags_strings[] =
{
    "can change only once",
};

static s_string_list_definition device_group_flags =
{
    "device_group_flags", NUMBEROF(device_group_flags_strings), device_group_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1328 },
};

static char const * scenario_device_flags_strings[] =
{
    "initially open (1.0)",
    "initially off (0.0)",
    "can change only once",
    "position reversed",
    "not usable from any side",
    "closes without power",
};

static s_string_list_definition scenario_device_flags =
{
    "scenario_device_flags", NUMBEROF(scenario_device_flags_strings), scenario_device_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1350 },
};

static char const * scenario_machine_flags_strings[] =
{
    "does not operate automatically",
    "one-sided",
    "never appears locked",
    "opened by melee attack",
    "one-sided for player",
    "does not close automatically",
    "ignores player",
    "ignores ai",
};

static s_string_list_definition scenario_machine_flags =
{
    "scenario_machine_flags", NUMBEROF(scenario_machine_flags_strings), scenario_machine_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1397 },
};

static char const * scenario_machine_pathfinding_policy_enum_strings[] =
{
    "default",
    "discs",
    "sectors",
    "cut-out",
    "none",
};

static s_string_list_definition scenario_machine_pathfinding_policy_enum =
{
    "scenario_machine_pathfinding_policy_enum", NUMBEROF(scenario_machine_pathfinding_policy_enum_strings), scenario_machine_pathfinding_policy_enum_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1427 },
};

static char const * scenario_control_flags_strings[] =
{
    "usable from both sides",
};

static s_string_list_definition scenario_control_flags =
{
    "scenario_control_flags", NUMBEROF(scenario_control_flags_strings), scenario_control_flags_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1605 },
};

static char const * scenario_control_character_types_strings[] =
{
    "any",
    "spartan",
    "elite",
};

static s_string_list_definition scenario_control_character_types =
{
    "scenario_control_character_types", NUMBEROF(scenario_control_character_types_strings), scenario_control_character_types_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1610 },
};

static char const * sound_volume_type_enumeration_strings[] =
{
    "sphere",
    "vertical cylinder",
    "pill{volume pill}",
};

static s_string_list_definition sound_volume_type_enumeration =
{
    "sound_volume_type_enumeration", NUMBEROF(sound_volume_type_enumeration_strings), sound_volume_type_enumeration_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1692 },
};

char const * scenario_light_flags_definition_strings[] =
{
    "custom geometry",
    "unused",
    "cinematic_only",
};

s_string_list_definition scenario_light_flags_definition =
{
    "scenario_light_flags_definition", NUMBEROF(scenario_light_flags_definition_strings), scenario_light_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1850 },
};

char const * scenario_light_lightmap_flags_definition_strings[] =
{
    "unused",
};

s_string_list_definition scenario_light_lightmap_flags_definition =
{
    "scenario_light_lightmap_flags_definition", NUMBEROF(scenario_light_lightmap_flags_definition_strings), scenario_light_lightmap_flags_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1860 },
};

char const * scenario_light_lightmap_type_enum_definition_strings[] =
{
    "use light tag setting",
    "dynamic only",
    "dynamic with lightmaps",
    "lightmaps only",
};

s_string_list_definition scenario_light_lightmap_type_enum_definition =
{
    "scenario_light_lightmap_type_enum_definition", NUMBEROF(scenario_light_lightmap_type_enum_definition_strings), scenario_light_lightmap_type_enum_definition_strings, NULL, NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1866 },
};

static s_tag_reference_definition scenario_scenery_palette_reference = { 0, 'scen', NULL };

static s_tag_reference_definition scenario_crate_palette_reference = { 0, 'bloc', NULL };

static s_tag_reference_definition scenario_creature_palette_reference = { 0, 'crea', NULL };

static s_tag_reference_definition scenario_equipment_palette_reference = { 0, 'eqip', NULL };

static s_tag_reference_definition scenario_weapon_palette_reference = { 0, 'weap', NULL };

static s_tag_reference_definition scenario_biped_palette_reference = { 0, 'bipd', NULL };

static s_tag_reference_definition scenario_giant_palette_reference = { 0, 'gint', NULL };

static unsigned long const scenario_requisition_palette_reference_groups[] = { 'obje', 'vehi', 'scen', 'mach', 0xffffffff };
static s_tag_reference_definition scenario_requisition_palette_reference = { 0, 0xffffffff, scenario_requisition_palette_reference_groups };

static s_tag_reference_definition scenario_vehicle_palette_reference = { 0, 'vehi', NULL };

static s_tag_reference_definition scenario_machine_palette_reference = { 0, 'mach', NULL };

static s_tag_reference_definition scenario_terminal_palette_reference = { 0, 'term', NULL };

static s_tag_reference_definition scenario_control_palette_reference = { 0, 'ctrl', NULL };

static s_tag_reference_definition scenario_sound_scenery_palette_reference = { 0, 'ssce', NULL };

static s_tag_reference_definition scenario_effect_scenery_palette_reference = { 0, 'efsc', NULL };

static s_tag_reference_definition scenario_light_palette_reference = { 0, 'ligh', NULL };

static s_tag_struct_legacy_vtable pathfinding_object_index_list_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition pathfinding_object_index_list_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim pathfinding_object_index_list_block_struct_definition_vtable_shim(&pathfinding_object_index_list_block_struct_definition_legacy_vtable, &pathfinding_object_index_list_block_struct_definition_manual_fixup);

static s_tag_field pathfinding_object_index_list_block_fields[] =
{
    { _field_short_integer, "bsp index", NULL, NULL },
    { _field_short_integer, "pathfinding object index", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition pathfinding_object_index_list_block_struct_definition =
{
    "pathfinding_object_index_list_block", "pathfinding_object_index_list_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 243,
    { 0x37c77d68, 0xf2954bad, 0xa5d4509e, 0xbae0f213 },
    pathfinding_object_index_list_block_fields, 4, "sizeof(struct pathfinding_object_index_list)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &pathfinding_object_index_list_block_struct_definition_vtable_shim,
};

static s_tag_block_definition pathfinding_object_index_list_block =
{
    "pathfinding_object_index_list_block", "pathfinding_object_index_list_block", 16, "MAXIMUM_STRUCTURE_BSPS_PER_SCENARIO", &pathfinding_object_index_list_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_object_id_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_object_id_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_id_struct_vtable_shim(&scenario_object_id_struct_legacy_vtable, &scenario_object_id_struct_manual_fixup);

static s_tag_field scenario_object_id_struct_fields[] =
{
    { _field_long_integer, "unique id*", NULL, (void const *)'obj#' },
    { _field_short_block_index, "origin bsp index*", &scenario_structure_bsp_reference_block, (void const *)'obj#' },
    { _field_char_enum, "type*", &object_type_enum_definition, (void const *)'obj#' },
    { _field_char_enum, "source*", &object_source_enum_definition, (void const *)'obj#' },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_object_id_struct =
{
    "scenario_object_id_struct", "scenario_object_id_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 347,
    { 0xa40a1401, 0xde4b45ae, 0xb47f4714, 0x99c39e7b },
    scenario_object_id_struct_fields, 8, "sizeof(c_object_identifier)", 0,
    'obj#', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_object_id_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_object_reference_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_object_reference_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_reference_struct_vtable_shim(&scenario_object_reference_struct_legacy_vtable, &scenario_object_reference_struct_manual_fixup);

static s_tag_field scenario_object_reference_struct_fields[] =
{
    { _field_short_integer, "object index*", NULL, NULL },
    { _field_short_integer, "scenario object index*", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_object_reference_struct =
{
    "scenario_object_reference_struct", "scenario_object_reference_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 356,
    { 0xa40bcd01, 0xde0ab5ae, 0xb12f4714, 0xaac39e7b },
    scenario_object_reference_struct_fields, 4, "sizeof(s_scenario_object_reference)", 0,
    'objr', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_object_reference_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_object_parent_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_object_parent_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_parent_struct_vtable_shim(&scenario_object_parent_struct_legacy_vtable, &scenario_object_parent_struct_manual_fixup);

static s_tag_field scenario_object_parent_struct_fields[] =
{
    { _field_pad, "der", (void const *)2, NULL },
    { _field_short_block_index, "parent object#if an object with this name exists, we attach to it as a child", &scenario_object_names_block, NULL },
    { _field_string_id, "parent marker", NULL, NULL },
    { _field_custom, NULL, NULL, (void const *)'amkr' },
    { _field_string_id, "connection marker", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_object_parent_struct =
{
    "scenario_object_parent_struct", "scenario_object_parent_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 364,
    { 0xc16e1fe3, 0xc0aa4656, 0x95075b5f, 0x41bb4df4 },
    scenario_object_parent_struct_fields, 12, "sizeof(s_scenario_object_parent)", 0,
    'ops#', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_object_parent_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_object_node_orientations_bit_vector_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_object_node_orientations_bit_vector_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_node_orientations_bit_vector_block_struct_definition_vtable_shim(&scenario_object_node_orientations_bit_vector_block_struct_definition_legacy_vtable, &scenario_object_node_orientations_bit_vector_block_struct_definition_manual_fixup);

static s_tag_field scenario_object_node_orientations_bit_vector_block_fields[] =
{
    { _field_char_integer, "data*!", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_object_node_orientations_bit_vector_block_struct_definition =
{
    "scenario_object_node_orientations_bit_vector_block", "scenario_object_node_orientations_bit_vector_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 374,
    { 0xedbaea00, 0x1cbb4aef, 0xcc2d582c, 0x0d39c28a },
    scenario_object_node_orientations_bit_vector_block_fields, 1, "sizeof(byte)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_object_node_orientations_bit_vector_block_struct_definition_vtable_shim,
};

static s_tag_block_definition scenario_object_node_orientations_bit_vector_block =
{
    "scenario_object_node_orientations_bit_vector_block", "scenario_object_node_orientations_bit_vector_block", 64, "2*(((((MAXIMUM_NODES_PER_MODEL)+(k_int32_bits-1))>>k_int32_bits_bits))*sizeof(int32))", &scenario_object_node_orientations_bit_vector_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_object_node_orientations_orientations_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_object_node_orientations_orientations_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_node_orientations_orientations_block_struct_definition_vtable_shim(&scenario_object_node_orientations_orientations_block_struct_definition_legacy_vtable, &scenario_object_node_orientations_orientations_block_struct_definition_manual_fixup);

static s_tag_field scenario_object_node_orientations_orientations_block_fields[] =
{
    { _field_short_integer, "number*!", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_object_node_orientations_orientations_block_struct_definition =
{
    "scenario_object_node_orientations_orientations_block", "scenario_object_node_orientations_orientations_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 380,
    { 0xedaaec00, 0x4cb74aef, 0xbc2f582c, 0x1d39c08a },
    scenario_object_node_orientations_orientations_block_fields, 2, "sizeof(short)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_object_node_orientations_orientations_block_struct_definition_vtable_shim,
};

static s_tag_block_definition scenario_object_node_orientations_orientations_block =
{
    "scenario_object_node_orientations_orientations_block", "scenario_object_node_orientations_orientations_block", 1785, "MAXIMUM_NODES_PER_MODEL*7", &scenario_object_node_orientations_orientations_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_object_node_orientations_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_object_node_orientations_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_node_orientations_block_struct_definition_vtable_shim(&scenario_object_node_orientations_block_struct_definition_legacy_vtable, &scenario_object_node_orientations_block_struct_definition_manual_fixup);

static s_tag_field scenario_object_node_orientations_block_fields[] =
{
    { _field_short_integer, "node count*!", NULL, NULL },
    { _field_pad, "paddington", (void const *)2, NULL },
    { _field_block, "bit vector*!", &scenario_object_node_orientations_bit_vector_block, NULL },
    { _field_block, "orientations*!", &scenario_object_node_orientations_orientations_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_object_node_orientations_block_struct_definition =
{
    "scenario_object_node_orientations_block", "scenario_object_node_orientations_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 386,
    { 0xeda8ec00, 0x4c774aef, 0xb12f582c, 0x1e39c08a },
    scenario_object_node_orientations_block_fields, 28, "sizeof(s_scenario_object_node_orientations)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_object_node_orientations_block_struct_definition_vtable_shim,
};

static s_tag_block_definition scenario_object_node_orientations_block =
{
    "scenario_object_node_orientations_block", "scenario_object_node_orientations_block", 1, "1", &scenario_object_node_orientations_block_struct_definition,
};

s_tag_field g_new_scenario_object_datum_fields[] =
{
    { _field_custom, 0, 0, reinterpret_cast<void const *>('obed') },
    { _field_long_flags, "placement flags", &object_location_placement_flags },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_real, "scale", 0, reinterpret_cast<void const *>('scal') },
    { _field_block, "node orientations!*", &scenario_object_node_orientations_block },
    { _field_word_flags, "transform flags!", &object_transform_flags },
    { _field_word_block_flags, "manual bsp flags*", &scenario_structure_bsp_reference_block, reinterpret_cast<void const *>('mbsp') },
    { _field_string_id, "light airprobe name" },
    { _field_struct, "object id", &scenario_object_id_struct },
    { _field_char_enum, "bsp policy", &scenario_object_bsp_placement_policy_definition, reinterpret_cast<void const *>('enum') },
    { _field_pad, "ZEE", reinterpret_cast<void const *>(1) },
    { _field_short_block_index, "editor folder!", &g_scenario_editor_folder_block, reinterpret_cast<void const *>('ugly') },
    { _field_struct, "parent id", &scenario_object_parent_struct },
    { _field_word_block_flags, "can attach to bsp flags*!", &scenario_structure_bsp_reference_block },
    { _field_pad, "asdf", reinterpret_cast<void const *>(2) },
    { _field_terminator },
};

s_tag_field g_new_scenario_object_datum_fields_v2[] =
{
    { _field_custom, 0, 0, reinterpret_cast<void const *>('obed') },
    { _field_long_flags, "placement flags", &object_location_placement_flags },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_real, "scale", 0, reinterpret_cast<void const *>('scal') },
    { _field_block, "node orientations!*", &scenario_object_node_orientations_block },
    { _field_pad, "ZEE", reinterpret_cast<void const *>(3) },
    { _field_char_enum, "bsp policy", &scenario_object_bsp_placement_policy_definition, reinterpret_cast<void const *>('enum') },
    { _field_word_block_flags, "manual bsp flags*", &scenario_structure_bsp_reference_block, reinterpret_cast<void const *>('mbsp') },
    { _field_word_flags, "transform flags!", &object_transform_flags },
    { _field_string_id, "light airprobe name" },
    { _field_struct, "object id", &scenario_object_id_struct },
    { _field_short_block_index, "editor folder!", &g_scenario_editor_folder_block, reinterpret_cast<void const *>('ugly') },
    { _field_pad, "NCIUNE", reinterpret_cast<void const *>(2) },
    { _field_struct, "parent id", &scenario_object_parent_struct },
    { _field_word_block_flags, "can attach to bsp flags*!", &scenario_structure_bsp_reference_block },
    { _field_pad, "asdf", reinterpret_cast<void const *>(2) },
    { _field_terminator },
};

static s_tag_struct_definition scenario_object_datum_field_set[] =
{
    declare_legacy_field_set(g_new_scenario_object_datum_fields, "g_new_scenario_object_datum_fields", 80, 0, -1,
        translate_scenario_object_datum_v1_v2),
    declare_legacy_field_set(g_new_scenario_object_datum_fields_v2, "g_new_scenario_object_datum_fields_v2", 84, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_object_datum_struct_legacy_vtable = { NULL, scenario_object_datum_postprocess };
static s_tag_struct_manual_fixup_definition scenario_object_datum_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_datum_struct_vtable_shim(&scenario_object_datum_struct_legacy_vtable, &scenario_object_datum_struct_manual_fixup);

static s_tag_struct_definition scenario_object_datum_struct =
{
    "scenario_object_datum_struct",
    "scenario_object_datum_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    491,
    { 0xb2d98dc9, 0xf27a4a22, 0xb6cd6942, 0x27b43f20 },
    scenario_object_datum_field_set[NUMBEROF(scenario_object_datum_field_set) - 1].fields,
    scenario_object_datum_field_set[NUMBEROF(scenario_object_datum_field_set) - 1].struct_size,
    scenario_object_datum_field_set[NUMBEROF(scenario_object_datum_field_set) - 1].size_string,
    scenario_object_datum_field_set[NUMBEROF(scenario_object_datum_field_set) - 1].alignment_bits,
    'sobj',
    -1,
    NULL,
    NUMBEROF(scenario_object_datum_field_set) - 1,
    scenario_object_datum_field_set,
    NUMBEROF(scenario_object_datum_field_set),
    NUMBEROF(scenario_object_datum_field_set) > 1 ? &scenario_object_datum_field_set[NUMBEROF(scenario_object_datum_field_set) - 2] : NULL,
    false,
    &scenario_object_datum_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_object_permutation_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_object_permutation_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_object_permutation_struct_vtable_shim(&scenario_object_permutation_struct_legacy_vtable, &scenario_object_permutation_struct_manual_fixup);

static s_tag_field scenario_object_permutation_struct_fields[] =
{
    { _field_string_id, "variant name", NULL, (void const *)'vari' },
    { _field_byte_flags, "active change colors", &scenario_object_active_change_color_flags, NULL },
    { _field_pad, "SLCJNEROH", (void const *)3, NULL },
    { _field_rgb_color, "primary color", NULL, NULL },
    { _field_rgb_color, "secondary color", NULL, NULL },
    { _field_rgb_color, "tertiary color", NULL, NULL },
    { _field_rgb_color, "quaternary color", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_object_permutation_struct =
{
    "scenario_object_permutation_struct", "scenario_object_permutation_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 497,
    { 0x03bd8f07, 0x22a74669, 0xa02a4c64, 0x096d3305 },
    scenario_object_permutation_struct_fields, 24, "sizeof(s_scenario_object_permutation)", 0,
    'sper', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_object_permutation_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_multiplayer_object_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_multiplayer_object_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_multiplayer_object_struct_vtable_shim(&scenario_multiplayer_object_struct_legacy_vtable, &scenario_multiplayer_object_struct_manual_fixup);

static s_tag_field scenario_multiplayer_object_struct_fields[] =
{
    { _field_explanation, "Multiplayer Data", "object data for multiplayer game use", NULL },
    { _field_string, "megalo label", NULL, NULL },
    { _field_long_enum, "game engine symmetric placement", &game_engine_symmetry_placement_flags, NULL },
    { _field_byte_flags, "game engine flags", &global_game_engine_type_flags, NULL },
    { _field_char_enum, "owner team", &global_multiplayer_team_designator_enum_definition, NULL },
    { _field_pad, "team_blah", (void const *)2, NULL },
    { _field_char_integer, "spawn order:-1 for random", NULL, NULL },
    { _field_char_integer, "quota minimum", NULL, NULL },
    { _field_char_integer, "quota maximum:<=0 for unlimited", NULL, NULL },
    { _field_byte_flags, "spawn flags", &multiplayer_object_placement_spawn_flags, NULL },
    { _field_short_integer, "spawn time:seconds", NULL, NULL },
    { _field_short_integer, "abandonment time:seconds", NULL, NULL },
    { _field_real, "boundary width or radius", NULL, NULL },
    { _field_real, "boundary box length", NULL, NULL },
    { _field_real, "boundary positive height", NULL, NULL },
    { _field_real, "boundary negative height", NULL, NULL },
    { _field_char_enum, "boundary shape", &multiplayer_goal_area_boundary_shape_enum, NULL },
    { _field_char_enum, "remapping policy", &multiplayer_object_remapping_policy, NULL },
    { _field_char_enum, "teleporter channel", &multiplayer_teleporter_channel, NULL },
    { _field_byte_flags, "teleporter passability", &teleporter_passability_flags, NULL },
    { _field_string_id, "location name", NULL, NULL },
    { _field_struct, "map variant parent", &scenario_object_parent_struct, NULL },
    { _field_explanation, "Player Respawn Weight", "This is valid only for objects which are used as player respawn locations", NULL },
    { _field_real, "natural respawn weight", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_multiplayer_object_struct =
{
    "scenario_multiplayer_object_struct", "scenario_multiplayer_object_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 606,
    { 0xd7949b53, 0x207b47b5, 0x99e1eb91, 0x29af1e16 },
    scenario_multiplayer_object_struct_fields, 88, "sizeof(s_scenario_multiplayer_object_properties)", 0,
    'mpob', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_multiplayer_object_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_scenery_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_scenery_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_scenery_palette_block_struct_definition_vtable_shim(&scenario_scenery_palette_block_struct_definition_legacy_vtable, &scenario_scenery_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_scenery_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_scenery_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_scenery_palette_block_struct_definition =
{
    "scenario_scenery_palette_block", "scenario_scenery_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 669,
    { 0x1a68baa7, 0xc1684595, 0xae27ec8d, 0x238efe5d },
    scenario_scenery_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_scenery_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_scenery_palette_block =
{
    "scenario_scenery_palette_block", "scenario_scenery_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_scenery_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_scenery_datum_struct_v2_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_scenery_datum_struct_v2_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_scenery_datum_struct_v2_vtable_shim(&scenario_scenery_datum_struct_v2_legacy_vtable, &scenario_scenery_datum_struct_v2_manual_fixup);

static s_tag_field scenario_scenery_datum_struct_v2_fields[] =
{
    { _field_word_flags, "Pathfinding flags", &scenery_pathfinding_flags_definition, NULL },
    { _field_short_integer, "Pathfinding object index", NULL, NULL },
    { _field_custom_long_block_index, "Runtime scenery object", &g_null_custom_search_block_reference, NULL },
    { _field_enum, "Pathfinding policy", &pathfinding_policy_enum, NULL },
    { _field_enum, "Lightmapping policy", &OLD_scenery_lightmap_policy_enum, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_scenery_datum_struct_v2 =
{
    "scenario_scenery_datum_struct_v2", "scenario_scenery_datum_struct_v2",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 673,
    { 0xab4fc18e, 0x1ad44fc3, 0xbdeb1e33, 0x68820f9e },
    scenario_scenery_datum_struct_v2_fields, 12, "sizeof(s_scenario_scenery_datum_v3)", 0,
    'ssct', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_scenery_datum_struct_v2_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_scenery_datum_struct_v3_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_scenery_datum_struct_v3_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_scenery_datum_struct_v3_vtable_shim(&scenario_scenery_datum_struct_v3_legacy_vtable, &scenario_scenery_datum_struct_v3_manual_fixup);

static s_tag_field scenario_scenery_datum_struct_v3_fields[] =
{
    { _field_word_flags, "Pathfinding flags!", &scenery_pathfinding_flags_definition, NULL },
    { _field_short_integer, "Pathfinding object index", NULL, NULL },
    { _field_pad, "RFJLON", (void const *)4, NULL },
    { _field_custom, NULL, NULL, (void const *)'path' },
    { _field_enum, "Pathfinding policy", &pathfinding_policy_enum, NULL },
    { _field_enum, "Lightmapping policy", &scenery_lightmap_policy_enum, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_scenery_datum_struct_v3 =
{
    "scenario_scenery_datum_struct_v3", "scenario_scenery_datum_struct_v3",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 687,
    { 0xda5a2636, 0xdc6748af, 0xa2ed8b9e, 0x7b08f9c3 },
    scenario_scenery_datum_struct_v3_fields, 12, "sizeof(s_scenario_scenery_datum_v3)", 0,
    'sct2', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_scenery_datum_struct_v3_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_scenery_datum_struct_v4_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_scenery_datum_struct_v4_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_scenery_datum_struct_v4_vtable_shim(&scenario_scenery_datum_struct_v4_legacy_vtable, &scenario_scenery_datum_struct_v4_manual_fixup);

static s_tag_field scenario_scenery_datum_struct_v4_fields[] =
{
    { _field_custom, NULL, NULL, (void const *)'path' },
    { _field_enum, "Pathfinding policy", &pathfinding_policy_enum, NULL },
    { _field_enum, "Lightmapping policy", &scenery_lightmap_policy_enum, NULL },
    { _field_block, "pathfinding references*", &pathfinding_object_index_list_block, NULL },
    { _field_short_integer, "havok mopp index!", NULL, NULL },
    { _field_short_block_index, "ai spawning squad", &squads_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_scenery_datum_struct_v4 =
{
    "scenario_scenery_datum_struct_v4", "scenario_scenery_datum_struct_v4",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 701,
    { 0xecd107bb, 0x32a143b7, 0x934d8dc0, 0x0b606f2d },
    scenario_scenery_datum_struct_v4_fields, 20, "sizeof(s_scenario_scenery_datum)", 0,
    'sct3', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_scenery_datum_struct_v4_vtable_shim,
};

static s_tag_field scenario_scenery_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_scenery_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_pad, "ATYNW", reinterpret_cast<void const *>(16) },
    { _field_pad, "MYPARXQMK", reinterpret_cast<void const *>(16) },
    { _field_word_flags, "Pathfinding flags", &scenery_pathfinding_flags_definition },
    { _field_short_integer, "Pathfinding object index" },
    { _field_long_integer, "Runtime scenery object" },
    { _field_enum, "Pathfinding policy", &pathfinding_policy_enum },
    { _field_enum, "Lightmapping policy", &OLD_scenery_lightmap_policy_enum },
    { _field_terminator },
};

static s_tag_field scenario_scenery_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_scenery_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "scenery data", &scenario_scenery_datum_struct_v2 },
    { _field_terminator },
};

static s_tag_field scenario_scenery_fields_v3[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_scenery_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "scenery data", &scenario_scenery_datum_struct_v3 },
    { _field_terminator },
};

static s_tag_field scenario_scenery_fields_v4[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_scenery_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "scenery data", &scenario_scenery_datum_struct_v4 },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_scenery_field_set[] =
{
    declare_legacy_field_set(scenario_scenery_fields_v1, "scenario_scenery_fields_v1", 84, 0, -1,
        c_tag_field_set_translator<6, s_old_scenario_scenery_datum, s_scenario_scenery, 0, 2, 4>::load_old_type),
    declare_legacy_field_set(scenario_scenery_fields_v2, "scenario_scenery_fields_v2", 124, 0, -1,
        c_tag_field_set_translator<6, s_scenario_scenery_v3, s_scenario_scenery, 1, 2, 4>::load_old_type),
    declare_legacy_field_set(scenario_scenery_fields_v3, "scenario_scenery_fields_v3", 124, 0, -1,
        c_tag_field_set_translator<6, s_scenario_scenery_v3, s_scenario_scenery, 1, 2, 4>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_scenery_fields_v3, "scenario_scenery_fields_v3", 124, 0, -1,
        translate_scenario_scenery_v3_v4),
    declare_legacy_field_set(scenario_scenery_fields_v4, "scenario_scenery_fields_v4", 220, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_scenery_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_scenery_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_scenery_block_struct_definition_vtable_shim(&scenario_scenery_block_struct_definition_legacy_vtable, &scenario_scenery_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_scenery_block_struct_definition =
{
    "scenario_scenery_block",
    "scenario_scenery_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    887,
    { 0x283e4baf, 0x0a4b4423, 0xaffcc242, 0xc3bdcb2d },
    scenario_scenery_field_set[NUMBEROF(scenario_scenery_field_set) - 1].fields,
    scenario_scenery_field_set[NUMBEROF(scenario_scenery_field_set) - 1].struct_size,
    scenario_scenery_field_set[NUMBEROF(scenario_scenery_field_set) - 1].size_string,
    scenario_scenery_field_set[NUMBEROF(scenario_scenery_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_scenery_field_set) - 1,
    scenario_scenery_field_set,
    NUMBEROF(scenario_scenery_field_set),
    NUMBEROF(scenario_scenery_field_set) > 1 ? &scenario_scenery_field_set[NUMBEROF(scenario_scenery_field_set) - 2] : NULL,
    false,
    &scenario_scenery_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_scenery_block =
{
    "scenario_scenery_block", "scenario_scenery_block", 2000, "MAXIMUM_SCENERY_DATUMS_PER_SCENARIO", &scenario_scenery_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_crate_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_crate_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_crate_palette_block_struct_definition_vtable_shim(&scenario_crate_palette_block_struct_definition_legacy_vtable, &scenario_crate_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_crate_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_crate_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_crate_palette_block_struct_definition =
{
    "scenario_crate_palette_block", "scenario_crate_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 890,
    { 0x551e40ab, 0x0e4a4d8d, 0x90123759, 0xfd13fafa },
    scenario_crate_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_crate_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_crate_palette_block =
{
    "scenario_crate_palette_block", "scenario_crate_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_crate_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_crate_datum_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_crate_datum_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_crate_datum_struct_vtable_shim(&scenario_crate_datum_struct_legacy_vtable, &scenario_crate_datum_struct_manual_fixup);

static s_tag_field scenario_crate_datum_struct_fields[] =
{
    { _field_enum, "Pathfinding policy", &pathfinding_policy_enum, NULL },
    { _field_pad, "post-path-policy", (void const *)2, NULL },
    { _field_block, "pathfinding references*", &pathfinding_object_index_list_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_crate_datum_struct =
{
    "scenario_crate_datum_struct", "scenario_crate_datum_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 892,
    { 0x5b721c93, 0xd3e64c22, 0xaa9b2a15, 0x1614421c },
    scenario_crate_datum_struct_fields, 16, "sizeof(s_scenario_crate_datum)", 0,
    'sblk', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_crate_datum_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_crate_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_crate_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_crate_block_struct_definition_vtable_shim(&scenario_crate_block_struct_definition_legacy_vtable, &scenario_crate_block_struct_definition_manual_fixup);

static s_tag_field scenario_crate_block_fields[] =
{
    { _field_custom, NULL, (void const *)-1, (void const *)'filt' },
    { _field_short_block_index, "type", &scenario_crate_palette_block, (void const *)'type' },
    { _field_custom, NULL, (void const *)-2, (void const *)'filt' },
    { _field_short_block_index, "name^", &scenario_object_names_block, (void const *)'name' },
    { _field_struct, "object data", &scenario_object_datum_struct, NULL },
    { _field_struct, "permutation data", &scenario_object_permutation_struct, NULL },
    { _field_struct, "crate data", &scenario_crate_datum_struct, NULL },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_crate_block_struct_definition =
{
    "scenario_crate_block", "scenario_crate_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 911,
    { 0x64c39900, 0x24d642e9, 0xab5396a7, 0x50c5fcde },
    scenario_crate_block_fields, 216, "sizeof(s_scenario_crate)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_crate_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_crate_block =
{
    "scenario_crate_block", "scenario_crate_block", 1536, "MAXIMUM_CRATE_DATUMS_PER_SCENARIO", &scenario_crate_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_creature_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_creature_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_creature_palette_block_struct_definition_vtable_shim(&scenario_creature_palette_block_struct_definition_legacy_vtable, &scenario_creature_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_creature_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_creature_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_creature_palette_block_struct_definition =
{
    "scenario_creature_palette_block", "scenario_creature_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 922,
    { 0x65384a0c, 0x581941a9, 0xb2668441, 0x2732ce0e },
    scenario_creature_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_creature_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_creature_palette_block =
{
    "scenario_creature_palette_block", "scenario_creature_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_creature_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_creature_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_creature_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_creature_block_struct_definition_vtable_shim(&scenario_creature_block_struct_definition_legacy_vtable, &scenario_creature_block_struct_definition_manual_fixup);

static s_tag_field scenario_creature_block_fields[] =
{
    { _field_custom, NULL, (void const *)-1, (void const *)'filt' },
    { _field_short_block_index, "type", &scenario_creature_palette_block, (void const *)'type' },
    { _field_custom, NULL, (void const *)-2, (void const *)'filt' },
    { _field_short_block_index, "name^", &scenario_object_names_block, (void const *)'name' },
    { _field_struct, "object data", &scenario_object_datum_struct, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_creature_block_struct_definition =
{
    "scenario_creature_block", "scenario_creature_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 943,
    { 0x09dfdc77, 0xd7b340dd, 0x98945c37, 0x64786346 },
    scenario_creature_block_fields, 88, "sizeof(s_scenario_creature)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_creature_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_creature_block =
{
    "scenario_creature_block", "scenario_creature_block", 128, "MAXIMUM_CREATURE_DATUMS_PER_SCENARIO", &scenario_creature_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_equipment_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_equipment_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_equipment_palette_block_struct_definition_vtable_shim(&scenario_equipment_palette_block_struct_definition_legacy_vtable, &scenario_equipment_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_equipment_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_equipment_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_equipment_palette_block_struct_definition =
{
    "scenario_equipment_palette_block", "scenario_equipment_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 959,
    { 0xa91733c4, 0x27394add, 0xbdf68c43, 0x9cdcad72 },
    scenario_equipment_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_equipment_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_equipment_palette_block =
{
    "scenario_equipment_palette_block", "scenario_equipment_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_equipment_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_equipment_datum_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_equipment_datum_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_equipment_datum_struct_vtable_shim(&scenario_equipment_datum_struct_legacy_vtable, &scenario_equipment_datum_struct_manual_fixup);

static s_tag_field scenario_equipment_datum_struct_fields[] =
{
    { _field_long_flags, "equipment flags", &scenario_equipment_flags_definition, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_equipment_datum_struct =
{
    "scenario_equipment_datum_struct", "scenario_equipment_datum_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 961,
    { 0x48d20c56, 0x8b844c52, 0xa0da0d7b, 0x0b10f54a },
    scenario_equipment_datum_struct_fields, 4, "sizeof(s_scenario_equipment_datum)", 0,
    'seqt', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_equipment_datum_struct_vtable_shim,
};

static s_tag_field scenario_equipment_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_equipment_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_terminator },
};

static s_tag_field scenario_equipment_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_equipment_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "equipment data", &scenario_equipment_datum_struct },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_equipment_field_set[] =
{
    declare_legacy_field_set(scenario_equipment_fields_v1, "scenario_equipment_fields_v1", 40, 0, -1,
        c_tag_field_set_translator<3, s_old_scenario_equipment_datum, s_scenario_equipment, 0, 1, 2>::load_old_type),
    declare_legacy_field_set(scenario_equipment_fields_v2, "scenario_equipment_fields_v2", 180, 0, -1,
        c_tag_field_set_translator<3, s_scenario_equipment, s_scenario_equipment, 0, 1, 2>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_equipment_fields_v2, "scenario_equipment_fields_v2", 180, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_equipment_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_equipment_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_equipment_block_struct_definition_vtable_shim(&scenario_equipment_block_struct_definition_legacy_vtable, &scenario_equipment_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_equipment_block_struct_definition =
{
    "scenario_equipment_block",
    "scenario_equipment_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1011,
    { 0x1b8d7978, 0x0a1543a4, 0xaa855c05, 0x9df77483 },
    scenario_equipment_field_set[NUMBEROF(scenario_equipment_field_set) - 1].fields,
    scenario_equipment_field_set[NUMBEROF(scenario_equipment_field_set) - 1].struct_size,
    scenario_equipment_field_set[NUMBEROF(scenario_equipment_field_set) - 1].size_string,
    scenario_equipment_field_set[NUMBEROF(scenario_equipment_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_equipment_field_set) - 1,
    scenario_equipment_field_set,
    NUMBEROF(scenario_equipment_field_set),
    NUMBEROF(scenario_equipment_field_set) > 1 ? &scenario_equipment_field_set[NUMBEROF(scenario_equipment_field_set) - 2] : NULL,
    false,
    &scenario_equipment_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_equipment_block =
{
    "scenario_equipment_block", "scenario_equipment_block", 256, "MAXIMUM_EQUIPMENT_DATUMS_PER_SCENARIO", &scenario_equipment_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_weapon_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_weapon_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_weapon_palette_block_struct_definition_vtable_shim(&scenario_weapon_palette_block_struct_definition_legacy_vtable, &scenario_weapon_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_weapon_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_weapon_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_weapon_palette_block_struct_definition =
{
    "scenario_weapon_palette_block", "scenario_weapon_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1022,
    { 0xb129233a, 0xc7914741, 0x9513a80a, 0x3b9c12d1 },
    scenario_weapon_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_weapon_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_weapon_palette_block =
{
    "scenario_weapon_palette_block", "scenario_weapon_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_weapon_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_weapon_datum_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_weapon_datum_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_weapon_datum_struct_vtable_shim(&scenario_weapon_datum_struct_legacy_vtable, &scenario_weapon_datum_struct_manual_fixup);

static s_tag_field scenario_weapon_datum_struct_fields[] =
{
    { _field_short_integer, "rounds left", NULL, NULL },
    { _field_short_integer, "rounds loaded", NULL, NULL },
    { _field_long_flags, "flags", &scenario_weapon_datum_flags, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_weapon_datum_struct =
{
    "scenario_weapon_datum_struct", "scenario_weapon_datum_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1025,
    { 0x95bc43ba, 0xc6ef42c5, 0x95ba7855, 0x50a05b6f },
    scenario_weapon_datum_struct_fields, 8, "sizeof(s_scenario_weapon_datum)", 0,
    'swpt', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_weapon_datum_struct_vtable_shim,
};

static s_tag_field scenario_weapon_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_weapon_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_pad, "ATYNW", reinterpret_cast<void const *>(16) },
    { _field_pad, "MYPARXQMK", reinterpret_cast<void const *>(16) },
    { _field_short_integer, "rounds left" },
    { _field_short_integer, "rounds loaded" },
    { _field_word_flags, "flags", &scenario_weapon_datum_flags },
    { _field_pad, "VKVCBOLK", reinterpret_cast<void const *>(2) },
    { _field_pad, "QEKXV", reinterpret_cast<void const *>(12) },
    { _field_terminator },
};

static s_tag_field scenario_weapon_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_weapon_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "weapon data", &scenario_weapon_datum_struct },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_weapon_field_set[] =
{
    declare_legacy_field_set(scenario_weapon_fields_v1, "scenario_weapon_fields_v1", 92, 0, -1,
        c_tag_field_set_translator<2, s_old_scenario_weapon_datum, s_scenario_weapon, 0, 1, 2>::load_old_type),
    declare_legacy_field_set(scenario_weapon_fields_v2, "scenario_weapon_fields_v2", 208, 0, -1,
        c_tag_field_set_translator<2, s_scenario_weapon, s_scenario_weapon, 0, 1, 2>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_weapon_fields_v2, "scenario_weapon_fields_v2", 208, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_weapon_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_weapon_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_weapon_block_struct_definition_vtable_shim(&scenario_weapon_block_struct_definition_legacy_vtable, &scenario_weapon_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_weapon_block_struct_definition =
{
    "scenario_weapon_block",
    "scenario_weapon_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1094,
    { 0x687a60ca, 0x9bb94de2, 0xb92f066b, 0x24108bc6 },
    scenario_weapon_field_set[NUMBEROF(scenario_weapon_field_set) - 1].fields,
    scenario_weapon_field_set[NUMBEROF(scenario_weapon_field_set) - 1].struct_size,
    scenario_weapon_field_set[NUMBEROF(scenario_weapon_field_set) - 1].size_string,
    scenario_weapon_field_set[NUMBEROF(scenario_weapon_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_weapon_field_set) - 1,
    scenario_weapon_field_set,
    NUMBEROF(scenario_weapon_field_set),
    NUMBEROF(scenario_weapon_field_set) > 1 ? &scenario_weapon_field_set[NUMBEROF(scenario_weapon_field_set) - 2] : NULL,
    false,
    &scenario_weapon_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_weapon_block =
{
    "scenario_weapon_block", "scenario_weapon_block", 128, "MAXIMUM_WEAPON_DATUMS_PER_SCENARIO", &scenario_weapon_block_struct_definition,
};

static s_tag_struct_legacy_vtable old_scenario_unit_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition old_scenario_unit_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim old_scenario_unit_struct_vtable_shim(&old_scenario_unit_struct_legacy_vtable, &old_scenario_unit_struct_manual_fixup);

static s_tag_field old_scenario_unit_struct_fields[] =
{
    { _field_real, "body vitality:[0,1]", NULL, NULL },
    { _field_long_flags, "flags", &scenario_unit_datum_flags, NULL },
    { _field_pad, "BHETPV", (void const *)8, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition old_scenario_unit_struct =
{
    "old_scenario_unit_struct", "old_scenario_unit_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1105,
    { 0x484e1fee, 0xef0e4197, 0xa3579b7e, 0xa6b5c5ec },
    old_scenario_unit_struct_fields, 16, "sizeof(struct s_old_scenario_unit_datum)", 0,
    'sust', -1, NULL, 0, NULL, 0, NULL, false,
    &old_scenario_unit_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_unit_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_unit_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_unit_struct_vtable_shim(&scenario_unit_struct_legacy_vtable, &scenario_unit_struct_manual_fixup);

static s_tag_field scenario_unit_struct_fields[] =
{
    { _field_real, "body vitality:[0,1]", NULL, NULL },
    { _field_long_flags, "flags", &scenario_unit_datum_flags, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_unit_struct =
{
    "scenario_unit_struct", "scenario_unit_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1116,
    { 0xf7c25813, 0x7e524e9d, 0x89f06521, 0x97edbb16 },
    scenario_unit_struct_fields, 8, "sizeof(struct s_scenario_unit_datum)", 0,
    'sunt', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_unit_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_biped_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_biped_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_biped_palette_block_struct_definition_vtable_shim(&scenario_biped_palette_block_struct_definition_legacy_vtable, &scenario_biped_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_biped_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_biped_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_biped_palette_block_struct_definition =
{
    "scenario_biped_palette_block", "scenario_biped_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1141,
    { 0x3ccbf08d, 0x94fd4cd9, 0x9d7e48be, 0x7f3f3102 },
    scenario_biped_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_biped_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_biped_palette_block =
{
    "scenario_biped_palette_block", "scenario_biped_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_biped_palette_block_struct_definition,
};

static s_tag_field scenario_biped_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_biped_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_pad, "ATYNW", reinterpret_cast<void const *>(16) },
    { _field_pad, "MYPARXQMK", reinterpret_cast<void const *>(16) },
    { _field_struct, "unit data", &old_scenario_unit_struct },
    { _field_pad, "EURXYL", reinterpret_cast<void const *>(32) },
    { _field_terminator },
};

static s_tag_field scenario_biped_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_biped_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "unit data", &scenario_unit_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_biped_field_set[] =
{
    declare_legacy_field_set(scenario_biped_fields_v1, "scenario_biped_fields_v1", 120, 0, -1,
        c_tag_field_set_translator<0, s_old_scenario_biped_datum, s_scenario_biped, 0, 1, 2>::load_old_type),
    declare_legacy_field_set(scenario_biped_fields_v2, "scenario_biped_fields_v2", 120, 0, -1,
        c_tag_field_set_translator<0, s_scenario_biped, s_scenario_biped, 0, 1, 2>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_biped_fields_v2, "scenario_biped_fields_v2", 120, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_biped_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_biped_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_biped_block_struct_definition_vtable_shim(&scenario_biped_block_struct_definition_legacy_vtable, &scenario_biped_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_biped_block_struct_definition =
{
    "scenario_biped_block",
    "scenario_biped_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1188,
    { 0xd9ac3cb5, 0x4eb541d4, 0xa631c1b6, 0x364f885e },
    scenario_biped_field_set[NUMBEROF(scenario_biped_field_set) - 1].fields,
    scenario_biped_field_set[NUMBEROF(scenario_biped_field_set) - 1].struct_size,
    scenario_biped_field_set[NUMBEROF(scenario_biped_field_set) - 1].size_string,
    scenario_biped_field_set[NUMBEROF(scenario_biped_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_biped_field_set) - 1,
    scenario_biped_field_set,
    NUMBEROF(scenario_biped_field_set),
    NUMBEROF(scenario_biped_field_set) > 1 ? &scenario_biped_field_set[NUMBEROF(scenario_biped_field_set) - 2] : NULL,
    false,
    &scenario_biped_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_biped_block =
{
    "scenario_biped_block", "scenario_biped_block", 256, "MAXIMUM_BIPED_DATUMS_PER_SCENARIO", &scenario_biped_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_giant_datum_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_giant_datum_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_giant_datum_struct_vtable_shim(&scenario_giant_datum_struct_legacy_vtable, &scenario_giant_datum_struct_manual_fixup);

static s_tag_field scenario_giant_datum_struct_fields[] =
{
    { _field_enum, "Pathfinding policy", &pathfinding_policy_enum, NULL },
    { _field_pad, "post-pathfinding", (void const *)2, NULL },
    { _field_block, "pathfinding references*", &pathfinding_object_index_list_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_giant_datum_struct =
{
    "scenario_giant_datum_struct", "scenario_giant_datum_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1192,
    { 0x89405329, 0x890c4f04, 0xb9b87a12, 0x6e648b53 },
    scenario_giant_datum_struct_fields, 16, "sizeof(s_scenario_giant_datum)", 0,
    'gisc', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_giant_datum_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_giant_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_giant_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_giant_palette_block_struct_definition_vtable_shim(&scenario_giant_palette_block_struct_definition_legacy_vtable, &scenario_giant_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_giant_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_giant_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_giant_palette_block_struct_definition =
{
    "scenario_giant_palette_block", "scenario_giant_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1205,
    { 0xfccbf08d, 0xf4fd4cd9, 0xfd7e48be, 0xff3f3102 },
    scenario_giant_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_giant_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_giant_palette_block =
{
    "scenario_giant_palette_block", "scenario_giant_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_giant_palette_block_struct_definition,
};

static s_tag_field scenario_giant_fields_v1[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_giant_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "unit data", &scenario_unit_struct },
    { _field_struct, "giant data", &scenario_giant_datum_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_giant_field_set[] =
{
    declare_legacy_field_set(scenario_giant_fields_v1, "scenario_giant_fields_v1", 136, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_giant_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_giant_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_giant_block_struct_definition_vtable_shim(&scenario_giant_block_struct_definition_legacy_vtable, &scenario_giant_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_giant_block_struct_definition =
{
    "scenario_giant_block",
    "scenario_giant_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1227,
    { 0xd4ac3cb5, 0x4e5541d4, 0xa63121b6, 0x364f882e },
    scenario_giant_field_set[NUMBEROF(scenario_giant_field_set) - 1].fields,
    scenario_giant_field_set[NUMBEROF(scenario_giant_field_set) - 1].struct_size,
    scenario_giant_field_set[NUMBEROF(scenario_giant_field_set) - 1].size_string,
    scenario_giant_field_set[NUMBEROF(scenario_giant_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_giant_field_set) - 1,
    scenario_giant_field_set,
    NUMBEROF(scenario_giant_field_set),
    NUMBEROF(scenario_giant_field_set) > 1 ? &scenario_giant_field_set[NUMBEROF(scenario_giant_field_set) - 2] : NULL,
    false,
    &scenario_giant_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_giant_block =
{
    "scenario_giant_block", "scenario_giant_block", 32, "MAXIMUM_GIANT_DATUMS_PER_SCENARIO", &scenario_giant_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_requisition_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_requisition_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_requisition_palette_block_struct_definition_vtable_shim(&scenario_requisition_palette_block_struct_definition_legacy_vtable, &scenario_requisition_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_requisition_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_requisition_palette_reference, NULL },
    { _field_tag_reference, "second name^", &scenario_requisition_palette_reference, NULL },
    { _field_tag_reference, "third name^", &scenario_requisition_palette_reference, NULL },
    { _field_string_id, "display_name", NULL, NULL },
    { _field_long_enum, "Submenu#controls which requisition submenu this object should appear in", &requisition_submenu_global_enum, NULL },
    { _field_long_integer, "maximum allowed#cant buy more if there are too many in play", NULL, NULL },
    { _field_real, "price per instance", NULL, NULL },
    { _field_string_id, "model variant name", NULL, NULL },
    { _field_real, "bounty for destruction", NULL, NULL },
    { _field_short_integer, "min fireteam tier#0=Bronze, 1=Silver, or 2=Gold", NULL, NULL },
    { _field_char_integer, "additional frag grenades", NULL, NULL },
    { _field_char_integer, "additional plasma grenades", NULL, NULL },
    { _field_long_flags, "built-in palettes for which item is enabled by default", &scenario_requisition_palette_presence, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_requisition_palette_block_struct_definition =
{
    "scenario_requisition_palette_block", "scenario_requisition_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1255,
    { 0xed8d9979, 0xef7a4b0a, 0x9f1000c9, 0x368f5409 },
    scenario_requisition_palette_block_fields, 80, "sizeof(struct scenario_requisition_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_requisition_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_requisition_palette_block =
{
    "scenario_requisition_palette_block", "scenario_requisition_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_requisition_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_vehicle_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_vehicle_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_vehicle_palette_block_struct_definition_vtable_shim(&scenario_vehicle_palette_block_struct_definition_legacy_vtable, &scenario_vehicle_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_vehicle_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_vehicle_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_vehicle_palette_block_struct_definition =
{
    "scenario_vehicle_palette_block", "scenario_vehicle_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1275,
    { 0x666689fb, 0x9fe8484b, 0xaaac920e, 0x44ed0845 },
    scenario_vehicle_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_vehicle_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_vehicle_palette_block =
{
    "scenario_vehicle_palette_block", "scenario_vehicle_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_vehicle_palette_block_struct_definition,
};

static s_tag_field scenario_vehicle_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_vehicle_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_pad, "ATYNW", reinterpret_cast<void const *>(16) },
    { _field_pad, "MYPARXQMK", reinterpret_cast<void const *>(16) },
    { _field_struct, "unit data", &old_scenario_unit_struct },
    { _field_pad, "SMYD", reinterpret_cast<void const *>(32) },
    { _field_terminator },
};

static s_tag_field scenario_vehicle_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_vehicle_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "unit data", &scenario_unit_struct },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_vehicle_field_set[] =
{
    declare_legacy_field_set(scenario_vehicle_fields_v1, "scenario_vehicle_fields_v1", 120, 0, -1,
        c_tag_field_set_translator<1, s_old_scenario_vehicle_datum, s_scenario_vehicle, 0, 1, 2>::load_old_type),
    declare_legacy_field_set(scenario_vehicle_fields_v2, "scenario_vehicle_fields_v2", 208, 0, -1,
        c_tag_field_set_translator<1, s_scenario_vehicle, s_scenario_vehicle, 0, 1, 2>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_vehicle_fields_v2, "scenario_vehicle_fields_v2", 208, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_vehicle_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_vehicle_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_vehicle_block_struct_definition_vtable_shim(&scenario_vehicle_block_struct_definition_legacy_vtable, &scenario_vehicle_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_vehicle_block_struct_definition =
{
    "scenario_vehicle_block",
    "scenario_vehicle_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1323,
    { 0x756d14f1, 0xdef4497e, 0xa140ac68, 0xc9c52931 },
    scenario_vehicle_field_set[NUMBEROF(scenario_vehicle_field_set) - 1].fields,
    scenario_vehicle_field_set[NUMBEROF(scenario_vehicle_field_set) - 1].struct_size,
    scenario_vehicle_field_set[NUMBEROF(scenario_vehicle_field_set) - 1].size_string,
    scenario_vehicle_field_set[NUMBEROF(scenario_vehicle_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_vehicle_field_set) - 1,
    scenario_vehicle_field_set,
    NUMBEROF(scenario_vehicle_field_set),
    NUMBEROF(scenario_vehicle_field_set) > 1 ? &scenario_vehicle_field_set[NUMBEROF(scenario_vehicle_field_set) - 2] : NULL,
    false,
    &scenario_vehicle_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_vehicle_block =
{
    "scenario_vehicle_block", "scenario_vehicle_block", 256, "MAXIMUM_VEHICLE_DATUMS_PER_SCENARIO", &scenario_vehicle_block_struct_definition,
};

static s_tag_struct_legacy_vtable device_group_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition device_group_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim device_group_block_struct_definition_vtable_shim(&device_group_block_struct_definition_legacy_vtable, &device_group_block_struct_definition_manual_fixup);

static s_tag_field device_group_block_fields[] =
{
    { _field_string, "name^", NULL, NULL },
    { _field_real, "initial value:[0,1]", NULL, NULL },
    { _field_long_flags, "flags", &device_group_flags, NULL },
    { _field_short_block_index, "editor folder!", &g_scenario_editor_folder_block, (void const *)'ugly' },
    { _field_pad, "WAFNDIO", (void const *)2, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition device_group_block_struct_definition =
{
    "device_group_block", "device_group_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1333,
    { 0xacebb874, 0x1e6a4c32, 0x839122f6, 0x6729b33b },
    device_group_block_fields, 44, "sizeof(struct scenario_device_group)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &device_group_block_struct_definition_vtable_shim,
};

s_tag_block_definition device_group_block =
{
    "device_group_block", "device_group_block", 128, "MAXIMUM_DEVICE_GROUPS_PER_SCENARIO", &device_group_block_struct_definition,
};

static s_tag_struct_legacy_vtable old_scenario_device_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition old_scenario_device_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim old_scenario_device_struct_vtable_shim(&old_scenario_device_struct_legacy_vtable, &old_scenario_device_struct_manual_fixup);

static s_tag_field old_scenario_device_struct_fields[] =
{
    { _field_short_block_index, "power group", &device_group_block, NULL },
    { _field_short_block_index, "position group", &device_group_block, NULL },
    { _field_long_flags, "flags", &scenario_device_flags, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition old_scenario_device_struct =
{
    "old_scenario_device_struct", "old_scenario_device_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1360,
    { 0xa2079cea, 0xf38e4d09, 0x8a1996bd, 0x136ab156 },
    old_scenario_device_struct_fields, 8, "sizeof(struct s_old_scenario_device_datum)", 0,
    'sdst', -1, NULL, 0, NULL, 0, NULL, false,
    &old_scenario_device_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_device_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_device_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_device_struct_vtable_shim(&scenario_device_struct_legacy_vtable, &scenario_device_struct_manual_fixup);

static s_tag_field scenario_device_struct_fields[] =
{
    { _field_short_block_index, "power group", &device_group_block, NULL },
    { _field_short_block_index, "position group", &device_group_block, NULL },
    { _field_long_flags, "flags", &scenario_device_flags, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_device_struct =
{
    "scenario_device_struct", "scenario_device_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1371,
    { 0xf3f2b599, 0x93524f63, 0xbf5bd676, 0x6fd79d9e },
    scenario_device_struct_fields, 8, "sizeof(struct s_scenario_device_datum)", 0,
    'sdvt', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_device_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_machine_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_machine_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_machine_palette_block_struct_definition_vtable_shim(&scenario_machine_palette_block_struct_definition_legacy_vtable, &scenario_machine_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_machine_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_machine_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_machine_palette_block_struct_definition =
{
    "scenario_machine_palette_block", "scenario_machine_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1409,
    { 0x3dd4739b, 0xa07f4861, 0x8f13c5f7, 0xe350e9ba },
    scenario_machine_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_machine_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_machine_palette_block =
{
    "scenario_machine_palette_block", "scenario_machine_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_machine_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_machine_struct_v2_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_machine_struct_v2_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_machine_struct_v2_vtable_shim(&scenario_machine_struct_v2_legacy_vtable, &scenario_machine_struct_v2_manual_fixup);

static s_tag_field scenario_machine_struct_v2_fields[] =
{
    { _field_long_flags, "flags", &scenario_machine_flags, NULL },
    { _field_pad, "SLRANOYSF", (void const *)12, NULL },
    { _field_short_integer, "pathfinding object reference*", NULL, NULL },
    { _field_pad, "MCJFTJMJI", (void const *)2, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_machine_struct_v2 =
{
    "scenario_machine_struct_v2", "scenario_machine_struct_v2",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1411,
    { 0xc0242dfd, 0x43ff4928, 0x8e369faa, 0x32c280f3 },
    scenario_machine_struct_v2_fields, 20, "sizeof(s_scenario_machine_datum_v2)", 0,
    'smht', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_machine_struct_v2_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_machine_struct_v3_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_machine_struct_v3_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_machine_struct_v3_vtable_shim(&scenario_machine_struct_v3_legacy_vtable, &scenario_machine_struct_v3_manual_fixup);

static s_tag_field scenario_machine_struct_v3_fields[] =
{
    { _field_long_flags, "flags", &scenario_machine_flags, NULL },
    { _field_block, "pathfinding references*", &pathfinding_object_index_list_block, NULL },
    { _field_enum, "pathfinding policy", &scenario_machine_pathfinding_policy_enum, NULL },
    { _field_pad, "post-pathfinding-policy", (void const *)2, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_machine_struct_v3 =
{
    "scenario_machine_struct_v3", "scenario_machine_struct_v3",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1436,
    { 0x43a76e9a, 0xa1e24e63, 0xa60dd607, 0x83c2c762 },
    scenario_machine_struct_v3_fields, 20, "sizeof(s_scenario_machine_datum)", 0,
    'smht', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_machine_struct_v3_vtable_shim,
};

static s_tag_field scenario_machine_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_machine_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_struct, "device data", &old_scenario_device_struct },
    { _field_long_flags, "flags", &scenario_machine_flags },
    { _field_pad, "OHNQZHB", reinterpret_cast<void const *>(12) },
    { _field_terminator },
};

static s_tag_field scenario_machine_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_machine_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "device data", &scenario_device_struct },
    { _field_struct, "machine data", &scenario_machine_struct_v2 },
    { _field_terminator },
};

static s_tag_field scenario_machine_fields_v3[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_machine_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "device data", &scenario_device_struct },
    { _field_struct, "machine data", &scenario_machine_struct_v3 },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_machine_field_set[] =
{
    declare_legacy_field_set(scenario_machine_fields_v1, "scenario_machine_fields_v1", 64, 0, -1,
        c_tag_field_set_translator<7, s_old_scenario_machine_datum, s_scenario_machine, 0, 1, 3>::load_old_type),
    declare_legacy_field_set(scenario_machine_fields_v2, "scenario_machine_fields_v2", 116, 0, -1,
        c_tag_field_set_translator<7, s_scenario_machine_v2, s_scenario_machine, 0, 1, 3>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_machine_fields_v2, "scenario_machine_fields_v2", 116, 0, -1,
        translate_machines_v2_v3),
    declare_legacy_field_set(scenario_machine_fields_v3, "scenario_machine_fields_v3", 228, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_machine_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_machine_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_machine_block_struct_definition_vtable_shim(&scenario_machine_block_struct_definition_legacy_vtable, &scenario_machine_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_machine_block_struct_definition =
{
    "scenario_machine_block",
    "scenario_machine_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1567,
    { 0xc7cf0d75, 0x5d864949, 0x8f05e50b, 0x8f928f88 },
    scenario_machine_field_set[NUMBEROF(scenario_machine_field_set) - 1].fields,
    scenario_machine_field_set[NUMBEROF(scenario_machine_field_set) - 1].struct_size,
    scenario_machine_field_set[NUMBEROF(scenario_machine_field_set) - 1].size_string,
    scenario_machine_field_set[NUMBEROF(scenario_machine_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_machine_field_set) - 1,
    scenario_machine_field_set,
    NUMBEROF(scenario_machine_field_set),
    NUMBEROF(scenario_machine_field_set) > 1 ? &scenario_machine_field_set[NUMBEROF(scenario_machine_field_set) - 2] : NULL,
    false,
    &scenario_machine_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_machine_block =
{
    "scenario_machine_block", "scenario_machine_block", 400, "MAXIMUM_MACHINE_DATUMS_PER_SCENARIO", &scenario_machine_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_terminal_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_terminal_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_terminal_palette_block_struct_definition_vtable_shim(&scenario_terminal_palette_block_struct_definition_legacy_vtable, &scenario_terminal_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_terminal_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_terminal_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_terminal_palette_block_struct_definition =
{
    "scenario_terminal_palette_block", "scenario_terminal_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1573,
    { 0x1001de4f, 0xe9cb4a21, 0x95f9a6c4, 0x1fd3b4df },
    scenario_terminal_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_terminal_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_terminal_palette_block =
{
    "scenario_terminal_palette_block", "scenario_terminal_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_terminal_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_terminal_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_terminal_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_terminal_struct_vtable_shim(&scenario_terminal_struct_legacy_vtable, &scenario_terminal_struct_manual_fixup);

static s_tag_field scenario_terminal_struct_fields[] =
{
    { _field_long_integer, "pah pah", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_terminal_struct =
{
    "scenario_terminal_struct", "scenario_terminal_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1576,
    { 0x167bf1d1, 0x8ff44c03, 0xb1c1085b, 0xf16db71f },
    scenario_terminal_struct_fields, 4, "sizeof(s_scenario_terminal_datum)", 0,
    'strm', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_terminal_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_terminal_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_terminal_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_terminal_block_struct_definition_vtable_shim(&scenario_terminal_block_struct_definition_legacy_vtable, &scenario_terminal_block_struct_definition_manual_fixup);

static s_tag_field scenario_terminal_block_fields[] =
{
    { _field_custom, NULL, (void const *)-1, (void const *)'filt' },
    { _field_short_block_index, "type", &scenario_terminal_palette_block, (void const *)'type' },
    { _field_custom, NULL, (void const *)-2, (void const *)'filt' },
    { _field_short_block_index, "name^", &scenario_object_names_block, (void const *)'name' },
    { _field_struct, "object data", &scenario_object_datum_struct, NULL },
    { _field_struct, "permutation data", &scenario_object_permutation_struct, NULL },
    { _field_struct, "device data", &scenario_device_struct, NULL },
    { _field_struct, "terminal data", &scenario_terminal_struct, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_terminal_block_struct_definition =
{
    "scenario_terminal_block", "scenario_terminal_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1592,
    { 0x9be62bd0, 0xcd8e4fd7, 0xabcbdf23, 0x3be7133d },
    scenario_terminal_block_fields, 124, "sizeof(s_scenario_terminal)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_terminal_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_terminal_block =
{
    "scenario_terminal_block", "scenario_terminal_block", 20, "MAXIMUM_TERMINAL_DATUMS_PER_SCENARIO", &scenario_terminal_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_control_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_control_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_control_palette_block_struct_definition_vtable_shim(&scenario_control_palette_block_struct_definition_legacy_vtable, &scenario_control_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_control_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_control_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_control_palette_block_struct_definition =
{
    "scenario_control_palette_block", "scenario_control_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1617,
    { 0xfff11901, 0x16ea4b50, 0x9c997778, 0xe1d7c1a7 },
    scenario_control_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_control_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_control_palette_block =
{
    "scenario_control_palette_block", "scenario_control_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_control_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_control_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_control_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_control_struct_vtable_shim(&scenario_control_struct_legacy_vtable, &scenario_control_struct_manual_fixup);

static s_tag_field scenario_control_struct_fields[] =
{
    { _field_long_flags, "flags", &scenario_control_flags, NULL },
    { _field_short_integer, "DON'T TOUCH THIS!*", NULL, (void const *)'ugh@' },
    { _field_short_integer, "health station charges#if this control is a health station, this sets the number of charges it contains.\r\nUse 0 for infinite", NULL, NULL },
    { _field_enum, "allowed players", &scenario_control_character_types, NULL },
    { _field_pad, "SCSP1", (void const *)2, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_control_struct =
{
    "scenario_control_struct", "scenario_control_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1619,
    { 0x4c0dff56, 0xab5e4908, 0xbc8fea48, 0x712465aa },
    scenario_control_struct_fields, 12, "sizeof(s_scenario_control_datum)", 0,
    'sctt', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_control_struct_vtable_shim,
};

static s_tag_field scenario_control_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_control_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_struct, "device data", &old_scenario_device_struct },
    { _field_long_flags, "flags", &scenario_control_flags },
    { _field_short_integer, "*DON'T TOUCH THIS" },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('ugh@') },
    { _field_pad, "QYCF", reinterpret_cast<void const *>(2) },
    { _field_pad, "KHSKDV", reinterpret_cast<void const *>(8) },
    { _field_terminator },
};

static s_tag_field scenario_control_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_control_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "permutation data", &scenario_object_permutation_struct },
    { _field_struct, "device data", &scenario_device_struct },
    { _field_struct, "control data", &scenario_control_struct },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_control_field_set[] =
{
    declare_legacy_field_set(scenario_control_fields_v1, "scenario_control_fields_v1", 64, 0, -1,
        c_tag_field_set_translator<8, s_old_scenario_control_datum, s_scenario_control, 0, 1, 2>::load_old_type),
    declare_legacy_field_set(scenario_control_fields_v2, "scenario_control_fields_v2", 220, 0, -1,
        c_tag_field_set_translator<8, s_scenario_control, s_scenario_control, 0, 1, 2>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_control_fields_v2, "scenario_control_fields_v2", 220, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_control_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_control_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_control_block_struct_definition_vtable_shim(&scenario_control_block_struct_definition_legacy_vtable, &scenario_control_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_control_block_struct_definition =
{
    "scenario_control_block",
    "scenario_control_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1686,
    { 0x92f483d9, 0x5b3c4ab8, 0xa3ebb7c5, 0x346983ef },
    scenario_control_field_set[NUMBEROF(scenario_control_field_set) - 1].fields,
    scenario_control_field_set[NUMBEROF(scenario_control_field_set) - 1].struct_size,
    scenario_control_field_set[NUMBEROF(scenario_control_field_set) - 1].size_string,
    scenario_control_field_set[NUMBEROF(scenario_control_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_control_field_set) - 1,
    scenario_control_field_set,
    NUMBEROF(scenario_control_field_set),
    NUMBEROF(scenario_control_field_set) > 1 ? &scenario_control_field_set[NUMBEROF(scenario_control_field_set) - 2] : NULL,
    false,
    &scenario_control_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_control_block =
{
    "scenario_control_block", "scenario_control_block", 100, "MAXIMUM_CONTROL_DATUMS_PER_SCENARIO", &scenario_control_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_sound_scenery_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_sound_scenery_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_sound_scenery_palette_block_struct_definition_vtable_shim(&scenario_sound_scenery_palette_block_struct_definition_legacy_vtable, &scenario_sound_scenery_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_sound_scenery_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_sound_scenery_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_sound_scenery_palette_block_struct_definition =
{
    "scenario_sound_scenery_palette_block", "scenario_sound_scenery_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1690,
    { 0x26ad173b, 0xa3964e5a, 0x8cb3fcc2, 0x50965380 },
    scenario_sound_scenery_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_sound_scenery_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_sound_scenery_palette_block =
{
    "scenario_sound_scenery_palette_block", "scenario_sound_scenery_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_sound_scenery_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable sound_scenery_datum_struct_v0_legacy_vtable;
static s_tag_struct_manual_fixup_definition sound_scenery_datum_struct_v0_manual_fixup;
static c_legacy_tag_struct_vtable_shim sound_scenery_datum_struct_v0_vtable_shim(&sound_scenery_datum_struct_v0_legacy_vtable, &sound_scenery_datum_struct_v0_manual_fixup);

static s_tag_field sound_scenery_datum_struct_v0_fields[] =
{
    { _field_long_enum, "volume type", &sound_volume_type_enumeration, NULL },
    { _field_real, "height", NULL, NULL },
    { _field_real_bounds, "override distance bounds", NULL, NULL },
    { _field_angle_bounds, "override cone angle bounds", NULL, NULL },
    { _field_real, "override outer cone gain:dB", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition sound_scenery_datum_struct_v0 =
{
    "sound_scenery_datum_struct_v0", "sound_scenery_datum_struct_v0",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1712,
    { 0xff6d6f6d, 0x3e6f4bf4, 0xadd8327e, 0x767daeba },
    sound_scenery_datum_struct_v0_fields, 28, "sizeof(s_scenario_sound_scenery_datum_v0)", 0,
    '#sc#', -1, NULL, 0, NULL, 0, NULL, false,
    &sound_scenery_datum_struct_v0_vtable_shim,
};

inline s_tag_struct_definition * c_scenario_sound_scenery_datum_struct_vtable::get_fixup_source_definition_proc(void)
{
    return &sound_scenery_datum_struct_v0;
}

inline bool c_scenario_sound_scenery_datum_struct_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_struct,
    s_tag_struct_definition const * source_struct_definition,
    c_basic_buffer<void> & dest_struct,
    s_tag_struct_definition const * dest_struct_definition,
    c_tag_allocator * allocator,
    bool source_from_disk)
{
    s_scenario_sound_scenery_datum_v0 const * source = source_struct.checked_cast();
    s_scenario_sound_scenery_datum * destination = dest_struct.checked_cast();
    destination->volume_type = source->volume_type;
    destination->height = source->height;
    destination->override_inner_cone_angle = source->override_inner_cone_angle;
    destination->override_outer_cone_angle = source->override_outer_cone_angle;
    destination->override_distance_parameters.minimum_distance = source->override_minimum_distance;
    destination->override_distance_parameters.maximum_distance = source->override_maximum_distance;
    return true;
}

c_tag_struct_vtable<c_scenario_sound_scenery_datum_struct_vtable> sound_scenery_datum_struct_struct_vtable;

static s_tag_field sound_scenery_datum_struct_fields[] =
{
    { _field_long_enum, "volume type", &sound_volume_type_enumeration, NULL },
    { _field_real, "height", NULL, NULL },
    { _field_angle_bounds, "override cone angle bounds", NULL, NULL },
    { _field_real, "override outer cone gain:dB", NULL, NULL },
    { _field_struct, "override distance parameters", &sound_distance_parameters_struct, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition sound_scenery_datum_struct =
{
    "sound_scenery_datum_struct", "sound_scenery_datum_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1761,
    { 0xf092a3cd, 0x392b463a, 0xaa23ee22, 0x2bc855e2 },
    sound_scenery_datum_struct_fields, 52, "sizeof(s_scenario_sound_scenery_datum)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &sound_scenery_datum_struct_struct_vtable,
};

static s_tag_field scenario_sound_scenery_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_sound_scenery_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_terminator },
};

static s_tag_field scenario_sound_scenery_fields_v2[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_sound_scenery_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "sound_scenery", &sound_scenery_datum_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_sound_scenery_field_set[] =
{
    declare_legacy_field_set(scenario_sound_scenery_fields_v1, "scenario_sound_scenery_fields_v1", 40, 0, -1,
        c_tag_field_set_translator<9, s_old_scenario_sound_scenery_datum, s_scenario_sound_scenery, 0, 1, 2>::load_old_type),
    declare_legacy_field_set(scenario_sound_scenery_fields_v2, "scenario_sound_scenery_fields_v2", 140, 0, -1,
        c_tag_field_set_translator<9, s_scenario_sound_scenery, s_scenario_sound_scenery, 0, 1, 2>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_sound_scenery_fields_v2, "scenario_sound_scenery_fields_v2", 140, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_sound_scenery_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_sound_scenery_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_sound_scenery_block_struct_definition_vtable_shim(&scenario_sound_scenery_block_struct_definition_legacy_vtable, &scenario_sound_scenery_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_sound_scenery_block_struct_definition =
{
    "scenario_sound_scenery_block",
    "scenario_sound_scenery_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1809,
    { 0x3af565d6, 0x04364aba, 0xabc4f95d, 0xacf0fe38 },
    scenario_sound_scenery_field_set[NUMBEROF(scenario_sound_scenery_field_set) - 1].fields,
    scenario_sound_scenery_field_set[NUMBEROF(scenario_sound_scenery_field_set) - 1].struct_size,
    scenario_sound_scenery_field_set[NUMBEROF(scenario_sound_scenery_field_set) - 1].size_string,
    scenario_sound_scenery_field_set[NUMBEROF(scenario_sound_scenery_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_sound_scenery_field_set) - 1,
    scenario_sound_scenery_field_set,
    NUMBEROF(scenario_sound_scenery_field_set),
    NUMBEROF(scenario_sound_scenery_field_set) > 1 ? &scenario_sound_scenery_field_set[NUMBEROF(scenario_sound_scenery_field_set) - 2] : NULL,
    false,
    &scenario_sound_scenery_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_sound_scenery_block =
{
    "scenario_sound_scenery_block", "scenario_sound_scenery_block", 512, "MAXIMUM_SOUND_SCENERY_DATUMS_PER_SCENARIO", &scenario_sound_scenery_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_effect_scenery_datum_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_effect_scenery_datum_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_effect_scenery_datum_struct_vtable_shim(&scenario_effect_scenery_datum_struct_legacy_vtable, &scenario_effect_scenery_datum_struct_manual_fixup);

static s_tag_field scenario_effect_scenery_datum_struct_fields[] =
{
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_effect_scenery_datum_struct =
{
    "scenario_effect_scenery_datum_struct", "scenario_effect_scenery_datum_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1819,
    { 0xaecbc47e, 0xc5fd4495, 0x9c908f2e, 0x2c4fad95 },
    scenario_effect_scenery_datum_struct_fields, 0, "0", 0,
    'essc', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_effect_scenery_datum_struct_vtable_shim,
};

static s_tag_struct_legacy_vtable scenario_effect_scenery_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_effect_scenery_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_effect_scenery_palette_block_struct_definition_vtable_shim(&scenario_effect_scenery_palette_block_struct_definition_legacy_vtable, &scenario_effect_scenery_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_effect_scenery_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_effect_scenery_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_effect_scenery_palette_block_struct_definition =
{
    "scenario_effect_scenery_palette_block", "scenario_effect_scenery_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1825,
    { 0xd571aa7c, 0xb1c5453d, 0xa4c230a8, 0x510b0c22 },
    scenario_effect_scenery_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_effect_scenery_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_effect_scenery_palette_block =
{
    "scenario_effect_scenery_palette_block", "scenario_effect_scenery_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_effect_scenery_palette_block_struct_definition,
};

static s_tag_field scenario_effect_scenery_fields_v1[] =
{
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_effect_scenery_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "effect scenery data", &scenario_effect_scenery_datum_struct },
    { _field_struct, "multiplayer data", &scenario_multiplayer_object_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_effect_scenery_field_set[] =
{
    declare_legacy_field_set(scenario_effect_scenery_fields_v1, "scenario_effect_scenery_fields_v1", 176, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_effect_scenery_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_effect_scenery_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_effect_scenery_block_struct_definition_vtable_shim(&scenario_effect_scenery_block_struct_definition_legacy_vtable, &scenario_effect_scenery_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_effect_scenery_block_struct_definition =
{
    "scenario_effect_scenery_block",
    "scenario_effect_scenery_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    1846,
    { 0xad706f17, 0x252a467b, 0x9484d9a5, 0x64355699 },
    scenario_effect_scenery_field_set[NUMBEROF(scenario_effect_scenery_field_set) - 1].fields,
    scenario_effect_scenery_field_set[NUMBEROF(scenario_effect_scenery_field_set) - 1].struct_size,
    scenario_effect_scenery_field_set[NUMBEROF(scenario_effect_scenery_field_set) - 1].size_string,
    scenario_effect_scenery_field_set[NUMBEROF(scenario_effect_scenery_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_effect_scenery_field_set) - 1,
    scenario_effect_scenery_field_set,
    NUMBEROF(scenario_effect_scenery_field_set),
    NUMBEROF(scenario_effect_scenery_field_set) > 1 ? &scenario_effect_scenery_field_set[NUMBEROF(scenario_effect_scenery_field_set) - 2] : NULL,
    false,
    &scenario_effect_scenery_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_effect_scenery_block =
{
    "scenario_effect_scenery_block", "scenario_effect_scenery_block", 512, "MAXIMUM_EFFECT_SCENERY_DATUMS_PER_SCENARIO", &scenario_effect_scenery_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_light_palette_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_light_palette_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_light_palette_block_struct_definition_vtable_shim(&scenario_light_palette_block_struct_definition_legacy_vtable, &scenario_light_palette_block_struct_definition_manual_fixup);

static s_tag_field scenario_light_palette_block_fields[] =
{
    { _field_tag_reference, "name^", &scenario_light_palette_reference, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

s_tag_struct_definition scenario_light_palette_block_struct_definition =
{
    "scenario_light_palette_block", "scenario_light_palette_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1874,
    { 0x9e64d9df, 0x92bc446b, 0xb7a127d7, 0xd7548f7b },
    scenario_light_palette_block_fields, 16, "sizeof(struct scenario_object_palette_entry)", 0,
    0xffffffff, -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_light_palette_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_light_palette_block =
{
    "scenario_light_palette_block", "scenario_light_palette_block", 256, "MAXIMUM_SCENARIO_OBJECT_PALETTE_ENTRIES_PER_BLOCK", &scenario_light_palette_block_struct_definition,
};

static s_tag_struct_legacy_vtable scenario_light_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition scenario_light_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_light_struct_vtable_shim(&scenario_light_struct_legacy_vtable, &scenario_light_struct_manual_fixup);

static s_tag_field scenario_light_struct_fields[] =
{
    { _field_enum, "type", &light_type_enum_definition, NULL },
    { _field_word_flags, "flags", &scenario_light_flags_definition, NULL },
    { _field_enum, "lightmap type", &scenario_light_lightmap_type_enum_definition, NULL },
    { _field_word_flags, "lightmap flags", &scenario_light_lightmap_flags_definition, NULL },
    { _field_real, "lightmap half life", NULL, NULL },
    { _field_real, "lightmap light scale", NULL, NULL },
    { _field_useless_pad, NULL, (void const *)116, NULL },
    { _field_real_point_3d, "target point*", NULL, NULL },
    { _field_real, "width:world units*", NULL, NULL },
    { _field_real, "height scale:world units*", NULL, NULL },
    { _field_angle, "field of view:degrees*", NULL, NULL },
    { _field_useless_pad, NULL, (void const *)4, NULL },
    { _field_real, "falloff distance:world units*", NULL, NULL },
    { _field_real, "cutoff distance:world units (from far plane)*", NULL, NULL },
    { _field_useless_pad, NULL, (void const *)128, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition scenario_light_struct =
{
    "scenario_light_struct", "scenario_light_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1876,
    { 0xbb77795d, 0x33d6469d, 0xb74a00c7, 0xbf78146f },
    scenario_light_struct_fields, 48, "sizeof(s_scenario_light_datum)", 0,
    'slit', -1, NULL, 0, NULL, 0, NULL, false,
    &scenario_light_struct_vtable_shim,
};

static s_tag_field scenario_light_fields_v1[] =
{
    { _field_short_block_index, "type", &scenario_light_palette_block, reinterpret_cast<void const *>('type') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_word_flags, "not placed", &object_location_placement_flags },
    { _field_short_integer, "desired permutation#if non-zero, will try to use model permutations with names that end in that number, e.g. 7 would pick \"body-7\" and \"head-7\"" },
    { _field_real_point_3d, "position", 0, reinterpret_cast<void const *>('poin') },
    { _field_real_euler_angles_3d, "rotation", 0, reinterpret_cast<void const *>('orie') },
    { _field_pad, "BX", reinterpret_cast<void const *>(4) },
    { _field_long_block_index, "environment object reference*", &dont_use_me_scenario_environment_object_block },
    { _field_enum, "type", &light_type_enum_definition },
    { _field_word_flags, "flags", &scenario_light_flags_definition },
    { _field_enum, "lightmap type", &scenario_light_lightmap_type_enum_definition },
    { _field_word_flags, "lightmap flags", &scenario_light_lightmap_flags_definition },
    { _field_real, "lightmap half life" },
    { _field_pad, "VNMYRR", reinterpret_cast<void const *>(120) },
    { _field_real_point_3d, "target point*" },
    { _field_real, "width:world units*" },
    { _field_real, "height scale:world units*" },
    { _field_angle, "field of view:degrees*" },
    { _field_pad, "BPXMBPNFQ", reinterpret_cast<void const *>(4) },
    { _field_real, "falloff distance:world units*" },
    { _field_real, "cutoff distance:world units (from far plane)*" },
    { _field_pad, "JKDPFME", reinterpret_cast<void const *>(128) },
    { _field_terminator },
};

static s_tag_field scenario_light_fields_v2[] =
{
    { _field_explanation, "~controls", "some descriptive text will go here... eventually" },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('lflg') },
    { _field_custom, 0, 0, reinterpret_cast<void const *>('allg') },
    { _field_custom, 0, reinterpret_cast<void const *>(-1), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "type", &scenario_light_palette_block, reinterpret_cast<void const *>('type') },
    { _field_custom, 0, reinterpret_cast<void const *>(-2), reinterpret_cast<void const *>('filt') },
    { _field_short_block_index, "name^", &scenario_object_names_block, reinterpret_cast<void const *>('name') },
    { _field_struct, "object data", &scenario_object_datum_struct },
    { _field_struct, "device data", &scenario_device_struct },
    { _field_struct, "light data", &scenario_light_struct },
    { _field_terminator },
};

static s_tag_struct_definition scenario_light_field_set[] =
{
    declare_legacy_field_set(scenario_light_fields_v1, "scenario_light_fields_v1", 336, 0, -1,
        c_tag_field_set_translator<-1, s_old_scenario_light, s_scenario_light, 0, 1, 2>::load_old_type),
    declare_legacy_field_set(scenario_light_fields_v2, "scenario_light_fields_v2", 144, 0, -1,
        c_tag_field_set_translator<-1, s_scenario_light, s_scenario_light, 0, 1, 2>::load_object_with_old_id_type),
    declare_legacy_field_set(scenario_light_fields_v2, "scenario_light_fields_v2", 144, 0, -1, 0),
};

static s_tag_struct_legacy_vtable scenario_light_block_struct_definition_legacy_vtable = { NULL, NULL, NULL, NULL, NULL, scenario_object_format_proc };
static s_tag_struct_manual_fixup_definition scenario_light_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim scenario_light_block_struct_definition_vtable_shim(&scenario_light_block_struct_definition_legacy_vtable, &scenario_light_block_struct_definition_manual_fixup);

s_tag_struct_definition scenario_light_block_struct_definition =
{
    "scenario_light_block",
    "scenario_light_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    2000,
    { 0x69972abe, 0x7f85440a, 0x89f17d4d, 0x769528b5 },
    scenario_light_field_set[NUMBEROF(scenario_light_field_set) - 1].fields,
    scenario_light_field_set[NUMBEROF(scenario_light_field_set) - 1].struct_size,
    scenario_light_field_set[NUMBEROF(scenario_light_field_set) - 1].size_string,
    scenario_light_field_set[NUMBEROF(scenario_light_field_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(scenario_light_field_set) - 1,
    scenario_light_field_set,
    NUMBEROF(scenario_light_field_set),
    NUMBEROF(scenario_light_field_set) > 1 ? &scenario_light_field_set[NUMBEROF(scenario_light_field_set) - 2] : NULL,
    false,
    &scenario_light_block_struct_definition_vtable_shim,
};

s_tag_block_definition scenario_light_block =
{
    "scenario_light_block", "scenario_light_block", 500, "MAXIMUM_LIGHTS_PER_SCENARIO", &scenario_light_block_struct_definition,
};
