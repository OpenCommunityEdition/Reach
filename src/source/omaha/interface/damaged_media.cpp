/* ---------- headers */

#include "omaha\interface\damaged_media.h"

#include <stdarg.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "foundation\baselib\system\system_time.h"
#include "interfacelib\film_farm.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\multithreading\threads.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_guide_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\shell\shell_xenon.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\damaged_media.cpp"

/* ---------- constants */

enum
{
    k_damaged_media_error_message_length = 1024,
};

#define event(level, ...) \
    do { \
        static volatile long x_event_category_index = -1; \
        s_event_properties properties = { (level), 0, x_event_category_index }; \
        if (event_query(&properties)) \
        { \
            long event_id = event_process(&properties, __VA_ARGS__); \
            if (properties.category_index == -1) \
            { \
                event_store_category(event_id, &x_event_category_index); \
            } \
        } \
    } while (0)

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static bool g_show_damaged_media = false;
static char g_damaged_media_error_message[k_damaged_media_error_message_length] = "we would have shown the damaged media ui here, but then we wouldn't know about the failure!";

/* ---------- public code */

void damaged_media_halt_and_display_error(char const * format, ...)
{
    bool film_farm_active = film_farm_is_active();

    critical_section_enter_internal(g_omaha_critical_sections[_critical_section_damaged_media], _critical_section_recursive_0);
    if (!g_show_damaged_media)
    {
        if (format != NULL)
        {
            va_list arglist;
            va_start(arglist, format);
            cvsnzprintf(g_damaged_media_error_message, sizeof(g_damaged_media_error_message), format, arglist);
            va_end(arglist);
        }
        g_show_damaged_media = true;
    }
    critical_section_leave_internal(g_omaha_critical_sections[_critical_section_damaged_media], _critical_section_recursive_0);

    halt_tag_debug_untracked_jul_11_2011(71, c_assert_string("damaged media: %s", g_damaged_media_error_message));
    event(_event_critical, "damaged media: %s", g_damaged_media_error_message);

    if (film_farm_active)
    {
        film_farm_fail(_film_farm_failure_type_dirty_disk);
    }

    if (network_configuration_crash_on_dirty_disc_error())
    {
        *static_cast<char const **>(NULL) = "There once was a man from Bungie...... Nothing rhymes with Bungie.";
    }
    else if (!is_main_thread())
    {
        long thread_index = get_current_thread_index();
        char const * thread_name = get_registered_thread_name(thread_index);
        event(_event_warning, "damaged media: signaling fatal damaged media error from a non main thread #%d ('%s')", thread_index, thread_name);
        if (is_render_thread() && c_rasterizer::rasterizer_thread_owns_device())
        {
            c_rasterizer::rasterizer_device_release_thread();
        }
        for (;;)
        {
            sleep(0xFFFFFFFF);
        }
    }
    else
    {
        damaged_media_display_error();
    }

    halt_tag_debug_untracked_jul_11_2011(112, "unreachable");
}

void damaged_media_display_error(void)
{
    assert_tag_debug_untracked_jul_11_2011(120, is_main_thread());
    assert_tag_debug_untracked_jul_11_2011(121, g_show_damaged_media);

    event(_event_critical, "damaged media: displaying fatal damaged media error");

    shell_mount_utility_drive(true);
    c_rasterizer::prepare_for_fatal_guide_ui();
    online_guide_show_damaged_media_ui();
}

void damaged_media_update(void)
{
    assert_tag_debug_untracked_jul_11_2011(141, is_main_thread());

    if (!network_configuration_crash_on_dirty_disc_error() && g_show_damaged_media)
    {
        damaged_media_display_error();
    }
}

bool damaged_media_halted(void)
{
    return g_show_damaged_media;
}

bool damaged_media_get_global_memory(unsigned long * size, void const ** memory)
{
    bool result = g_show_damaged_media;
    if (result)
    {
        *size = sizeof(g_damaged_media_error_message);
        *memory = g_damaged_media_error_message;
    }
    else
    {
        *size = 0;
        *memory = NULL;
    }
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
