#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_entity_iterator.cpp"

/* ---------- headers */

#include "omaha\physics\havok_entity_iterator.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\physics\havok.h"
#include "omaha\physics\havok_component.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

short c_havok_entity_iterator::g_num_entity_iterators_in_use;

/* ---------- public code */

c_havok_entity_iterator::c_havok_entity_iterator(hkpWorld * world, e_iteration_type iteration_type) :
    m_world(world),
    m_iteration_type(iteration_type)
{
    assert_tag_debug_untracked_jul_11_2011(25, m_world != NULL);
    assert_tag_debug_untracked_jul_11_2011(26, VALID_INDEX(iteration_type, k_iteration_type_count));
    m_iterating = false;
}

c_havok_entity_iterator::~c_havok_entity_iterator(void)
{
    vassert_tag_debug_untracked_jul_11_2011(36, !m_iterating, "you must call end before finishing with this iterator");
}

void c_havok_entity_iterator::notify_entity_activation_change(void)
{
    vassert_tag_debug_untracked_jul_11_2011(45, g_num_entity_iterators_in_use == 0, "there are c_havok_entity_iterator's in use.  Adding or remoing entities from the world or activating or deactivating entites won't fly right now.");
}

void c_havok_entity_iterator::begin(void)
{
    assert_tag_debug_untracked_jul_11_2011(54, m_world != NULL);
    assert_tag_debug_untracked_jul_11_2011(55, !m_iterating);
    m_active_islands_processed = false;
    m_island_index = NONE;
    m_entity_index = NONE;
    m_iterating = true;
    g_num_entity_iterators_in_use++;
}

void c_havok_entity_iterator::end(void)
{
    assert_tag_debug_untracked_jul_11_2011(70, m_iterating);
    m_iterating = false;
    g_num_entity_iterators_in_use--;
}

hkpEntity * c_havok_entity_iterator::get_entity(void)
{
    assert_tag_debug_untracked_jul_11_2011(82, m_iterating);
    assert_tag_debug_untracked_jul_11_2011(83, m_world != NULL);
    assert_tag_debug_untracked_jul_11_2011(84, m_island_index != NONE && m_entity_index != NONE);

    hkpEntity * entity = NULL;
    if (!m_active_islands_processed)
    {
        entity = m_world->getActiveSimulationIslands()[m_island_index]->getEntities()[m_entity_index];
    }
    else
    {
        entity = m_world->getInactiveSimulationIslands()[m_island_index]->getEntities()[m_entity_index];
    }

    return entity;
}

long c_havok_entity_iterator::get_object_index(void)
{
    assert_tag_debug_untracked_jul_11_2011(102, m_iterating);

    hkpEntity const * entity = get_entity();
    long havok_component_index = havok_entity_get_havok_component_index(entity);
    c_havok_component const * havok_component = get_havok_component(havok_component_index);

    return havok_component->get_object_index();
}

bool c_havok_entity_iterator::next(void)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(116, m_iterating);
    assert_tag_debug_untracked_jul_11_2011(117, m_world != NULL);

    if (m_island_index == NONE)
    {
        m_island_index = 0;
        m_entity_index = 0;
        if (m_iteration_type == _iteration_type_inactive_entities)
        {
            m_active_islands_processed = true;
        }
    }
    else
    {
        m_entity_index++;
    }

    if (!m_active_islands_processed)
    {
        while (m_island_index < m_world->getActiveSimulationIslands().getSize())
        {
            if (m_entity_index < m_world->getActiveSimulationIslands()[m_island_index]->getEntities().getSize())
            {
                result = true;
                break;
            }
            else
            {
                m_island_index++;
                m_entity_index = 0;
            }
        }

        if (!result)
        {
            m_active_islands_processed = true;
            m_island_index = 0;
            m_entity_index = 0;
        }
    }

    if (m_active_islands_processed &&
        (m_iteration_type == _iteration_type_all_entities || m_iteration_type == _iteration_type_inactive_entities))
    {
        assert_tag_debug_untracked_jul_11_2011(165, !result);

        while (m_island_index < m_world->getInactiveSimulationIslands().getSize())
        {
            if (m_entity_index < m_world->getInactiveSimulationIslands()[m_island_index]->getEntities().getSize())
            {
                result = true;
                break;
            }
            else
            {
                m_island_index++;
                m_entity_index = 0;
            }
        }
    }

    return result;
}

/* ---------- private code */

