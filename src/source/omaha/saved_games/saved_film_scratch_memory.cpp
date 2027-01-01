/* ---------- headers */

#include "omaha\saved_games\saved_film_scratch_memory.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\saved_film_scratch_memory.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_physical_memory_allocation g_physical_memory_allocation(_memory_stage_map_type_configuration, "history");
c_saved_film_scratch_memory g_saved_film_scratch_memory;

/* ---------- public code */

c_saved_film_scratch_memory::c_saved_film_scratch_memory(void) :
    m_initialized(false)
{
    for (long system_index = 0; static_cast<unsigned int>(system_index) < NUMBEROF(m_systems); system_index++)
    {
        m_systems[system_index].state = _system_state_none;
        m_systems[system_index].reference_count = 0;
        m_systems[system_index].storage = NULL;
        m_systems[system_index].buffer_length = 0;
    }
}

c_saved_film_scratch_memory * c_saved_film_scratch_memory::get(void)
{
    return &g_saved_film_scratch_memory;
}

void c_saved_film_scratch_memory::initialize(void)
{
}

void c_saved_film_scratch_memory::dispose(void)
{
}

void c_saved_film_scratch_memory::memory_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(60, !m_initialized);
    m_buffer_length = k_screenshot_size;
    m_buffer = static_cast<char *>(g_physical_memory_allocation.allocate(
        m_buffer_length,
        __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
        63,
        NULL,
        NULL,
        "film scratch"));
    if (m_buffer != NULL)
    {
        for (long system_index = 0; static_cast<unsigned int>(system_index) < NUMBEROF(m_systems); system_index++)
        {
            m_systems[system_index].buffer_set.use_external_storage(&m_buffer, 1, m_buffer_length);
        }
        m_initialized = true;
    }
}

void c_saved_film_scratch_memory::memory_dispose(void)
{
    if (m_initialized)
    {
        for (long system_index = 0; static_cast<unsigned int>(system_index) < NUMBEROF(m_systems); system_index++)
        {
            assert_tag_debug_untracked_jul_11_2011(85, m_systems[system_index].state == _system_state_none);
            m_systems[system_index].buffer_set.release_storage(NULL);
        }
        g_physical_memory_allocation.deallocate(
            m_buffer,
            __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
            89);
        m_buffer = NULL;
        m_buffer_length = 0;
        m_initialized = false;
    }
}

void c_saved_film_scratch_memory::update(void)
{
}

c_saved_film_scratch_memory::s_system_data * c_saved_film_scratch_memory::acquire(e_system system)
{
    s_system_data * system_data = try_and_acquire(system);
    assert_tag_debug_untracked_jul_11_2011(109, system_data);
    return system_data;
}

c_saved_film_scratch_memory::s_system_data * c_saved_film_scratch_memory::try_and_acquire(e_system system)
{
    s_system_data * system_data = NULL;
    if (m_initialized)
    {
        if (m_systems[system].state == _system_state_acquired)
        {
            m_systems[system].storage = m_buffer;
            m_systems[system].buffer_length = m_buffer_length;
            m_systems[system].reference_count++;
            system_data = &m_systems[system];
        }
        else
        {
            bool in_use = false;
            for (long system_index = 0; system_index < k_system_count; system_index++)
            {
                if (m_systems[system_index].state != _system_state_none)
                {
                    in_use = true;
                    break;
                }
            }
            if (!in_use)
            {
                m_systems[system].storage = m_buffer;
                m_systems[system].buffer_length = m_buffer_length;
                assert_tag_debug_untracked_jul_11_2011(147, m_systems[system].reference_count == 0);
                m_systems[system].reference_count = 1;
                m_systems[system].state = _system_state_acquired;
                system_data = &m_systems[system];
            }
        }
    }
    return system_data;
}

void c_saved_film_scratch_memory::release(e_system system)
{
    assert_tag_debug_untracked_jul_11_2011(161, m_systems[system].state == _system_state_acquired);
    m_systems[system].reference_count--;
    if (m_systems[system].reference_count == 0)
    {
        m_systems[system].state = _system_state_none;
    }
}

void c_saved_film_scratch_memory::block_until_not_busy(void)
{
    for (long system_index = 0; system_index < k_system_count; system_index++)
    {
        m_systems[system_index].buffer_set.block_until_not_busy();
    }
}

/* ---------- private code */
