/* ---------- headers */

#include "omaha\multithreading\synchronization_spasm.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_dependencies.h"
#include "foundation\baselib\multithreading\synchronization\synchronization_manager.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\multithreading\\synchronization_spasm.cpp"

/* ---------- constants */

static s_omaha_critical_section_definition const k_critical_section_definitions[k_critical_section_count] =
{
    { {"CS:Event Logs", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { _critical_section_block_detection, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Data Mine", 0, true, false, false, false}, false, false, false, false, true, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:D3D_Device", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Terminal", 0, false, false, false, false}, true, true, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Network Debug", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Render Toggle", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Event RW Lock", 0, false, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Header Region", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Header Section", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Update Region", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Update Section", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Audio Region", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Audio Section", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Render Region", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Render Section", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Shared Region", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Shared Section", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Shared Mirror0", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:GS Shared Mirror1", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:U-Film Region", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:U-Film Section", 0, false, true, false, false}, true, true, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:UI widgets", 0, true, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:UI memory", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:UI custom bitmaps", 0, true, false, false, false}, true, false, true, true, false, false, false, false, { _critical_section_ui_memory, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:User Content", 0, true, false, false, false}, true, false, true, true, true, false, false, false, { _critical_section_storage_devices, _critical_section_xoverlapped, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Levels", 0, true, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Autosave Queue", 0, true, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:XOverlapped", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { _critical_section_levels, _critical_section_xoverlapped_memory, _critical_section_ui_memory, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:XOverlapped Memory", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Game Engine", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Http Request Queue", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { _critical_section_lsp_manager, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:LSP Manager", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { _critical_section_xoverlapped, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Online files", 0, false, false, false, false}, true, false, true, true, true, false, false, false, { _critical_section_http_request_queue, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Telnet console", 0, false, false, false, false}, true, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Render Region", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Render Section", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Audio Region", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Audio Section", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Shared Region", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Shared Section", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Shared Mirror0", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:G-Shared Mirror1", 0, false, true, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Bink Prediction", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Bink Texture 0", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Bink Texture 1", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Bink Memory", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Font Cache", 0, true, false, false, false}, true, false, false, true, true, true, false, false, { _critical_section_ui_custom_bitmaps, _critical_section_ui_memory, _critical_section_levels, _critical_section_xoverlapped, _critical_section_simpro_graph_display, _critical_section_simpro_object_display, _critical_section_global_preferences, _critical_section_http_request_queue, _critical_section_web_cache }, { k_invalid_critical_section } },
    { {"CS:Sound Cache", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Tag Cache", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Partition Cache", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Disk Cache", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Test Cache", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Prof Display", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Prof Session", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Resource RW Lock", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Simple Resource Access RW Lock", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Resource Publish", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Remote Console", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Observer Updates", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Web Cache", 0, false, false, false, false}, true, false, true, true, true, true, false, false, { _critical_section_storage_devices, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Prof-Gather", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Prof-Register", 0, false, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Optional Cache", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Block Detection", 0, false, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:DSP-Radio", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Global Prefs", 0, true, false, false, false}, true, false, true, true, true, true, false, false, { _critical_section_ui_memory, _critical_section_levels, _critical_section_storage_devices, k_invalid_critical_section }, { _critical_section_font_cache, k_invalid_critical_section } },
    { {"CS:Debug Handle Tracking", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:SimPro Graph Display", 0, true, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:SimPro Object Display", 0, true, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:SimPri Display", 0, true, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Net Pollster", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Async Freelist 0", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Async Worklist 0", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Async Freelist 1", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Async Worklist 1", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Async Freelist 2", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Async Worklist 2", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Data Mine Buffer", 0, false, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Storage Devices", 0, false, false, false, false}, true, false, true, false, false, false, false, false, { _critical_section_xoverlapped, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Job Man 0", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Job Man 1", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Job Man 2", 0, true, false, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Levels DLC", 0, false, false, false, false}, true, false, true, true, false, false, false, false, { _critical_section_levels, _critical_section_user_content, k_invalid_critical_section }, { k_invalid_critical_section } },
    { {"CS:Damaged Media", 0, false, true, false, false}, false, false, false, false, false, false, false, false, { k_invalid_critical_section }, { k_invalid_critical_section } },
};

static s_mutex_definition const k_mutex_definitions[k_synchronization_mutex_count] =
{
    { "MTX:SampleDoNotUse", false },
};

static s_synchronization_event_definition const k_event_definitions[k_synchronization_event_count] =
{
    { "EV:CSeriesEvent", true, false, false },
    { "EV:UploadDebug", true, false, false },
    { "EV:NetworkDebug", true, false, false },
    { "EV:VBlankUpdate", false, false, false },
    { "EV:VBlankThrottle", false, false, false },
    { "EV:SoundRenderDeferredStart", false, false, false },
    { "EV:SoundRenderDeferredComplete", false, false, false },
    { "EV:WakeBlockDetectionThread", false, false, false },
};

static s_semaphore_definition const k_semaphore_definitions[k_synchronization_semaphore_count] =
{
    { "S4:AsyncWork0", 0, 128, true },
    { "S4:AsyncWork1", 0, 128, true },
    { "S4:AsyncWork2", 0, 128, true },
    { "S4:EventRW", 17, 17, false },
    { "S4:ResourceRW", 17, 17, false },
    { "S4:SRPublishRW", 17, 17, false },
    { "S4:GS Shared Mirror0", 17, 17, false },
    { "S4:GS Shared Mirror1", 17, 17, false },
    { "S4:Bink Memory", 0, 17, false },
    { "Work Unit Count0", 0, 4096, true },
    { "Work Unit Count1", 0, 4096, true },
};

static s_busy_wait_definition const k_busy_wait_definitions[k_synchronization_busy_wait_count] =
{
    { "BW:AsyncYield" },
    { "BW:VBlankThrottle" },
    { "BW:SharedMirror" },
    { "BW:AsyncTask" },
    { "BW:AsyncWork" },
    { "BW:FileCreate" },
    { "BW:FileRead" },
    { "BW:FileWrite" },
};

static s_omaha_virtual_guard_block_definition const k_virtual_guard_block_definitions[k_virtual_guard_block_count] =
{
    { {"VG:AsyncThread0"}, { _critical_section_profiler_register, _critical_section_online_files, _critical_section_xoverlapped, _critical_section_xoverlapped_memory, _critical_section_ui_custom_bitmaps, _critical_section_ui_memory, _critical_section_levels, _critical_section_levels_dlc, _critical_section_http_request_queue, _critical_section_lsp_manager }, { _critical_section_global_preferences, _critical_section_font_cache, _critical_section_web_cache, k_invalid_critical_section } },
    { {"VG:AsyncThread1"}, { _critical_section_profiler_register, k_invalid_critical_section }, { _critical_section_global_preferences, _critical_section_data_mine, _critical_section_font_cache, k_invalid_critical_section } },
    { {"VG:AsyncThread2"}, { _critical_section_profiler_register, _critical_section_online_files, _critical_section_http_request_queue, _critical_section_user_content, _critical_section_storage_devices, _critical_section_xoverlapped, _critical_section_levels_dlc, _critical_section_async_freelist_0, _critical_section_async_worklist_0, _critical_section_async_freelist_1, _critical_section_async_worklist_1, _critical_section_async_freelist_2, _critical_section_async_worklist_2 }, { k_invalid_critical_section } },
};

/* ---------- globals */

s_critical_section g_omaha_invalid_critical_section;
s_static_array<s_virtual_guard_block, k_virtual_guard_block_count> g_omaha_virtual_guard_blocks;
s_static_array<s_busy_wait, k_synchronization_busy_wait_count> g_omaha_busy_waits;
s_static_array<s_mutex, k_synchronization_mutex_count> g_omaha_mutexes;
s_static_array<s_critical_section, k_critical_section_count> g_omaha_critical_sections;
s_static_array<s_semaphore, k_synchronization_semaphore_count> g_omaha_semaphores;
s_static_array<s_synchronization_event, k_synchronization_event_count> g_omaha_events;
bool g_display_synchronization_stats;

/* ---------- public code */

void initialize_synchronization_objects(void)
{
    long group_index = synchronization_declare_object_group();
    assert_tag_debug_untracked_jul_11_2011(298, group_index==k_synchronization_group_base);

    for (long critical_section_index = 0; critical_section_index < k_critical_section_count; critical_section_index++)
    {
        g_omaha_critical_sections[critical_section_index] = critical_section_declare(
            group_index,
            &k_critical_section_definitions[critical_section_index].definition);
    }

    for (long mutex_index = 0; mutex_index < k_synchronization_mutex_count; mutex_index++)
    {
        g_omaha_mutexes[mutex_index] = mutex_declare(
            group_index,
            &k_mutex_definitions[mutex_index]);
    }

    for (long event_index = 0; event_index < k_synchronization_event_count; event_index++)
    {
        g_omaha_events[event_index] = synchronization_event_declare(
            group_index,
            &k_event_definitions[event_index]);
    }

    for (long semaphore_index = 0; semaphore_index < k_synchronization_semaphore_count; semaphore_index++)
    {
        g_omaha_semaphores[semaphore_index] = semaphore_declare(
            group_index,
            &k_semaphore_definitions[semaphore_index]);
    }

    for (long busy_wait_index = 0; busy_wait_index < k_synchronization_busy_wait_count; busy_wait_index++)
    {
        g_omaha_busy_waits[busy_wait_index] = busy_wait_declare(
            group_index,
            &k_busy_wait_definitions[busy_wait_index]);
    }

    for (long virtual_guard_block_index = 0; virtual_guard_block_index < (sizeof(k_virtual_guard_block_definitions) / sizeof(k_virtual_guard_block_definitions[0])); virtual_guard_block_index++)
    {
        g_omaha_virtual_guard_blocks[virtual_guard_block_index] = virtual_guard_block_declare(
            group_index,
            &k_virtual_guard_block_definitions[virtual_guard_block_index].definition);
    }

    for (long critical_section_index = 0; critical_section_index < k_critical_section_count; critical_section_index++)
    {
        s_omaha_critical_section_definition const * definition = &k_critical_section_definitions[critical_section_index];

        if (definition->can_log_events)
        {
            critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_data_mine]);
            critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_data_mine_buffer]);

            if (critical_section_index != _critical_section_terminal && critical_section_index != _critical_section_telnet_console)
            {
                critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_telnet_console]);
                critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_terminal]);
            }
            else if (critical_section_index == _critical_section_terminal)
            {
                critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_telnet_console]);
            }
            else
            {
                critical_section_reverse_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_terminal]);
            }

            critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_block_detection]);
        }

        if (definition->can_data_mine)
        {
            critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_data_mine]);
            critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_data_mine_buffer]);
        }

        if (definition->can_use_terminal)
        {
            critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_terminal]);
        }

        if (definition->can_profile)
        {
            critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[_critical_section_profiler_register]);
        }

        if (definition->can_use_async)
        {
            s_critical_section parent_critical_section = g_omaha_critical_sections[critical_section_index];
            for (long async_index = _critical_section_async_freelist_0; async_index <= _critical_section_async_worklist_2; async_index++)
            {
                critical_section_dependency(parent_critical_section, g_omaha_critical_sections[async_index]);
            }
        }

        if (definition->can_use_filesystem)
        {
            e_critical_sections filesystem_locks[] =
            {
                _critical_section_xoverlapped,
                _critical_section_web_cache,
                _critical_section_http_request_queue,
                _critical_section_net_pollster,
                _critical_section_online_files,
                _critical_section_lsp_manager,
                _critical_section_levels,
                _critical_section_bink_prediction
            };

            for (long dependency_index = 0; dependency_index < (sizeof(filesystem_locks) / sizeof(filesystem_locks[0])); dependency_index++)
            {
                e_critical_sections target = filesystem_locks[dependency_index];
                if (critical_section_index != target)
                {
                    critical_section_dependency(g_omaha_critical_sections[critical_section_index], g_omaha_critical_sections[target]);
                }
            }
        }

        for (long dependency_index = 0;
            dependency_index < k_maximum_critical_section_dependencies &&
                definition->dependencies[dependency_index] != k_invalid_critical_section;
            dependency_index++)
        {
            critical_section_dependency(
                g_omaha_critical_sections[critical_section_index],
                g_omaha_critical_sections[definition->dependencies[dependency_index]]);
        }

        for (long dependency_index = 0;
            dependency_index < k_maximum_critical_section_dependencies &&
                definition->reverse_dependencies[dependency_index] != k_invalid_critical_section;
            dependency_index++)
        {
            critical_section_reverse_dependency(
                g_omaha_critical_sections[critical_section_index],
                g_omaha_critical_sections[definition->reverse_dependencies[dependency_index]]);
        }
    }

    for (long async_index = _critical_section_async_freelist_0; async_index <= _critical_section_async_worklist_2; async_index++)
    {
        critical_section_dependency(g_omaha_critical_sections[async_index], g_omaha_critical_sections[_critical_section_event_rw_lock]);
        critical_section_dependency(g_omaha_critical_sections[async_index], g_omaha_critical_sections[_critical_section_event_logs]);
    }

    critical_section_semaphore_dependency(
        g_omaha_critical_sections[_critical_section_event_rw_lock],
        g_omaha_semaphores[_synchronization_semaphore_event_rw_lock]);
    critical_section_semaphore_dependency(
        g_omaha_critical_sections[_critical_section_tag_resource_thread_access],
        g_omaha_semaphores[_synchronization_semaphore_tag_resource_thread_access]);
    critical_section_semaphore_dependency(
        g_omaha_critical_sections[_critical_section_tag_resource_cache_thread_lock_rw],
        g_omaha_semaphores[_synchronization_semaphore_tag_resource_cache_thread_lock]);

    for (long virtual_guard_block_index = 0; virtual_guard_block_index < (sizeof(k_virtual_guard_block_definitions) / sizeof(k_virtual_guard_block_definitions[0])); virtual_guard_block_index++)
    {
        s_omaha_virtual_guard_block_definition const * definition = &k_virtual_guard_block_definitions[virtual_guard_block_index];
        s_virtual_guard_block virtual_guard_block = g_omaha_virtual_guard_blocks[virtual_guard_block_index];

        for (long dependency_index = 0;
            dependency_index < (sizeof(definition->child_critical_sections) / sizeof(definition->child_critical_sections[0])) &&
                definition->child_critical_sections[dependency_index] != k_invalid_critical_section;
            dependency_index++)
        {
            long target_index = definition->child_critical_sections[dependency_index];
            virtual_guard_block_critical_section_dependency(virtual_guard_block, g_omaha_critical_sections[target_index]);
        }

        for (long dependency_index = 0;
            dependency_index < (sizeof(definition->parent_critical_sections) / sizeof(definition->parent_critical_sections[0])) &&
                definition->parent_critical_sections[dependency_index] != k_invalid_critical_section;
            dependency_index++)
        {
            long target_index = definition->parent_critical_sections[dependency_index];
            critical_section_virtual_guard_block_dependency(g_omaha_critical_sections[target_index], virtual_guard_block);
        }
    }
}

void create_synchronization_objects(void)
{
    synchronization_create_object_group(k_synchronization_group_base);
}

bool synchronization_objects_initialized(void)
{
    return synchronization_manager_initialized();
}

bool synchronization_objects_ready_for_use(void)
{
    return synchronization_object_group_created(k_synchronization_group_base);
}

void destroy_synchronization_objects(void)
{
    synchronization_manager_dispose();
}

void synchronization_update_stats(unsigned long timestamp)
{
}

void render_synchronization_stats(void)
{
}

void release_all_locks_owned_by_thread(void)
{
    synchronization_release_objects_owned_by_thread();
}

void release_locks_safe_for_crash_release(void)
{
    synchronization_enable_lock_enforcement(false);
    synchronization_release_crash_required_objects_owned_by_thread();
}

void register_event_system_synchronization_objects(s_event_synchronization_objects const * event_objects)
{
    for (long critical_section_index = 0; critical_section_index < k_critical_section_count; critical_section_index++)
    {
        s_omaha_critical_section_definition const * definition = &k_critical_section_definitions[critical_section_index];

        if (definition->can_log_events)
        {
            for (long dependency_index = 0; dependency_index < (sizeof(event_objects->critical_sections) / sizeof(s_critical_section)); dependency_index++)
            {
                critical_section_dependency(
                    g_omaha_critical_sections[critical_section_index],
                    event_objects->critical_sections[dependency_index]);
            }

            for (long dependency_index = 0; dependency_index < (sizeof(event_objects->semaphores) / sizeof(s_semaphore)); dependency_index++)
            {
                critical_section_semaphore_dependency(
                    g_omaha_critical_sections[critical_section_index],
                    event_objects->semaphores[dependency_index]);
            }

            critical_section_dependency(
                g_omaha_critical_sections[critical_section_index],
                event_objects->event_log_critical_section);
        }
    }

    for (long virtual_guard_block_index = 0; virtual_guard_block_index < (sizeof(k_virtual_guard_block_definitions) / sizeof(k_virtual_guard_block_definitions[0])); virtual_guard_block_index++)
    {
        s_virtual_guard_block virtual_guard_block = g_omaha_virtual_guard_blocks[virtual_guard_block_index];

        for (long dependency_index = 0; dependency_index < (sizeof(event_objects->critical_sections) / sizeof(s_critical_section)); dependency_index++)
        {
            virtual_guard_block_critical_section_dependency(
                virtual_guard_block,
                event_objects->critical_sections[dependency_index]);
        }

        for (long dependency_index = 0; dependency_index < (sizeof(event_objects->semaphores) / sizeof(s_semaphore)); dependency_index++)
        {
            virtual_guard_block_semaphore_dependency(
                virtual_guard_block,
                event_objects->semaphores[dependency_index]);
        }

        virtual_guard_block_critical_section_dependency(
            virtual_guard_block,
            event_objects->event_log_critical_section);
    }

    critical_section_dependency(
        event_objects->event_log_critical_section,
        g_omaha_critical_sections[_critical_section_block_detection]);
}

char const * get_sync_primitive_name(long type, long index)
{
    unsigned long object_id = (type << 24) | index;
    return synchronization_object_get_name(object_id);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
