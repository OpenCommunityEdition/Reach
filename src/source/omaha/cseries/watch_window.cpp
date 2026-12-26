/* ---------- headers */

#include "omaha\cseries\watch_window.h"

#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\objects\objects.h"
#include "omaha\scenario\scenario.h"

#include <string.h>

/* ---------- globals */

static char g_watch_object_description[512];
static s_watch_object_results g_watch_object_results;

/* ---------- public code */

void watch_window_initialize(void)
{
    watch_object(NONE);
}

void watch_window_dispose(void)
{
}

char const * watch_object_describe(long object_index)
{
    clear_watch_window_globals();
    if (object_index_valid_for_try_and_get(object_index))
    {
        __try
        {
            watch_object_describe_internal(object_index, g_watch_object_description, sizeof(g_watch_object_description));
        }
        __except (clear_watch_window_globals())
        {
        }
    }
    return g_watch_object_description;
}

s_watch_object_results & watch_object(long object_index)
{
    clear_watch_window_globals();
    g_watch_object_results.description = g_watch_object_description;
    if (object_index_valid_for_try_and_get(object_index))
    {
        __try
        {
            watch_object_describe(object_index);
            g_watch_object_results.description = g_watch_object_description;
            g_watch_object_results.object = static_cast<object_datum *>(object_try_and_get(object_index));
        }
        __except (clear_watch_window_globals())
        {
        }
    }
    return g_watch_object_results;
}

/* ---------- private code */

bool object_index_valid_for_try_and_get(long object_index)
{
    bool valid = false;
    if (object_index != NONE && object_header_data)
    {
        long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index);
        if (absolute_index != object_index)
            valid = true;
    }
    return valid;
}

unsigned long clear_watch_window_globals(void)
{
    csstrnzcpy(g_watch_object_description, "failed to get object information", sizeof(g_watch_object_description));
    memset(&g_watch_object_results, 0, sizeof(g_watch_object_results));
    return NONE;
}

char const * watch_object_describe_internal(long object_index, char * buffer, long buffer_size)
{
    object_datum const * object = static_cast<object_datum const *>(object_try_and_get(object_index));
    if (object)
    {
        char name[128];
        csstrnzcpy(name, " ", sizeof(name));
        if (object->object.name_index != NONE && global_scenario_index_get() != NONE)
        {
            // The object names block is inside the untyped part of scenario at offset 0x104.
            s_scenario_object_name const * object_name = static_cast<s_scenario_object_name const *>(
                tag_block_get_element_with_size(
                    reinterpret_cast<s_tag_block const *>(reinterpret_cast<char const *>(global_scenario_get()) + 0x104),
                    object->object.name_index, sizeof(s_scenario_object_name)));
            csnzprintf(name, sizeof(name), "string_id %d", object_name->name);
            csstrnzcat(name, " ", sizeof(name));
        }
        {
            char const * tag_name = NULL;
            e_object_type object_type = object->object.m_object_identifier.get_type();
            tag_name = tag_get_name_safe(object->object.definition_index);
            csnzprintf(buffer, buffer_size, "%s %s%s", object_type_get_name(object_type), name, tag_name ? tag_name_strip_path(tag_name) : "");
        }
    }
    return buffer;
}
