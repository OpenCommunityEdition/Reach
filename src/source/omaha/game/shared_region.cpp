#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\shared_region.cpp"

/* ---------- headers */

#include "omaha\game\shared_region.h"

#include "omaha\cache\physical_memory_map.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cache\restricted_memory_section.h"
#include "omaha\cseries\cseries.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

void * g_restricted_global_shared_memory;
void * g_restricted_global_audio_memory;
c_restricted_section g_restricted_global_shared_memory_section;
c_restricted_section g_restricted_global_shared_memory_mirror_sections[k_restricted_global_shared_memory_mirror_count];
c_restricted_section g_restricted_global_audio_memory_section;

/* ---------- public code */

void shared_region_initialize(void)
{
    g_restricted_global_shared_memory = _physical_memory_malloc(_memory_stage_game_initialize, "shared region data", k_restricted_global_shared_memory_size * (k_restricted_global_shared_memory_mirror_count + 1), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 48);

    g_restricted_global_shared_memory_section.initialize(g_restricted_global_shared_memory, k_restricted_global_shared_memory_size, _critical_section_global_shared_section, static_cast<e_synchronization_semaphore>(NONE));
    g_restricted_global_shared_memory_mirror_sections[0].initialize(offset_pointer(g_restricted_global_shared_memory, k_restricted_global_shared_memory_size), k_restricted_global_shared_memory_size, _critical_section_global_shared_mirror0, static_cast<e_synchronization_semaphore>(NONE));
    g_restricted_global_shared_memory_mirror_sections[1].initialize(offset_pointer(g_restricted_global_shared_memory, k_restricted_global_shared_memory_size * 2), k_restricted_global_shared_memory_size, _critical_section_global_shared_mirror1, static_cast<e_synchronization_semaphore>(NONE));

    restricted_region_create(k_global_shared_data_region, &g_restricted_global_shared_memory_section, _critical_section_global_shared_region, NULL);
    restricted_region_add_mirror(k_global_shared_data_region, &g_restricted_global_shared_memory_mirror_sections[0]);
    restricted_region_add_mirror(k_global_shared_data_region, &g_restricted_global_shared_memory_mirror_sections[1]);
    restricted_region_lock_primary(k_global_shared_data_region);
}

void shared_region_dispose(void)
{
    restricted_region_unlock_primary(k_global_shared_data_region);
    restricted_region_destroy(k_global_shared_data_region);

    if (g_restricted_global_shared_memory)
    {
        physical_memory_free(g_restricted_global_shared_memory);
        g_restricted_global_shared_memory = NULL;
    }
}

void audio_region_initialize(void)
{
    g_restricted_global_audio_memory = _physical_memory_malloc(_memory_stage_game_initialize, "audio region data", k_restricted_global_audio_memory_size, 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 102);

    g_restricted_global_audio_memory_section.initialize(g_restricted_global_audio_memory, k_restricted_global_audio_memory_size, _critical_section_global_audio_section, static_cast<e_synchronization_semaphore>(NONE));

    restricted_region_create(k_global_audio_data_region, &g_restricted_global_audio_memory_section, _critical_section_global_audio_region, NULL);
    restricted_region_lock_primary(k_global_audio_data_region);
}

void audio_region_dispose(void)
{
    restricted_region_destroy(k_global_audio_data_region);

    // $bug frees the shared region's memory instead of the audio region's
    if (g_restricted_global_shared_memory)
    {
        physical_memory_free(g_restricted_global_shared_memory);
        g_restricted_global_shared_memory = NULL;
    }
}

/* ---------- private code */

