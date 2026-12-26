/* ---------- headers */

#include "blamlib/tag_defaults.h"
#include "core/corelib/cseries/cseries_events.h"
#include "core/corelib/cseries/cseries_string.h"
#include "omaha/cseries/cseries.h"
#include "omaha/tag_files/tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void handle_missing_bitmap(
    unsigned long group_tag,
    char const * name,
    unsigned long flags,
    unsigned long fallback_group_tag,
    char const * fallback_name,
    long * tag_index)
{
    *tag_index = NONE;
    char const * default_name = "rasterizer\\invalid";
    if (ascii_stricmp(fallback_name, default_name) == 0)
    {
        generate_event(_event_warning, "tags: invalid texture is missing");
    }
    else
    {
        *tag_index = tag_load(fallback_group_tag, default_name, flags);
    }
}

void handle_missing_scenery(
    unsigned long group_tag,
    char const * name,
    unsigned long flags,
    unsigned long fallback_group_tag,
    char const * fallback_name,
    long * tag_index)
{
    *tag_index = NONE;
    char const * default_name = "incompetent\\default_object";
    if (ascii_stricmp(fallback_name, default_name) == 0)
    {
        generate_event(_event_warning, "tags: invalid scenery object is missing");
    }
    else
    {
        *tag_index = tag_load(fallback_group_tag, default_name, flags);
    }
}

void handle_missing_old_shader(
    unsigned long group_tag,
    char const * name,
    unsigned long flags,
    unsigned long fallback_group_tag,
    char const * fallback_name,
    long * tag_index)
{
    *tag_index = NONE;
    switch (fallback_group_tag)
    {
    default:
        generate_event(_event_warning, "tags: Unknown shader group is missing");
        break;
    }
    generate_event(_event_warning, "tags: what is going on? handle_missing_old_shader()");
}

void handle_missing_shader(
    unsigned long group_tag,
    char const * name,
    unsigned long flags,
    unsigned long fallback_group_tag,
    char const * fallback_name,
    long * tag_index)
{
    *tag_index = NONE;
    char const * default_name = "shaders\\invalid";
    if (ascii_stricmp(fallback_name, default_name) == 0)
    {
        generate_event(_event_warning, "tags: invalid shader tag is missing");
    }
    else
    {
        *tag_index = tag_load(fallback_group_tag, default_name, flags);
    }
}

void handle_missing_point_physics(
    unsigned long group_tag,
    char const * name,
    unsigned long flags,
    unsigned long fallback_group_tag,
    char const * fallback_name,
    long * tag_index)
{
    *tag_index = NONE;
    char const * default_name = "globals\\global_missing_point_physics";
    if (ascii_stricmp(fallback_name, default_name) == 0)
    {
        generate_event(_event_warning, "tags: invalid point physics is missing");
    }
    else
    {
        *tag_index = tag_load(fallback_group_tag, default_name, flags);
    }
}

void handle_missing_damage_effect(
    unsigned long group_tag,
    char const * name,
    unsigned long flags,
    unsigned long fallback_group_tag,
    char const * fallback_name,
    long * tag_index)
{
    *tag_index = NONE;
    char const * default_name = "globals\\global_missing_damage_effect";
    if (ascii_stricmp(fallback_name, default_name) == 0)
    {
        generate_event(_event_warning, "tags: invalid damage_effect is missing");
    }
    else
    {
        *tag_index = tag_load(fallback_group_tag, default_name, flags);
    }
}

/* ---------- private code */
