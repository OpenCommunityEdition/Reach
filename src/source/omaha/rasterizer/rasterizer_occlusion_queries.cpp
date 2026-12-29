/* ---------- headers */

#include "omaha\rasterizer\rasterizer_occlusion_queries.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "graphicslib\render_globals.h"
#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_instance_occlusion.h"
#include "omaha\rasterizer\rasterizer_primitives.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_occlusion_queries.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_occlusion_query_globals g_occlusion_query_globals;

/* ---------- public code */

void rasterizer_occlusion_initialize(void)
{
    for (long player_window_index = 0; player_window_index < MAXIMUM_PLAYER_WINDOWS; player_window_index++)
    {
        t_occlusion_query_hash_table * cache = &g_occlusion_query_globals.query_cache[player_window_index];
        cache->clear_all();
        for (long query_index = 0; query_index < k_occlusion_query_cache_size; query_index++)
        {
            s_occlusion_query * query = cache->get_element(query_index);
            c_rasterizer::get_device()->CreateQueryTiled(D3DQUERYTYPE_OCCLUSION, k_occlusion_query_tile_count, &query->d3d_query);
        }
    }
    rasterizer_occlusion_window_reset();
    rasterizer_instance_occlusion_initialize();
}

void rasterizer_occlusion_dispose(void)
{
    rasterizer_instance_occlusion_dispose();
    for (long player_window_index = 0; player_window_index < MAXIMUM_PLAYER_WINDOWS; player_window_index++)
    {
        for (long query_index = 0; query_index < k_occlusion_query_cache_size; query_index++)
        {
            s_occlusion_query * query = g_occlusion_query_globals.query_cache[player_window_index].get_element(query_index);
            if (query->d3d_query != NULL)
            {
                query->d3d_query->Release();
                query->d3d_query = NULL;
            }
        }
        g_occlusion_query_globals.query_cache[player_window_index].clear_all();
    }
}

void rasterizer_occlusion_window_reset(void)
{
    g_occlusion_query_globals.next_survey_index = 0;
}

long rasterizer_occlusion_submit(
    e_occlusion_query_types query_type,
    long flags,
    long key_a,
    long key_b,
    long player_window_index,
    void (* callback)(long))
{
    assert_tag_debug_untracked_jul_11_2011(154, player_window_index>=0 && player_window_index<MAXIMUM_PLAYER_WINDOWS);
    long cache_index;
    if (rasterizer_occlusion_begin(query_type, flags, key_a, key_b, player_window_index, &cache_index))
    {
        callback(key_a);
        rasterizer_occlusion_end(flags, player_window_index, cache_index);
    }
    return cache_index;
}

bool rasterizer_occlusion_begin(
    e_occlusion_query_types query_type,
    long flags,
    long key_a,
    long key_b,
    long player_window_index,
    long * out_cache_index)
{
    bool result = true;
    occlusion_profile_get()->misc_total_queries++;
    assert_tag_debug_untracked_jul_11_2011(181, player_window_index>=0 && player_window_index<MAXIMUM_PLAYER_WINDOWS);
    *out_cache_index = rasterizer_occlusion_find_or_create_cache_entry(player_window_index, query_type, key_a, key_b);
    if (*out_cache_index != NONE)
    {
        t_occlusion_query_hash_table * cache = &g_occlusion_query_globals.query_cache[player_window_index];
        s_occlusion_query * query = cache->get_element(*out_cache_index);
        if (flags & 1)
        {
            if (!query->issued)
            {
                query->d3d_query->Issue(D3DISSUE_BEGIN);
                query->issued = true;
                query->issue_frame_index = c_render_globals::get_frame_index();
            }
            else
            {
                result = false;
            }
        }
        if (flags & 2)
        {
            query->conditional_survey_index = NONE;
            if (g_occlusion_query_globals.next_survey_index <= k_occlusion_conditional_survey_max)
            {
                query->conditional_survey_index = g_occlusion_query_globals.next_survey_index;
                g_occlusion_query_globals.next_survey_index++;
                unsigned long survey_flags = (flags & 4) ? 0 : D3DSURVEYBEGIN_CULLGEOMETRY;
                c_rasterizer::get_device()->BeginConditionalSurvey(query->conditional_survey_index, survey_flags);
            }
        }
    }
    return result;
}

long rasterizer_occlusion_find_or_create_cache_entry(
    long player_window_index,
    long query_type,
    long key_a,
    long key_b)
{
    assert_tag_debug_untracked_jul_11_2011(117, player_window_index>=0 && player_window_index<MAXIMUM_PLAYER_WINDOWS);
    t_occlusion_query_hash_table * cache = &g_occlusion_query_globals.query_cache[player_window_index];
    long index = cache->find_entry(query_type, key_a, key_b);
    if (index == NONE)
    {
        index = cache->add_entry(query_type, key_a, key_b);
        if (index != NONE)
        {
            s_occlusion_query * query = cache->get_element(index);
            query->issue_frame_index = 0;
            query->issued = false;
            query->pixels_visible = 0;
            query->result_valid = false;
            query->conditional_survey_index = NONE;
            occlusion_profile_get()->misc_entry_created++;
        }
        else
        {
            occlusion_profile_get()->misc_entry_failed++;
        }
    }
    occlusion_profile_get()->misc_cache_lookups++;
    return index;
}

void rasterizer_occlusion_end(long flags, long player_window_index, long cache_index)
{
    assert_tag_debug_untracked_jul_11_2011(230, player_window_index>=0 && player_window_index<MAXIMUM_PLAYER_WINDOWS);
    if (cache_index != NONE)
    {
        t_occlusion_query_hash_table * cache = &g_occlusion_query_globals.query_cache[player_window_index];
        s_occlusion_query * query = cache->get_element(cache_index);
        if (flags & 1)
        {
            query->d3d_query->Issue(D3DISSUE_END);
        }
        if (flags & 2)
        {
            if (query->conditional_survey_index >= 0 && query->conditional_survey_index <= k_occlusion_conditional_survey_max)
            {
                c_rasterizer::get_device()->EndConditionalSurvey(0);
            }
        }
    }
}

long rasterizer_occlusions_retrieve(long player_window_index, unsigned long type_mask, bool expire_old_entries)
{
    long total_pixels = 0;
    long current_frame_index = c_render_globals::get_frame_index();
    t_occlusion_query_hash_table * cache = &g_occlusion_query_globals.query_cache[player_window_index];
    for (long index = cache->iterator_next(NONE); index != NONE; index = cache->iterator_next(index))
    {
        long key_type;
        long key_a;
        long key_b;
        cache->get_index_keys(index, &key_type, &key_b, &key_a);
        if ((type_mask & (1 << key_type)) != 0)
        {
            s_occlusion_query * query = cache->get_element(index);
            unsigned long query_data[4];
            if (query->issued)
            {
                HRESULT hr = query->d3d_query->GetData(query_data, sizeof(query_data), 0);
                switch (hr)
                {
                case S_FALSE:
                    query->issued = true;
                    break;
                case S_OK:
                    {
                        query->issued = false;
                        long pixels = query_data[0];
                        query->pixels_visible = pixels;
                        query->result_valid = true;
                        total_pixels += pixels;
                    }
                    break;
                default:
                    query->d3d_query->Release();
                    query->d3d_query = NULL;
                    c_rasterizer::get_device()->CreateQueryTiled(D3DQUERYTYPE_OCCLUSION, k_occlusion_query_tile_count, &query->d3d_query);
                    break;
                }
            }
            if (expire_old_entries && current_frame_index - query->issue_frame_index > k_occlusion_query_expire_frames)
            {
                cache->remove_entry(index);
                occlusion_profile_get()->misc_entries_retired++;
            }
        }
    }
    return total_pixels;
}

bool rasterizer_occlusions_get_result(
    e_occlusion_query_types query_type,
    long key_a,
    long key_b,
    long player_window_index,
    long * out_pixels,
    long * out_survey_index)
{
    assert_tag_debug_untracked_jul_11_2011(335, player_window_index>=0 && player_window_index<MAXIMUM_PLAYER_WINDOWS);
    long index;
    bool valid;
    t_occlusion_query_hash_table * cache = &g_occlusion_query_globals.query_cache[player_window_index];
    valid = false;
    index = cache->find_entry(query_type, key_a, key_b);
    *out_survey_index = NONE;
    *out_pixels = 0;
    if (index != NONE)
    {
        s_occlusion_query * query = cache->get_element(index);
        if (query->result_valid)
        {
            valid = true;
            *out_pixels = query->pixels_visible;
            if (query->pixels_visible > 0)
            {
                occlusion_profile_get()->misc_visible++;
            }
            else
            {
                occlusion_profile_get()->misc_occluded++;
            }
        }
        if (query->conditional_survey_index != -1)
        {
            *out_survey_index = query->conditional_survey_index;
            valid = true;
        }
        if (valid)
        {
            occlusion_profile_get()->misc_complete++;
        }
        else
        {
            occlusion_profile_get()->misc_not_complete++;
        }
    }
    else
    {
        occlusion_profile_get()->misc_no_cache_entry++;
    }
    occlusion_profile_get()->misc_total_tests++;
    return valid;
}

bool rasterizer_occlusion_try_and_delete_entry(
    e_occlusion_query_types query_type,
    long key_a,
    long key_b,
    long player_window_index)
{
    long index;
    bool removed = false;
    t_occlusion_query_hash_table * cache;
    assert_tag_debug_untracked_jul_11_2011(397, player_window_index>=0 && player_window_index<MAXIMUM_PLAYER_WINDOWS);
    cache = &g_occlusion_query_globals.query_cache[player_window_index];
    index = cache->find_entry(query_type, key_a, key_b);
    if (index != NONE)
    {
        cache->remove_entry(index);
        removed = true;
    }
    return removed;
}

void s_occlusion_profile::display(char * buffer, long buffer_size)
{
    float inv_instance_total_tests = (instance_total_tests != 0) ? (1.0f / static_cast<float>(instance_total_tests)) : 0.0f;
    csnzappendf(buffer, buffer_size, "|n");
    csnzappendf(buffer, buffer_size, "Occlusion:|n");
    csnzappendf(buffer, buffer_size, "     Queries (issued this frame):|n");
    csnzappendf(buffer, buffer_size, "                              misc        instance|n");
    csnzappendf(buffer, buffer_size, "          Total:              %4d        %4d|n", misc_total_queries, instance_total_queries);
    csnzappendf(buffer, buffer_size, "          Cache Lookups:      %4d        %4d|n", misc_cache_lookups, instance_cache_lookups);
    csnzappendf(buffer, buffer_size, "            Entry Created:    %4d        %4d|n", misc_entry_created, instance_entry_created);
    csnzappendf(buffer, buffer_size, "            Entry Failed:     %4d        %4d|n", misc_entry_failed, instance_entry_failed);
    csnzappendf(buffer, buffer_size, "          Queries Rendered:               %4d|n", instance_queries_rendered);
    csnzappendf(buffer, buffer_size, "          Entries Retired:    %4d        %4d|n", misc_entries_retired, instance_entries_retired);
    csnzappendf(buffer, buffer_size, "          Collisions:         %4d        %4d|n", 0, instance_collisions);
    csnzappendf(buffer, buffer_size, "          Optimizations:      %4d        %4d|n", 0, instance_optimizations);
    unsigned long cache_count = get_instance_occlusion_cache_count();
    unsigned long instance_tombstone_count = get_instance_occlusion_tombstone_count();
    unsigned long stopper_count = get_instance_occlusion_stopper_count();
    csnzappendf(buffer, buffer_size, "          Active Entries:     %4d        %4d (%4d tombstones, %4d stoppers)|n", 0, cache_count, instance_tombstone_count, stopper_count);
    csnzappendf(buffer, buffer_size, "|n");
    csnzappendf(buffer, buffer_size, "     Results (results from last frame):|n");
    csnzappendf(buffer, buffer_size, "          Total Tests:        %4d        %4d|n", misc_total_tests, instance_total_tests);
    csnzappendf(buffer, buffer_size, "            No Cache Entry:   %4d        %4d (%2.2f%%)|n", misc_no_cache_entry, instance_no_cache_entry, 100.0f * static_cast<float>(instance_no_cache_entry) * inv_instance_total_tests);
    csnzappendf(buffer, buffer_size, "            Not Complete:     %4d        %4d (%2.2f%%)|n", misc_not_complete, instance_not_complete, 100.0f * static_cast<float>(instance_not_complete) * inv_instance_total_tests);
    csnzappendf(buffer, buffer_size, "            Complete:         %4d        %4d|n", misc_complete, instance_complete);
    csnzappendf(buffer, buffer_size, "              Visible:        %4d        %4d (%2.2f%%)|n", misc_visible, instance_visible, 100.0f * static_cast<float>(instance_visible) * inv_instance_total_tests);
    csnzappendf(buffer, buffer_size, "              Occluded:       %4d        %4d (%2.2f%%)|n", misc_occluded, instance_occluded, 100.0f * static_cast<float>(instance_occluded) * inv_instance_total_tests);
    csnzappendf(
        buffer,
        buffer_size,
        "              Other:          %4d        %4d (%2.2f%%)|n",
        misc_complete - misc_occluded - misc_visible,
        instance_complete - instance_occluded - instance_visible,
        100.0f * static_cast<float>(instance_complete - instance_occluded - instance_visible) * inv_instance_total_tests);
    csnzappendf(buffer, buffer_size, "          Total Culled:                   %4d|n", instance_total_culled);
    csnzappendf(buffer, buffer_size, "            Too Close:                    %4d|n", instance_too_close);
    csnzappendf(buffer, buffer_size, "|n");
    csnzappendf(buffer, buffer_size, "     Instance Frame Skip Counter:|n");
    csnzappendf(buffer, buffer_size, "          Counters Found:     %4d|n", instance_skip_counters_found);
    csnzappendf(buffer, buffer_size, "            Expired:          %4d|n", instance_skip_expired);
    csnzappendf(buffer, buffer_size, "            Skipping:         %4d|n", instance_skip_counters_found - instance_skip_expired);
    csnzappendf(
        buffer,
        buffer_size,
        "            Remaining Frames: %2.2f|n",
        static_cast<float>(instance_skip_remaining_frames) / static_cast<float>(instance_skip_counters_found - instance_skip_expired));
    csnzappendf(
        buffer,
        buffer_size,
        "            New Skip Frames:  %2.2f|n",
        static_cast<float>(instance_skip_new_frames) / static_cast<float>(instance_skip_expired));
}

s_occlusion_profile * occlusion_profile_get(void)
{
    return &g_occlusion_query_globals.profile;
}

void s_occlusion_profile::clear(void)
{
    memset(this, 0, sizeof(s_occlusion_profile));
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
