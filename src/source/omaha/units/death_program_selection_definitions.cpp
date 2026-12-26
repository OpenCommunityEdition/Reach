#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\units\\death_program_selection_definitions.cpp"

/* ---------- headers */

#include "omaha\units\death_program_selection_definitions.h"

#include "omaha\cseries\cseries.h"
#include "omaha\math\real_math.h"
#include "omaha\objects\damage.h"
#include "omaha\objects\damage_reporting.h"
#include "omaha\objects\objects.h"
#include "omaha\objects\object_types.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\biped_definitions.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_maximum_death_program_velocity_gates = 2,
    k_maximum_death_program_damage_types = 12,
    k_maximum_death_program_special_types = 5,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * g_global_death_program_result_enum_strings[] =
{
    "animate then ragdoll",
    "default ragdoll program",
    "headshot ragdoll program",
    "melee ragdoll program",
};

s_string_list_definition death_program_result_enum =
{
    "death_program_result_enum",
    NUMBEROF(g_global_death_program_result_enum_strings),
    g_global_death_program_result_enum_strings,
    NULL,
    NULL,
    { __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 39 },
};

static s_tag_field death_program_velocity_gate_block_fields[] =
{
    { _field_real, "minimum velocity:wu/s#this death program will be selected if the biped's velocity is above this number^", NULL, NULL },
    { _field_long_enum, "death program", &death_program_result_enum, NULL },
    { _field_real, "death program scale#input to the death program to scale the result (only affects ragdolls)", NULL, NULL },
    { _field_string_id, "death animation stance#Override stance that contains the death animations for this gait speed when using animate then ragdoll option.", NULL, NULL },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable const death_program_velocity_gate_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const death_program_velocity_gate_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim death_program_velocity_gate_block_struct_definition_vtable_shim(
    &death_program_velocity_gate_block_struct_definition_legacy_vtable,
    &death_program_velocity_gate_block_struct_definition_manual_fixup);

static s_tag_struct_definition death_program_velocity_gate_block_struct_definition =
{
    "death_program_velocity_gate_block",
    "death_program_velocity_gate_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    47,
    { 0x500a180d, 0x00044ebb, 0xb940aa79, 0x9ebafd18 },
    death_program_velocity_gate_block_fields,
    sizeof(s_death_program_selector_velocity_gate),
    "sizeof(s_death_program_selector_velocity_gate)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &death_program_velocity_gate_block_struct_definition_vtable_shim,
};

static s_tag_block_definition death_program_velocity_gate_block =
{
    "death_program_velocity_gate_block",
    "death_program_velocity_gate_block",
    k_maximum_death_program_velocity_gates,
    "k_maximum_death_program_velocity_gates",
    &death_program_velocity_gate_block_struct_definition,
};

static s_tag_field death_program_damage_reporting_block_fields[] =
{
    { _field_long_enum, "damage type^", &global_damage_reporting_enum_definition, NULL },
    { _field_block, "velocity", &death_program_velocity_gate_block, NULL },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable const death_program_damage_reporting_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const death_program_damage_reporting_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim death_program_damage_reporting_block_struct_definition_vtable_shim(
    &death_program_damage_reporting_block_struct_definition_legacy_vtable,
    &death_program_damage_reporting_block_struct_definition_manual_fixup);

static s_tag_struct_definition death_program_damage_reporting_block_struct_definition =
{
    "death_program_damage_reporting_block",
    "death_program_damage_reporting_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    63,
    { 0x2411ca09, 0x6f034af6, 0x906679af, 0x012d9482 },
    death_program_damage_reporting_block_fields,
    sizeof(s_death_program_selector_damage_type),
    "sizeof(s_death_program_selector_damage_type)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &death_program_damage_reporting_block_struct_definition_vtable_shim,
};

static s_tag_block_definition death_program_damage_reporting_block =
{
    "death_program_damage_reporting_block",
    "death_program_damage_reporting_block",
    k_maximum_death_program_damage_types,
    "k_maximum_death_program_damage_types",
    &death_program_damage_reporting_block_struct_definition,
};

static s_tag_field death_program_special_block_fields[] =
{
    { _field_long_enum, "special type^", &object_damage_aftermath_special_damage_type_enum, NULL },
    { _field_block, "damage type", &death_program_damage_reporting_block, NULL },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable const death_program_special_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const death_program_special_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim death_program_special_block_struct_definition_vtable_shim(
    &death_program_special_block_struct_definition_legacy_vtable,
    &death_program_special_block_struct_definition_manual_fixup);

static s_tag_struct_definition death_program_special_block_struct_definition =
{
    "death_program_special_block",
    "death_program_special_block",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    79,
    { 0x07a79880, 0x13514724, 0xbf5da9e5, 0x8c25aaa7 },
    death_program_special_block_fields,
    sizeof(s_death_program_selector_special),
    "sizeof(s_death_program_selector_special)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &death_program_special_block_struct_definition_vtable_shim,
};

static s_tag_block_definition death_program_special_block =
{
    "death_program_special_block",
    "death_program_special_block",
    k_maximum_death_program_special_types,
    "k_maximum_death_program_special_types",
    &death_program_special_block_struct_definition,
};

s_tag_reference_definition death_program_selector_reference =
{
    0,
    DEATH_PROGRAM_SELECTOR_TAG,
    NULL,
};

static char const * death_program_selector_explanation =
    "There are 3 levels of filtering for this.  Certain combinations of the first two levels are either impossible or redundant.  This is because they come from different places in the damage code. I will try to make that clearer here:\n\n"
    "The first level of filtering is a special damage type (none, headshot, melee, collision).  Previously, this was the only data that was used to determine if a dead body ragdolled immediately or not.  These filters should be pretty self-explanatory.\n\n"
    "The second level of filtering is the damage reporting info.  This includes every weapon as well as general categories like melee and explosions.  You should probably only use this to filter for specific weapons and ignore those categories because they are somewhat redundant with the first level of filtering.\n\n"
    "The last level of filtering is a velocity gate.  If the biped being killed is travelling faster than this value, then the specified death program will be used.  When there is more than one velocity gate, the largest one will be used.\n\n"
    "The output of the filtering system (which is part of the last level of filtering) is a death program and a scale value.  The death programs are (animate then ragdoll, headshot ragdoll program, melee ragdoll program, default ragdoll program).  The scale value only affects the ragdoll programs, not the animation.  If the scale value is 0, then the object\x92s default acceleration scale will be used.\n\n"
    "Headshot ragdoll program: accelerates the body upwards and torques it back in the direction the damage came from.  Scales the effect based on the dying biped\x92s speed and direction relative to damage\n\n"
    "Melee ragdoll program: accelerates ragdoll nodes in the direction of damage, applying more acceleration to the bodies closer to the point of impact.  Also torques the body from the point of impact.\n\n"
    "Default ragdoll program: similar to melee program, but torque is different depending on how far from the center of mass the killing blow came from.\n\n"
    "The headshot program is good for, well, headshots; the melee program is good for melees and collisions and possibly shotguns; and the default program is good for mostly everything else.\n\n"
    "Inheritance:\n\n"
    "Currently there is only one level of inheritance for each of the first two filters.  If the type of death was collision but none of the collision filters match, then it will search through \"none\" as well.  For the second level, if there is a filter for the weapon type but the velocity gate didn\x92t match, it will search though \"the guardians\" as well.  The second filtering level looks like it has a lot of opportunity for inheritance relationships, but I didn\x92t want to implement any without getting some input on what those should be.";

static s_tag_field death_program_selector_fields[] =
{
    { _field_custom, "Explanation", NULL, reinterpret_cast<void const *>('fgrb') },
    { _field_explanation, "Death Program Selection", death_program_selector_explanation },
    { _field_custom, NULL, NULL, reinterpret_cast<void const *>('fgre') },
    { _field_tag_reference, "parent", &death_program_selector_reference },
    { _field_block, "special type", &death_program_special_block },
    { _field_terminator },
};

static s_tag_struct_legacy_vtable const death_program_selector_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const death_program_selector_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim death_program_selector_struct_definition_vtable_shim(
    &death_program_selector_struct_definition_legacy_vtable,
    &death_program_selector_struct_definition_manual_fixup);

static s_tag_struct_definition death_program_selector_struct_definition =
{
    "death_program_selector_struct_definition",
    "death_program_selector_struct_definition",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    112,
    { 0x4017d7f3, 0x78a848e8, 0x90b37b9f, 0x63ae0a5b },
    death_program_selector_fields,
    sizeof(s_death_program_selector),
    "sizeof(s_death_program_selector)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &death_program_selector_struct_definition_vtable_shim,
};

s_tag_block_definition death_program_selector_block =
{
    "death_program_selector_block",
    "death_program_selector_block",
    1,
    "1",
    &death_program_selector_struct_definition,
};

s_tag_group_legacy_vtable legacy_death_program_selector_vtable;
s_tag_group_stream_definition legacy_death_program_selector_stream_definition;
s_tag_group_sync_definition legacy_death_program_selector_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_death_program_selector_vtable_shim(
    &legacy_death_program_selector_vtable,
    &legacy_death_program_selector_stream_definition,
    &legacy_death_program_selector_xsync_declaration);

s_tag_group death_program_selector_group =
{
    "death_program_selector",
    2,
    DEATH_PROGRAM_SELECTOR_TAG,
    0xffffffff,
    1,
    false,
    &legacy_death_program_selector_vtable_shim,
    &death_program_selector_block,
};

/* ---------- public code */

template<typename t_element>
void s_death_program_selector_iterator<t_element>::begin(s_tag_block const * block, long filter)
{
    m_block = block;
    m_index = NONE;
    m_filter = filter;
}

template<typename t_element>
bool s_death_program_selector_iterator<t_element>::next(void)
{
    do
    {
        m_index++;
    }
    while (m_index < m_block->count && !matches_filter());

    if (m_index >= m_block->count)
    {
        if (increment_filter())
        {
            m_index = NONE;
            return next();
        }
        else
        {
            return false;
        }
    }

    return true;
}

template<>
bool s_death_program_selector_iterator<s_death_program_selector_special>::matches_filter(void)
{
    return current()->special_damage_type == m_filter;
}

template<>
bool s_death_program_selector_iterator<s_death_program_selector_damage_type>::matches_filter(void)
{
    return current()->damage_reporting_type == m_filter;
}

template<>
bool s_death_program_selector_iterator<s_death_program_selector_special>::increment_filter(void)
{
    bool result = false;

    if (m_filter != _object_damage_aftermath_special_damage_none)
    {
        m_filter = _object_damage_aftermath_special_damage_none;
        result = true;
    }

    return result;
}

template<>
bool s_death_program_selector_iterator<s_death_program_selector_damage_type>::increment_filter(void)
{
    bool result = true;

    switch (m_filter)
    {
    case _damage_reporting_type_unknown:
        result = false;
        break;
    default:
        m_filter = _damage_reporting_type_unknown;
        break;
    }

    return result;
}

template<typename t_element>
t_element const * s_death_program_selector_iterator<t_element>::current(void)
{
    return (m_index >= 0 && m_index < m_block->count)
        ? static_cast<t_element const *>(tag_block_get_element_with_size(m_block, m_index, sizeof(t_element)))
        : NULL;
}

s_death_program_selector_velocity_gate * biped_dead_find_death_program(
    long biped_index,
    e_object_damage_aftermath_special_damage_type * out_special_damage_type,
    e_damage_reporting_type * out_damage_reporting_type)
{
    s_death_program_selector_velocity_gate * best_gate = NULL;
    e_object_damage_aftermath_special_damage_type special_damage_type = _object_damage_aftermath_special_damage_none;
    e_damage_reporting_type damage_reporting_type = _damage_reporting_type_unknown;
    bool selected = false;

    biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    biped_definition const * unit_defn = static_cast<biped_definition const *>(tag_get(BIPED_DEFINITION_TAG, biped->definition_index));

    vector3d local_velocity;
    object_get_localized_velocities(biped_index, &local_velocity, NULL, NULL, NULL);
    float current_speed_sq = magnitude_squared3d(&local_velocity);

    s_death_program_selector const * active_selector =
        (unit_defn->biped.death_program_selector.index == NONE) ? NULL :
        static_cast<s_death_program_selector const *>(tag_get(DEATH_PROGRAM_SELECTOR_TAG, unit_defn->biped.death_program_selector.index));

    while (!selected && active_selector != NULL)
    {
        s_death_program_selector_iterator<s_death_program_selector_special> special_iterator;
        special_iterator.begin(&active_selector->special_types, biped->unit.special_damage_type);

        while (!selected && special_iterator.next())
        {
            s_death_program_selector_iterator<s_death_program_selector_damage_type> damage_type_iterator;
            damage_type_iterator.begin(
                &special_iterator.current()->damage_types,
                damage_reporting_info_get_type(biped->unit.damage_reporting_info));

            while (!selected && damage_type_iterator.next())
            {
                s_death_program_selector_damage_type const * damage_type_entry = damage_type_iterator.current();
                s_death_program_selector_velocity_gate * best_velocity_gate = NULL;

                for (long velocity_gate_index = 0; velocity_gate_index < damage_type_entry->velocity_gates.count; velocity_gate_index++)
                {
                    s_death_program_selector_velocity_gate * velocity_gate = static_cast<s_death_program_selector_velocity_gate *>(
                        tag_block_get_element_with_size(&damage_type_entry->velocity_gates, velocity_gate_index, sizeof(s_death_program_selector_velocity_gate)));

                    if (!best_velocity_gate ||
                        (velocity_gate->minimum_velocity > best_velocity_gate->minimum_velocity &&
                         current_speed_sq >= velocity_gate->minimum_velocity * velocity_gate->minimum_velocity))
                    {
                        best_velocity_gate = velocity_gate;
                    }
                }

                if (best_velocity_gate != NULL)
                {
                    best_gate = best_velocity_gate;
                    damage_reporting_type = damage_type_iterator.current()->damage_reporting_type;
                    special_damage_type = special_iterator.current()->special_damage_type;
                    selected = true;
                }
            }
        }

        active_selector =
            (active_selector->parent.index == NONE) ? NULL :
            static_cast<s_death_program_selector const *>(tag_get(DEATH_PROGRAM_SELECTOR_TAG, active_selector->parent.index));
    }

    if (out_special_damage_type != NULL)
    {
        *out_special_damage_type = special_damage_type;
    }

    if (out_damage_reporting_type != NULL)
    {
        *out_damage_reporting_type = damage_reporting_type;
    }

    return best_gate;
}

/* ---------- private code */
