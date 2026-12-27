/* ---------- headers */

#include "omaha\tag_files\tag_resource_cache_thread_lock.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\multithreading\synchronization_spasm.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_resource_cache_thread_lock.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_tag_resource_cache_file_access_cache * c_tag_resource_cache_thread_lock_lock_freeish::acquire_access_cache(void) volatile
{
    c_tag_resource_cache_file_access_cache * access_cache = NULL;
    const_cast<c_read_write_lock *>(&m_read_write_lock)->read_lock();
    {
        c_critical_section_scope publish_lock(
            _critical_section_tag_resource_cache_thread_lock_publish == k_invalid_critical_section
                ? g_omaha_invalid_critical_section
                : g_omaha_critical_sections[_critical_section_tag_resource_cache_thread_lock_publish]);

        c_synchronized_access_cache volatile * synchronized_access_cache = m_active_access_cache.peek();
        if (synchronized_access_cache != NULL)
        {
            access_cache = synchronized_access_cache->acquire();
            assert_tag_debug_untracked_jul_11_2011(126, access_cache);
        }
    }

    return access_cache;
}

void c_tag_resource_cache_thread_lock_lock_freeish::release_access_cache_access(
    c_tag_resource_cache_file_access_cache * access_cache,
    bool allocate_dpc) volatile
{
    if (access_cache != NULL && allocate_dpc)
    {
        c_synchronized_access_cache volatile * synchronized_access_cache = get_owned_access_cache(access_cache);
        synchronized_access_cache->allocate_dpc_event();
    }
}

void c_tag_resource_cache_thread_lock_lock_freeish::release_access_cache(
    c_tag_resource_cache_file_access_cache * access_cache) volatile
{
    if (access_cache != NULL)
    {
        c_synchronized_access_cache volatile * synchronized_access_cache = get_owned_access_cache(access_cache);
        release_access_cache_internal(synchronized_access_cache);
    }

    const_cast<c_read_write_lock *>(&m_read_write_lock)->read_unlock();
}

void c_tag_resource_cache_thread_lock_lock_freeish::release_access_cache_internal(
    c_synchronized_access_cache volatile * synchronized_access_cache) volatile
{
    if (synchronized_access_cache != NULL)
    {
        s_access_cache_available_event * on_release_event = synchronized_access_cache->release();
        if (on_release_event != NULL)
        {
            fire_on_release_event(on_release_event);
        }
    }
}

void c_tag_resource_cache_thread_lock_lock_freeish::initialize(void)
{
    m_blocking_update = false;
    m_read_write_lock.initialize_manual(
        g_omaha_critical_sections[_critical_section_tag_resource_cache_thread_lock_rw],
        g_omaha_semaphores[_synchronization_semaphore_tag_resource_cache_thread_lock]);
    m_available_access_caches.initialize();
    m_on_release_events.initialize();
}

void c_tag_resource_cache_thread_lock_lock_freeish::dispose(void)
{
}

void c_tag_resource_cache_thread_lock_lock_freeish::allocate_storage(
    unsigned long entry_count,
    c_allocation_interface * allocator)
{
    assert_tag_debug_untracked_jul_11_2011(214, m_published_cache_count.unlocked());

    for (long access_cache_index = 0; access_cache_index < m_access_cache_storage.get_count(); access_cache_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(218, m_access_cache_storage[access_cache_index].unlocked());
        reinterpret_cast<c_tag_resource_cache_file_access_cache *>(&m_access_cache_storage[access_cache_index])->allocate_storage(entry_count, allocator);
    }
}

void c_tag_resource_cache_thread_lock_lock_freeish::initialize_for_new_map(
    unsigned long entry_count,
    c_allocation_interface * allocator)
{
    assert_tag_debug_untracked_jul_11_2011(229, m_published_cache_count.unlocked());

    m_available_access_caches.reset();
    m_on_release_events.reset();

    for (long access_cache_index = 0; access_cache_index < m_access_cache_storage.get_count(); access_cache_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(237, m_access_cache_storage[access_cache_index].unlocked());
        reinterpret_cast<c_tag_resource_cache_file_access_cache *>(&m_access_cache_storage[access_cache_index])->initialize(entry_count, allocator);
        m_published_cache_count.acquire();
        release_unlocked_access_cache(reinterpret_cast<c_tag_resource_cache_file_access_cache *>(&m_access_cache_storage[access_cache_index]));
    }
}

void c_tag_resource_cache_thread_lock_lock_freeish::free_storage(void)
{
    for (long access_cache_index = 0; access_cache_index < m_access_cache_storage.get_count(); access_cache_index++)
    {
        reinterpret_cast<c_tag_resource_cache_file_access_cache *>(&m_access_cache_storage[access_cache_index])->free_storage();
    }
}

void c_tag_resource_cache_thread_lock_lock_freeish::dispose_from_old_map(void)
{
    verify_safe_to_dispose();

    for (long access_cache_index = 0; access_cache_index < m_access_cache_storage.get_count(); access_cache_index++)
    {
        reinterpret_cast<c_tag_resource_cache_file_access_cache *>(&m_access_cache_storage[access_cache_index])->dispose();
    }
}

void c_tag_resource_cache_thread_lock_lock_freeish::verify_safe_to_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(278, m_published_cache_count.unlocked());
}

void c_tag_resource_cache_thread_lock_lock_freeish::lock_for_async_update(void)
{
}

void c_tag_resource_cache_thread_lock_lock_freeish::unlock_for_async_update(void)
{
}

bool c_tag_resource_cache_thread_lock_lock_freeish::can_update(void)
{
    return m_blocking_update || m_published_cache_count.unlocked();
}

void c_tag_resource_cache_thread_lock_lock_freeish::lock_for_blocking_update(void)
{
    assert_tag_debug_untracked_jul_11_2011(304, !m_blocking_update);
    m_read_write_lock.write_lock();
    m_blocking_update = true;
}

void c_tag_resource_cache_thread_lock_lock_freeish::unlock_for_blocking_update(void)
{
    assert_tag_debug_untracked_jul_11_2011(314, m_blocking_update);
    m_read_write_lock.write_unlock();
    m_blocking_update = false;
}

bool c_tag_resource_cache_thread_lock_lock_freeish::any_unlocked_access_cache(bool wait_blocking)
{
    bool any_unlocked = can_dequeue_access_cache(&m_on_release_events, wait_blocking);
    return any_unlocked;
}

c_tag_resource_cache_file_access_cache * c_tag_resource_cache_thread_lock_lock_freeish::acquire_unlocked_access_cache(bool wait_blocking)
{
    c_tag_resource_cache_file_access_cache * access_cache = reinterpret_cast<c_tag_resource_cache_file_access_cache *>(dequeue_access_cache(&m_on_release_events, wait_blocking));
    return access_cache;
}

void c_tag_resource_cache_thread_lock_lock_freeish::release_unlocked_access_cache(
    c_tag_resource_cache_file_access_cache * access_cache)
{
    c_synchronized_access_cache * synchronized_access_cache = get_owned_access_cache(access_cache);
    synchronized_access_cache->reset();
    queue_access_cache(synchronized_access_cache, &m_available_access_caches);
    m_published_cache_count.release();
}

c_tag_resource_cache_file_access_cache * c_tag_resource_cache_thread_lock_lock_freeish::get_available_access_cache(void)
{
    c_tag_resource_cache_file_access_cache * access_cache = reinterpret_cast<c_tag_resource_cache_file_access_cache *>(dequeue_access_cache(&m_available_access_caches, false));
    return access_cache;
}

void c_tag_resource_cache_thread_lock_lock_freeish::publish_access_cache(
    c_tag_resource_cache_file_access_cache * access_cache)
{
    assert_tag_debug_untracked_jul_11_2011(360, access_cache);

    c_synchronized_access_cache * synchronized_access_cache = get_owned_access_cache(access_cache);
    assert_tag_debug_untracked_jul_11_2011(363, synchronized_access_cache);
    assert_tag_debug_untracked_jul_11_2011(364, synchronized_access_cache->unlocked());

    s_access_cache_available_event * on_release_event = allocate_on_release_event(synchronized_access_cache);
    synchronized_access_cache->acquire_for_publishing(on_release_event);
    m_published_cache_count.acquire();

    {
        c_critical_section_scope publish_lock(
            _critical_section_tag_resource_cache_thread_lock_publish == k_invalid_critical_section
                ? g_omaha_invalid_critical_section
                : g_omaha_critical_sections[_critical_section_tag_resource_cache_thread_lock_publish]);
        c_synchronized_access_cache * previous_access_cache = m_active_access_cache.set(synchronized_access_cache);
        assert_tag_debug_untracked_jul_11_2011(375, synchronized_access_cache!=previous_access_cache);
        release_access_cache_internal(previous_access_cache);
    }
}

long c_tag_resource_cache_thread_lock_lock_freeish::get_access_cache_count(void) const
{
    return m_access_cache_storage.get_count();
}

void c_tag_resource_cache_thread_lock_lock_freeish::flush_all_access_caches(void)
{
    c_synchronized_access_cache * previous_access_cache = m_active_access_cache.set(NULL);
    release_access_cache_internal(previous_access_cache);
}

c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache volatile * c_tag_resource_cache_thread_lock_lock_freeish::get_owned_access_cache(
    c_tag_resource_cache_file_access_cache * access_cache) volatile
{
    return const_cast<c_tag_resource_cache_thread_lock_lock_freeish *>(this)->get_owned_access_cache(access_cache);
}

c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache * c_tag_resource_cache_thread_lock_lock_freeish::get_owned_access_cache(
    c_tag_resource_cache_file_access_cache * access_cache)
{
    c_synchronized_access_cache * synchronized_access_cache = NULL;

    assert_tag_debug_untracked_jul_11_2011(425, access_cache==NULL || ITERATOR_IN_RANGE(access_cache, (void *)m_access_cache_storage.begin(), (void *)m_access_cache_storage.end()));

    if (access_cache != NULL)
    {
        for (long access_cache_index = 0; access_cache_index < m_access_cache_storage.get_count(); access_cache_index++)
        {
            c_synchronized_access_cache * candidate = &m_access_cache_storage[access_cache_index];
            if (candidate == reinterpret_cast<c_synchronized_access_cache *>(access_cache))
            {
                synchronized_access_cache = candidate;
                break;
            }
        }

        vassert_tag_debug_untracked_jul_11_2011(441, synchronized_access_cache != NULL, c_string_builder("%p isn't a valid access cache!", access_cache));
    }

    return synchronized_access_cache;
}

c_tag_resource_cache_thread_lock_lock_freeish::s_access_cache_available_event * c_tag_resource_cache_thread_lock_lock_freeish::allocate_on_release_event(
    c_synchronized_access_cache * synchronized_access_cache)
{
    s_access_cache_available_event * on_release_event = m_on_release_events.try_to_allocate_event();
    vassert_tag_debug_untracked_jul_11_2011(451, on_release_event != NULL, "if we cannot allocate an on_release_event then dpc stuff will go boom!");
    on_release_event->threaded_access_cache = synchronized_access_cache;
    return on_release_event;
}

void c_tag_resource_cache_thread_lock_lock_freeish::fire_on_release_event(
    s_access_cache_available_event * on_release_event) volatile
{
    assert_tag_debug_untracked_jul_11_2011(461, on_release_event->threaded_access_cache);
    assert_tag_debug_untracked_jul_11_2011(462, on_release_event->threaded_access_cache->unlocked());
    const_cast<t_event_queue<s_access_cache_available_event, 3> *>(&m_on_release_events)->queue_event(on_release_event);
}

void c_tag_resource_cache_thread_lock_lock_freeish::queue_access_cache(
    c_synchronized_access_cache * synchronized_access_cache,
    t_event_queue<s_access_cache_available_event, 3> volatile * queue)
{
    s_access_cache_available_event * event = const_cast<t_event_queue<s_access_cache_available_event, 3> *>(queue)->try_to_allocate_event();
    vassert_tag_debug_untracked_jul_11_2011(475, event != NULL, "ran out of free events for tag resource access cache???");
    event->threaded_access_cache = synchronized_access_cache;
    const_cast<t_event_queue<s_access_cache_available_event, 3> *>(queue)->queue_event(event);
}

void c_tag_resource_cache_thread_lock_lock_freeish::set_dpc_event(long dpc_event) volatile
{
    __int64 packed_event = make_int64(dpc_event, 1);
    const_cast<c_interlocked_int64 *>(&m_dpc_event)->set(packed_event);
}

void c_tag_resource_cache_thread_lock_lock_freeish::get_dpc_event(
    long * out_dpc_event,
    bool * out_dpc_event_pending)
{
    assert_tag_debug_untracked_jul_11_2011(497, out_dpc_event);
    assert_tag_debug_untracked_jul_11_2011(498, out_dpc_event_pending);

    __int64 dpc_event = m_dpc_event.set(0);
    *out_dpc_event = extract_low_long(dpc_event);
    *out_dpc_event_pending = extract_high_long(dpc_event) != 0;
}

bool c_tag_resource_cache_thread_lock_lock_freeish::can_dequeue_access_cache(
    t_event_queue<s_access_cache_available_event, 3> * queue,
    bool wait_blocking)
{
    bool result = false;
    s_access_cache_available_event * top_event = queue->acquire_top_event();
    if (top_event != NULL)
    {
        result = top_event->threaded_access_cache->wait_on_dpc_event(wait_blocking);
        s_access_cache_available_event * next_event = queue->requeue_chain_top_event(top_event);
        assert_tag_debug_untracked_jul_11_2011(529, next_event==NULL);
    }

    return result;
}

c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache * c_tag_resource_cache_thread_lock_lock_freeish::dequeue_access_cache(
    t_event_queue<s_access_cache_available_event, 3> * queue,
    bool wait_blocking)
{
    c_synchronized_access_cache * result = NULL;
    s_access_cache_available_event * top_event = queue->acquire_top_event();
    if (top_event != NULL)
    {
        s_access_cache_available_event * next_event;
        if (top_event->threaded_access_cache->wait_on_dpc_event(wait_blocking))
        {
            result = top_event->threaded_access_cache;
            next_event = queue->release_chain_top_event(top_event);
        }
        else
        {
            next_event = queue->requeue_chain_top_event(top_event);
        }

        assert_tag_debug_untracked_jul_11_2011(568, next_event==NULL);
    }

    return result;
}

c_tag_resource_cache_file_access_cache * c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache::acquire(void) volatile
{
    long new_reference_count = m_reference_count.increment();
    vassert_tag_debug_untracked_jul_11_2011(578, new_reference_count > 1, "attempted to acquire an unlocked access cache!!");
    return const_cast<c_tag_resource_cache_file_access_cache *>(&m_access_cache);
}

void c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache::acquire_for_publishing(
    s_access_cache_available_event * on_release_event)
{
    assert_tag_debug_untracked_jul_11_2011(586, m_fire_me_on_release_event==NULL);
    assert_tag_debug_untracked_jul_11_2011(587, on_release_event->threaded_access_cache==this);
    m_fire_me_on_release_event = on_release_event;
    long new_reference_count = m_reference_count.increment();
    assert_tag_debug_untracked_jul_11_2011(591, new_reference_count==1);
}

void c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache::allocate_dpc_event(void) volatile
{
    const_cast<c_tag_resource_cache_dpc_event *>(&m_dpc_event)->allocate_dpc_event();
}

bool c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache::wait_on_dpc_event(bool wait_blocking)
{
    assert_tag_debug_untracked_jul_11_2011(607, unlocked());
    bool signaled = m_dpc_event.wait_on_dpc_event(wait_blocking);
    return signaled;
}

c_tag_resource_cache_thread_lock_lock_freeish::s_access_cache_available_event * c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache::release(void) volatile
{
    s_access_cache_available_event * on_release_event = NULL;
    long new_reference_count = m_reference_count.decrement();
    assert_tag_debug_untracked_jul_11_2011(620, new_reference_count>=0);
    if (new_reference_count == 0)
    {
        on_release_event = m_fire_me_on_release_event;
    }

    return on_release_event;
}

bool c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache::unlocked(void)
{
    return m_reference_count.peek() == 0;
}

void c_tag_resource_cache_thread_lock_lock_freeish::c_synchronized_access_cache::reset(void)
{
    assert_tag_debug_untracked_jul_11_2011(640, unlocked());
    m_fire_me_on_release_event = NULL;
    m_dpc_event.clear_dpc_event();
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
