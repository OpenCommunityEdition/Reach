/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_placement.cpp"
#define __OBJECT_IDENTIFIER_DECLARE_CONSTRUCTOR__

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\objects\object_placement.h"
#include "omaha\objects\object_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\scenario\scenario_placement.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_scenario_object_type_count = 14,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_scenario_object_placement_iterator::c_scenario_object_placement_iterator(long scenario_tag_index) :
    m_scenario_tag_index(scenario_tag_index),
    m_object_type(_object_type_none)
{
    assert_tag_debug_untracked_jul_11_2011(22, m_scenario_tag_index!=NONE);
    m_scenario = static_cast<scenario *>(tag_get(NONE, m_scenario_tag_index));

    while (!valid() && m_object_type < k_scenario_object_type_count)
    {
        reset_object_type(static_cast<e_object_type>(m_object_type + 1));
    }
}

bool c_scenario_object_placement_iterator::valid(void) const
{
    bool result = false;
    if (m_scenario_tag_index != NONE)
    {
        bool valid_object_type = (m_object_type >= _object_type_biped && m_object_type < k_scenario_object_type_count);
        if (valid_object_type)
        {
            bool has_placement_block = (m_object_type_definition->placement_tag_block_offset != NONE);
            if (has_placement_block)
            {
                s_tag_block const * placement_block = get_placement_block();
                bool valid_index = (m_placement_index >= 0 && m_placement_index < placement_block->count);
                result = valid_index;
            }
        }
    }
    return result;
}

void c_scenario_object_placement_iterator::next(void)
{
    do
    {
        m_placement_index++;
        if (!valid())
        {
            reset_object_type(static_cast<e_object_type>(m_object_type + 1));
        }
    }
    while (!valid() && m_object_type < k_scenario_object_type_count);
}

e_object_type c_scenario_object_placement_iterator::get_placement_object_type(void) const
{
    return m_object_type;
}

long c_scenario_object_placement_iterator::get_placement_index(void) const
{
    return m_placement_index;
}

void c_scenario_object_placement_iterator::reset_object_type(e_object_type object_type)
{
    m_object_type = object_type;
    m_placement_index = 0;
    if (m_object_type < k_scenario_object_type_count)
    {
        m_object_type_definition = object_type_definition_get(m_object_type);
    }
    else
    {
        m_object_type_definition = NULL;
    }
}

s_tag_block const * c_scenario_object_placement_iterator::get_placement_block(void) const
{
    assert_tag_debug_untracked_jul_11_2011(109, m_object_type_definition);
    assert_tag_debug_untracked_jul_11_2011(110, m_object_type_definition->placement_tag_block_offset!=NONE);
    return static_cast<s_tag_block const *>(offset_pointer(static_cast<scenario const *>(m_scenario), m_object_type_definition->placement_tag_block_offset));
}

s_tag_block * c_scenario_object_placement_iterator::get_palette_block(void) const
{
    assert_tag_debug_untracked_jul_11_2011(118, m_object_type_definition);
    assert_tag_debug_untracked_jul_11_2011(119, m_object_type_definition->palette_tag_block_offset!=NONE);
    return static_cast<s_tag_block *>(offset_pointer(m_scenario, m_object_type_definition->palette_tag_block_offset));
}

s_scenario_object const * c_scenario_object_placement_iterator::get_placement(void) const
{
    assert_tag_debug_untracked_jul_11_2011(127, valid());
    assert_tag_debug_untracked_jul_11_2011(128, m_object_type_definition);
    s_tag_block const * placement_block = get_placement_block();
    return static_cast<s_scenario_object const *>(tag_block_get_element_with_size(placement_block, m_placement_index, m_object_type_definition->placement_tag_block_element_size));
}

s_scenario_object * c_scenario_object_placement_iterator::get_mutable_placement(void)
{
    assert_tag_debug_untracked_jul_11_2011(138, valid());
    assert_tag_debug_untracked_jul_11_2011(139, m_object_type_definition);
    s_tag_block const * placement_block = get_placement_block();
    return static_cast<s_scenario_object *>(tag_block_get_element_with_size(placement_block, m_placement_index, m_object_type_definition->placement_tag_block_element_size));
}

s_tag_reference const * c_scenario_object_placement_iterator::get_placement_definition(void) const
{
    assert_tag_debug_untracked_jul_11_2011(149, valid());
    assert_tag_debug_untracked_jul_11_2011(150, m_object_type_definition);
    s_scenario_object const * scenario_object = get_placement();
    s_tag_reference const * result = NULL;
    if (scenario_object->palette_index != NONE)
    {
        s_tag_block * palette_block = get_palette_block();
        result = static_cast<s_tag_reference const *>(tag_block_get_element_with_size(palette_block, scenario_object->palette_index, sizeof(s_tag_reference)));
    }
    return result;
}

c_scenario_object_placement_hierarchy::c_scenario_object_placement_hierarchy(long scenario_tag_index) :
    m_scenario_tag_index(scenario_tag_index)
{
    scenario * scenario_ptr = get_scenario();
    m_name_placements.resize(scenario_ptr->object_names.count);
    s_object_name_placement null_placement = { _object_name_placement_none, _object_type_none, NONE };
    m_name_placements.set_all(null_placement);

    for (c_scenario_object_placement_iterator iterator(scenario_tag_index); iterator.valid(); iterator.next())
    {
        s_scenario_object const * placement = iterator.get_placement();
        if (placement->name_index != NONE)
        {
            set_object_name_placement(placement->name_index, iterator.get_placement_object_type(), iterator.get_placement_index());
        }
    }

    m_sky_identifiers.resize(scenario_ptr->sky_references.count);
    for (long sky_index = 0; sky_index < scenario_ptr->sky_references.count; sky_index++)
    {
        s_scenario_sky_reference const * sky = static_cast<s_scenario_sky_reference const *>(tag_block_get_element_with_size(&scenario_ptr->sky_references, sky_index, sizeof(s_scenario_sky_reference)));
        m_sky_identifiers[sky_index].create_from_sky(_object_type_scenery, sky_index);
        if (sky->name_index != NONE)
        {
            set_sky_name_placement(sky->name_index, sky_index);
        }
    }
}

c_object_identifier const * c_scenario_object_placement_hierarchy::get_scenario_object_ultimate_parent_identifier(s_scenario_object const * scenario_object) const
{
    c_object_identifier const * identifier = &scenario_object->object.object_id;
    s_object_name_placement const * parent_name = get_scenario_object_immediate_parent(scenario_object);
    while (parent_name != NULL)
    {
        identifier = get_object_identifier_from_name_placement(parent_name);
        parent_name = get_object_name_immediate_parent(parent_name);
    }
    return identifier;
}

c_static_string<256> describe_name_placement(long scenario_tag_index, s_object_name_placement const * name_placement)
{
    c_static_string<256> result;
    scenario * scenario_ptr = static_cast<scenario *>(tag_get('scnr', scenario_tag_index));
    switch (name_placement->type)
    {
    case _object_name_placement_object:
        {
            s_scenario_object const * placement = scenario_object_get(scenario_ptr, name_placement->object_type, name_placement->placement_index);
            long tag_index = scenario_object_get_object_definition_tag_index(scenario_ptr, placement);
            result.print("%s(%d) %s", object_type_get_name(name_placement->object_type), name_placement->placement_index, (tag_index != NONE) ? tag_name_strip_path(tag_get_name(tag_index)) : "<NONE!>");
        }
        break;
    case _object_name_placement_sky:
        {
            long definition_index = static_cast<s_scenario_sky_reference const *>(tag_block_get_element_with_size(&scenario_ptr->sky_references, name_placement->placement_index, sizeof(s_scenario_sky_reference)))->sky.index;
            result.print("sky (%d) %s", name_placement->placement_index, (definition_index != NONE) ? tag_name_strip_path(tag_get_name(definition_index)) : "<NONE!>");
        }
        break;
    default:
        result = "<unknown>";
        break;
    }
    return result;
}

void c_scenario_object_placement_hierarchy::set_object_name_placement(long name_index, e_object_type object_type, long placement_index)
{
    s_object_name_placement placement = { _object_name_placement_object, object_type, placement_index };
    s_object_name_placement & current = m_name_placements[name_index];
    if (name_placement_is_null(&current))
    {
        current = placement;
    }
    else
    {
        generate_event(
            _event_error,
            "%s is already named %s (collides with %s)",
            describe_name_placement(m_scenario_tag_index, &current).get_string(),
            string_id_get_string_const(static_cast<scenario_object_name const *>(tag_block_get_element_with_size(&get_scenario()->object_names, name_index, sizeof(scenario_object_name)))->name),
            describe_name_placement(m_scenario_tag_index, &placement).get_string());
    }
}

void c_scenario_object_placement_hierarchy::set_sky_name_placement(long name_index, long sky_index)
{
    s_object_name_placement placement = { _object_name_placement_sky, _object_type_none, sky_index };
    s_object_name_placement & current = m_name_placements[name_index];
    if (name_placement_is_null(&current))
    {
        current = placement;
    }
    else
    {
        generate_event(
            _event_error,
            "%s is already named %s (collides with %s)",
            describe_name_placement(m_scenario_tag_index, &current).get_string(),
            string_id_get_string_const(static_cast<scenario_object_name const *>(tag_block_get_element_with_size(&get_scenario()->object_names, name_index, sizeof(scenario_object_name)))->name),
            describe_name_placement(m_scenario_tag_index, &placement).get_string());
    }
}

bool c_scenario_object_placement_hierarchy::name_placement_is_null(s_object_name_placement const * name_placement)
{
    assert_tag_debug_untracked_jul_11_2011(312, name_placement);
    return name_placement->type == _object_name_placement_none && name_placement->object_type == _object_type_none && name_placement->placement_index == NONE;
}

scenario * c_scenario_object_placement_hierarchy::get_scenario(void) const
{
    scenario * result = static_cast<scenario *>(tag_get('scnr', m_scenario_tag_index));
    return result;
}

c_object_identifier const * c_scenario_object_placement_hierarchy::get_object_identifier_from_name_placement(s_object_name_placement const * name_placement) const
{
    c_object_identifier const * result = NULL;
    assert_tag_debug_untracked_jul_11_2011(328, name_placement);
    switch (name_placement->type)
    {
    case _object_name_placement_object:
        {
            scenario * scenario_ptr = get_scenario();
            s_scenario_object const * placement = scenario_object_get(scenario_ptr, name_placement->object_type, name_placement->placement_index);
            result = &placement->object.object_id;
        }
        break;
    case _object_name_placement_sky:
        result = &m_sky_identifiers[name_placement->placement_index];
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(344, "unreachable");
        break;
    }
    return result;
}

s_object_name_placement const * c_scenario_object_placement_hierarchy::get_scenario_object_immediate_parent(s_scenario_object const * scenario_object) const
{
    s_object_name_placement const * result = NULL;
    if (scenario_object->object.parent_id.parent_object_name_index != NONE)
    {
        s_object_name_placement const * parent_placement = &m_name_placements[scenario_object->object.parent_id.parent_object_name_index];
        if (parent_placement->type != _object_name_placement_none)
        {
            result = parent_placement;
        }
    }
    return result;
}

s_object_name_placement const * c_scenario_object_placement_hierarchy::get_object_name_immediate_parent(s_object_name_placement const * name_placement) const
{
    s_object_name_placement const * result = NULL;
    if (name_placement != NULL && name_placement->type != _object_name_placement_none)
    {
        switch (name_placement->type)
        {
        case _object_name_placement_object:
            {
                scenario * scenario_ptr = get_scenario();
                s_scenario_object const * instance = scenario_object_get(scenario_ptr, name_placement->object_type, name_placement->placement_index);
                s_object_name_placement const * parent_name = get_scenario_object_immediate_parent(instance);
                if (parent_name != NULL && parent_name->type != _object_name_placement_none)
                {
                    result = parent_name;
                }
            }
            break;
        case _object_name_placement_sky:
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(397, "unreachable");
            break;
        }
    }
    return result;
}

long c_scenario_object_placement_hierarchy::get_object_name_definition_index(s_object_name_placement const * name_placement) const
{
    long result = NONE;
    if (name_placement != NULL && name_placement->type != _object_name_placement_none)
    {
        switch (name_placement->type)
        {
        case _object_name_placement_object:
            {
                scenario * scenario_ptr = get_scenario();
                s_scenario_object const * placement = scenario_object_get(scenario_ptr, name_placement->object_type, name_placement->placement_index);
                result = scenario_object_get_object_definition_tag_index(scenario_ptr, placement);
            }
            break;
        case _object_name_placement_sky:
            {
                scenario * scenario_ptr = get_scenario();
                s_scenario_sky_reference const * sky_placement = static_cast<s_scenario_sky_reference const *>(tag_block_get_element_with_size(&scenario_ptr->sky_references, name_placement->placement_index, sizeof(s_scenario_sky_reference)));
                result = sky_placement->sky.index;
            }
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(435, "unreachable");
            break;
        }
    }
    return result;
}

/* ---------- private code */
