#pragma once
#ifndef __IMPOSTER_SNAPSHOT_H__
#define __IMPOSTER_SNAPSHOT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_view_stack;
struct matrix3x3;
union real_point3d;
union vector3d;

class c_imposter_snapshot
{
public:
    static float const k_snapshot_camera_settings[6][6];
    static float const k_snapshot_view_light_directions[4][12];

    static void generate_snapshots(void);

private:
    static c_view_stack * get_view_stack_element(void);
    static bool setup_capture_view_light(long view_index);
    static void setup_camera_internal(real_point3d const * center, float radius, matrix3x3 const * orientation, long view_index, long width, long height);
    static void render_setup(void);
    static bool open_snapshot_file(char const * filename, long tiles_x, long tiles_y, long tile_width, long tile_height);
    static bool add_snapshot_tile(long tile_row, long tile_col, long tile_width, long tile_height, bool is_depth);
    static bool close_snapshot_file(void);
    static void setup_thumbnail_camera(long object_index, vector3d const * forward, vector3d const * up, long size);

    static void generate_object_snapshots(void);
    static void generate_structure_snapshots(void);
    static void generate_thumbnails(void);
    static bool get_object_boundings(long object_index, real_point3d * center, float * radius);
};

/* ---------- prototypes */

/* ---------- globals */

extern c_view_stack g_snapshot_camera_view_stack_element;

/* ---------- public code */

#endif // __IMPOSTER_SNAPSHOT_H__

