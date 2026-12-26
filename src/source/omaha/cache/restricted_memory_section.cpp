#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\restricted_memory_section.cpp"
/* ---------- headers */

#include "omaha\cache\restricted_memory_section.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\platform\platform_memory_windows.h"
#include "omaha\cseries\cseries.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"

/* ---------- constants */

enum e_internal_flags
{
    _initialized = 0,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool address_is_aligned(unsigned long address, long alignment_bits);
extern unsigned long align_address(unsigned long address, long alignment_bits);

extern "C" void * __cdecl XMemSet(void * dest, int c, unsigned int count);

/* ---------- globals */

/* ---------- public code */

c_restricted_section::c_restricted_section(void) :
    m_internal_flags(0),
    m_protection(static_cast<e_memory_protection>(NONE)),
    m_external_write_lock(k_invalid_critical_section),
    m_external_read_lock(k_invalid_semaphore)
{
    m_address = NULL;
    m_size = 0;
    m_owner_thread = NONE;
}

c_restricted_section::~c_restricted_section(void)
{
}

void c_restricted_section::initialize(void * base_address, unsigned int size, e_critical_sections critical_section_id, e_synchronization_semaphore semaphore_id)
{
    assert_tag_debug_untracked_jul_11_2011(42, !initialized());
    assert_tag_debug_untracked_jul_11_2011(43, critical_section_id != NONE);
    assert_tag_debug_untracked_jul_11_2011(44, m_external_write_lock == k_invalid_critical_section);
    assert_tag_debug_untracked_jul_11_2011(45, m_external_read_lock == k_invalid_semaphore);
    assert_tag_debug_untracked_jul_11_2011(48, address_is_aligned((size_t)base_address, 5));
    assert_tag_debug_untracked_jul_11_2011(51, address_is_aligned(size, 5));

    m_external_write_lock = critical_section_id;
    m_external_read_lock = semaphore_id;
    if (m_external_read_lock != NONE)
    {
        m_lock.initialize_manual(g_omaha_critical_sections[m_external_write_lock], g_omaha_semaphores[m_external_read_lock]);
    }

    SET_FLAG(m_internal_flags, _initialized, true);
    m_address = base_address;
    m_size = size;
    m_protection = static_cast<e_memory_protection>(NONE);
    m_owner_thread = NONE;
}

bool c_restricted_section::initialized(void) const
{
    return TEST_BIT(m_internal_flags, _initialized);
}

void c_restricted_section::destroy(void)
{
    assert_tag_debug_untracked_jul_11_2011(72, initialized());
    assert_tag_debug_untracked_jul_11_2011(73, m_owner_thread == NONE);

    m_address = NULL;
    m_internal_flags = 0;
    m_size = 0;
    m_protection = static_cast<e_memory_protection>(NONE);
    m_owner_thread = NONE;
    if (m_external_read_lock != NONE)
    {
        m_lock.dispose();
    }
    m_external_write_lock = k_invalid_critical_section;
    m_external_read_lock = k_invalid_semaphore;
}

void c_restricted_section::set_protection_scheme(e_memory_protection protection_scheme)
{
    assert_tag_debug_untracked_jul_11_2011(92, initialized());

    if (m_address != NULL && m_size > 0 && m_protection != protection_scheme)
    {
        unsigned long page_aligned_memory = align_address(reinterpret_cast<unsigned long>(m_address), 16);
        unsigned int page_aligned_size = reinterpret_cast<unsigned long>(m_address) + m_size - page_aligned_memory;
        if (page_aligned_size >= k_physical_memory_page_size)
        {
            page_aligned_size = (static_cast<long>(page_aligned_size) >> 16) << 16;
            memory_set_protection(reinterpret_cast<void *>(page_aligned_memory), page_aligned_size, protection_scheme);
        }
        m_protection = protection_scheme;
    }
}

void c_restricted_section::erase(void)
{
    assert_tag_debug_untracked_jul_11_2011(124, initialized());
    assert_tag_debug_untracked_jul_11_2011(126, m_owner_thread == get_current_thread_index());

    if (m_address != NULL && m_size > 0)
    {
        XMemSet(m_address, 0xCD, m_size);
    }
}

void * c_restricted_section::lock(void)
{
    assert_tag_debug_untracked_jul_11_2011(139, m_address);
    assert_tag_debug_untracked_jul_11_2011(140, initialized());

    void * result = NULL;
    if (m_external_read_lock != k_invalid_semaphore)
    {
        m_lock.write_lock();
    }
    else
    {
        critical_section_enter_internal(g_omaha_critical_sections[m_external_write_lock], _critical_section_recursive_0);
    }
    m_owner_thread = get_current_thread_index();
    result = m_address;
    return result;
}

void * c_restricted_section::lock_read_only(void)
{
    assert_tag_debug_untracked_jul_11_2011(165, m_address);
    assert_tag_debug_untracked_jul_11_2011(166, initialized());

    void * result = NULL;
    if (m_external_read_lock != k_invalid_semaphore)
    {
        m_lock.read_lock();
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(180, "Read locks are invalid if a semaphore is unavailable");
    }
    result = m_address;
    return result;
}

void * c_restricted_section::try_and_lock(void)
{
    assert_tag_debug_untracked_jul_11_2011(190, m_address);
    assert_tag_debug_untracked_jul_11_2011(191, TEST_BIT(m_internal_flags, _initialized));

    void * result = NULL;
    if (m_external_read_lock != k_invalid_semaphore)
    {
        if (m_lock.write_try_and_lock())
        {
            m_owner_thread = get_current_thread_index();
            result = m_address;
        }
    }
    else
    {
        if (critical_section_try_and_enter_internal(g_omaha_critical_sections[m_external_write_lock]))
        {
            m_owner_thread = get_current_thread_index();
            result = m_address;
        }
    }
    return result;
}

void * c_restricted_section::try_and_lock_read_only(void)
{
    assert_tag_debug_untracked_jul_11_2011(220, m_address);
    assert_tag_debug_untracked_jul_11_2011(221, TEST_BIT(m_internal_flags, _initialized));

    void * result = NULL;
    if (m_external_read_lock != k_invalid_semaphore)
    {
        if (m_lock.read_try_and_lock())
        {
            result = m_address;
        }
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(237, "Read locks are invalid if a semaphore is unavailable");
    }
    return result;
}

void c_restricted_section::unlock(void)
{
    assert_tag_debug_untracked_jul_11_2011(246, m_address);
    assert_tag_debug_untracked_jul_11_2011(247, TEST_BIT(m_internal_flags, _initialized));
    assert_tag_debug_untracked_jul_11_2011(248, m_owner_thread == get_current_thread_index());

    m_owner_thread = NONE;
    if (m_external_read_lock != k_invalid_semaphore)
    {
        m_lock.write_unlock();
    }
    else
    {
        critical_section_leave_internal(g_omaha_critical_sections[m_external_write_lock], _critical_section_recursive_0);
    }
}

void c_restricted_section::unlock_read_only(void)
{
    assert_tag_debug_untracked_jul_11_2011(269, m_address);
    assert_tag_debug_untracked_jul_11_2011(270, TEST_BIT(m_internal_flags, _initialized));

    if (m_external_read_lock != k_invalid_semaphore)
    {
        m_lock.read_unlock();
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(282, "Read locks are invalid if a semaphore is unavailable");
    }
}

bool c_restricted_section::locked_for_current_thread(void) const
{
    return initialized() && m_owner_thread == get_current_thread_index();
}

/* ---------- private code */
