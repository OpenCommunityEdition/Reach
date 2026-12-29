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
union rgb_color;
enum e_pass;

class c_imposter_snapshot
{
public:
    static long const k_snapshot_camera_count = 6;
    static long const k_snapshot_view_light_count = 4;
    static long const k_snapshot_additional_per_camera_maps_count = 2;
    static float const k_snapshot_camera_settings[6][6];
    static float const k_snapshot_view_light_directions[4][12];

    static void generate_snapshots(void);
    static long get_target_model_index_from_name(char * tag_name);
    static bool generate_object_thumbnail(
        long render_model_index,
        long render_region_count,
        long const * region_indices,
        long const * permutation_indices,
        vector3d const * camera_forward,
        vector3d const * camera_up,
        vector3d const * light_direction,
        rgb_color const * light_color,
        unsigned long clear_color,
        long image_size,
        char const * filename,
        char * error_message);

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
    static void setup_object_camera(long object_index, long view_index, long width, long height);
    static long get_target_object_index_from_tag(unsigned long group_tag, char const * tag_name);
    static void capture_object(long object_index, long region_index, long permutation_index, long view_index, long light_index, long pass_index, bool is_special);
    static bool get_object_region_info(long object_index, long * out_region_count, long * out_permutation_counts);
    static bool render_object_mesh(long object_index, long region_index, long permutation_index, e_pass pass, bool render_transparent);
    static bool save_object_skinning_info(char const * base_filename, long object_index, char * error_message);
    static bool save_object_snapshot_settings(char const * base_filename, char const * model_filename, long object_index, long width, long height, char * error_message);
    static void render_thumbnail_mesh(long object_index, long render_region_count, long const * region_indices, long const * permutation_indices, e_pass pass, bool render_transparent);
    static void generate_instance_snapshot(long bsp_index, long instance_index);
    static void capture_instance(long bsp_index, long instance_index, long view_index, bool alpha_test);
    static bool save_structure_snapshot_settings(char const * filename, long bsp_index, long instance_index, real_point3d center, float radius, long width, long height);
};

/* ---------- prototypes */

/* ---------- globals */

extern c_view_stack g_snapshot_camera_view_stack_element;

/* ---------- public code */

#endif // __IMPOSTER_SNAPSHOT_H__

