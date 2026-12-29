#ifndef __RESTRICTED_MEMORY_REGIONS_H__
#define __RESTRICTED_MEMORY_REGIONS_H__
#pragma once

/* ---------- headers */

#include "omaha\cache\restricted_memory.h"

#include "foundation\baselib\memory\allocation_interface.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\multithreading\threads.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#ifdef __RESTRICTED_MEMORY_REGIONS_H_USE_FORWARD_SLASH__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache/restricted_memory_regions.h"
#else
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cache\\restricted_memory_regions.h"
#endif

/* ---------- constants */

enum
{
    k_game_state_header_region = 0,
    k_game_state_update_region = 1,
    k_game_state_audio_region = 2,
    k_game_state_render_region = 3,
    k_game_state_shared_region = 4,
    k_game_state_update_film_persisted_region = 5,
    k_global_render_data_region = 6,
    k_global_shared_data_region = 7,
    k_global_audio_data_region = 8,
    k_total_restricted_memory_regions = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

extern char const * restricted_region_get_name(long index);
extern void restricted_memory_set_base_address(long index, void * address);
extern void * restricted_memory_get_address(long index, unsigned long offset);
extern bool restricted_region_valid(long index);
extern bool restricted_region_locked_for_current_thread(long index);
extern bool restricted_region_primary_locked_for_current_thread(long index);
extern bool restricted_region_mirror_locked_for_current_thread(long index);
extern bool restricted_region_aliased_for_current_thread(long index);
extern void restricted_region_create(long index, c_restricted_section * primary_section, e_critical_sections critical_section, c_restricted_memory_callbacks * callbacks);
extern void restricted_region_add_mirror(long index, c_restricted_section * mirror_section);
extern void restricted_region_destroy(long index);
extern unsigned int restricted_region_get_total_size(long index);
extern unsigned int restricted_region_get_sector_size(long index);
extern long restricted_region_get_mirror_count(long index);
extern bool restricted_region_publish_to_mirror(long index);
extern bool restricted_region_publish_to_mirror_blocking(long index);
extern void restricted_region_reset_mirrors(long index);
extern long restricted_region_add_member(long index, char const * name, char const * file, unsigned int size, long alignment_bits, void (* tls_update_callback)(void *), void (* primary_update_callback)(void *), void (* mirror_update_callback)(void *));
extern void restricted_region_free_member(long index, long member_index);
extern unsigned long restricted_region_get_member_offset(long index, long member_index);
extern void * restricted_region_get_member_address(long index, long member_index);
extern void restricted_region_clear_membership(long index);
extern void restricted_region_lock_primary(long index);
extern bool restricted_region_try_and_lock_primary(long index);
extern void restricted_region_lock_primary_read_only(long index);
extern bool restricted_region_try_and_lock_primary_read_only(long index);
extern void restricted_region_unlock_primary_read_only(long index);
extern bool restricted_region_lock_mirror(long index);
extern bool restricted_region_try_and_lock_mirror(long index);
extern void restricted_region_unlock_primary(long index);
extern void restricted_region_allow_mirror_aliasing(long index);
extern void restricted_region_block_mirror_aliasing(long index);
extern void restricted_region_unlock_mirror(long index);
extern bool restricted_region_lock_mirror_read_only(long index);
extern bool restricted_region_try_and_lock_mirror_read_only(long index);
extern void restricted_region_unlock_mirror_read_only(long index);
extern void restricted_region_handle_gamestate_load(long index);
extern bool restricted_region_validate_address(long index, void const * address);
extern long restricted_region_find_address(void const * address);
extern void restricted_region_handle_crash_of_current_thread(void);
extern bool restricted_region_wait_for_available_mirror(long index, unsigned long timeout_ms);
extern bool restricted_region_wait_for_new_write_mirror(long index, unsigned long timeout_ms);
extern void restricted_region_begin_primary_aliasing(long index);
extern void restricted_region_begin_aliasing_unprotected(long index);
extern void restricted_region_end_primary_aliasing(long index);
extern void restricted_region_add_primary_alias(long index);
extern void restricted_region_remove_primary_alias(long index);
extern void restricted_region_begin_mirror_aliasing(long index);
extern void restricted_region_begin_mirror_aliasing_unprotected(long index);
extern void restricted_region_end_mirror_aliasing(long index);
extern void restricted_region_add_mirror_alias(long index);
extern void restricted_region_remove_mirror_alias(long index);

/* ---------- globals */

extern c_restricted_memory g_restricted_regions[k_total_restricted_memory_regions];
extern char const * g_restricted_region_names[k_total_restricted_memory_regions];
extern __declspec(thread) bool g_restricted_alias[k_total_restricted_memory_regions];
extern __declspec(thread) void * g_restricted_address[k_total_restricted_memory_regions];

/* ---------- public code */


template<long k_region_index, void (*k_primary_update)(void *), void (*k_mirror_update)(void *), void (*k_tls_update)(void *)>
class t_restricted_allocation_manager : public c_allocation_interface
{
public:
    t_restricted_allocation_manager(void) :
        m_member_index(-1),
        m_thread_id(-1)
    {
    }

    ~t_restricted_allocation_manager(void)
    {
    }

    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name)
    {
        return reserve_memory(name, group, size, 0);
    }

    virtual void deallocate(void * ptr, char const * file, long line)
    {
        free_memory();
    }

    void * reserve_memory(char const * name, char const * file, unsigned int size, long alignment_bits)
    {
#line 177
        assert_tag_debug_untracked_jul_11_2011(177, !valid());
        m_member_index = restricted_region_add_member(k_region_index, name, file, size, alignment_bits, k_tls_update, k_primary_update, k_mirror_update);
        m_thread_id = get_current_thread_index();
        return restricted_region_get_member_address(k_region_index, m_member_index);
    }

    void free_memory(void)
    {
#line 186
        assert_tag_debug_untracked_jul_11_2011(186, valid());
        assert_tag_debug_untracked_jul_11_2011(187, m_thread_id== get_current_thread_index());
        k_tls_update(NULL);
        restricted_region_free_member(k_region_index, m_member_index);
    }

    bool valid(void) const
    {
        return m_member_index != NONE && m_thread_id != NONE;
    }

private:
    long m_member_index;
    long m_thread_id;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __RESTRICTED_MEMORY_REGIONS_H__
