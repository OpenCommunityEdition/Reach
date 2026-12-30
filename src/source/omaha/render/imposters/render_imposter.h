#pragma once
#ifndef __RENDER_IMPOSTER_H__
#define __RENDER_IMPOSTER_H__

/* ---------- headers */

#include "omaha\geometry\geometry_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_instance_imposter_subpart_info
{
    short mesh_index;
    char subpart_index;
    char padding;
};

struct s_instance_imposter_atlas_info
{
    short tile_size;
    char tiles_x;
    char tiles_y;
    unsigned char atlas_reserved[0x0C];
    long bitmap_tag_index;
};

struct s_instance_imposter_definition
{
    unsigned char header_reserved[0x10];
    s_tag_block subpart_infos;
    unsigned char middle_reserved[0x0C];
    s_instance_imposter_atlas_info atlas_info;
    s_render_geometry render_geometry;

    static s_instance_imposter_definition * get(long tag_index);
};

struct s_visible_instance_imposter_group_fields
{
    long definition_tag_index;
    short mesh_index;
    unsigned short flags;
};

struct s_visible_instance_imposter_fields
{
    long definition_tag_index;
    unsigned short element_index;
    unsigned char fade_byte;
    unsigned char flags;
};

class c_imposter_renderer
{
public:
    static void render_object_imposters_begin(long render_mode, long flags);
    static void render_object_imposters_end(void);
    static void initialize(void);
    static void dispose(void);
    static void initialize_for_new_map(void);
    static void set_performance_throttles(void);
    static void dispose_from_old_map(void);
    static void game_update(void);
    static void render_instances(void);
    static void setup_shader(long render_mode);
    static void set_object_imposter_adjustments(float adjustment);
    static void render(long player_window_index, long render_mode);
};

/* ---------- prototypes */

/* ---------- globals */

extern bool render_debug_object_imposter;
extern bool render_debug_instance_imposters;
extern bool render_debug_instance_imposter_hide_rainbows;

/* ---------- public code */

#endif // __RENDER_IMPOSTER_H__

