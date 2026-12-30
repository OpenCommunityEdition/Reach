#pragma once
#ifndef __VISIBILITY_COLLECTION_H__
#define __VISIBILITY_COLLECTION_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\math\real_math.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\visibility\visibility_collection_items.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_collection.h"

/* ---------- constants */

enum e_collection_type
{
    _visibility_collection_type_camera = 0,
    _visibility_collection_type_light,
    _visibility_collection_type_lightmap_shadow,
    _visibility_collection_type_cinematic_shadow,
    k_number_collection_types,
};

enum e_collection_shape
{
    _visibility_collection_shape_projections = 0,
    _visibility_collection_shape_sphere,
    _visibility_collection_shape_pvs,
    k_number_collection_shape_types,
};

enum e_visibility_collection_flags
{
    _visibility_collection_ignore_objects_bit = 3,
    _visibility_collection_use_pvs_visibility = 4,
};

enum e_output_user_index;
enum e_occlusion_query_types;

/* ---------- definitions */

struct visibility_volume;
struct s_object_marking_data;
struct s_object_user_marking_data;

struct visibility_cluster
{
    unsigned char pad0[2];
    short cluster_index;
    s_cluster_reference cluster_reference;
    short projection_volume_counts[12];
};

struct s_visibility_region
{
    short projection_count;
    unsigned char pad2[0xD30 - 0x2];
    short cluster_count;
    visibility_cluster clusters[1];
};

struct s_visibility_collection_input
{
    s_visibility_region region;
    unsigned char pad_region[0x18734 - sizeof(s_visibility_region)];
    e_output_user_index user_index;
    long player_window_index;
    long flags;
    unsigned long pad18740;
    real_point3d sphere_center;
    float sphere_radius;
    e_collection_type collection_type;
    e_collection_shape collection_shape;
};

struct s_visibility_input : public s_visibility_collection_input
{
};

struct s_object_cluster_payload
{
    unsigned char object_type;
    unsigned char visibility_flags;
    c_flags_no_init<e_object_collision_cull_flag, unsigned short, k_object_collision_cull_flags_count, s_default_enum_string_resolver> collision_cull_flags;
    real_point3d bounding_sphere_center;
    float bounding_sphere_radius;
};

struct s_collisoin_hierarchy_cluster_iterator
{
    s_collisoin_hierarchy_cluster_iterator(void);

    c_static_stack<long, 2048> node_stack;
    long element_index;
    unsigned long element_type_mask;
};

class c_visibility_collection
{
public:
    friend class c_rain_occlusion_view;
    c_visibility_collection(s_visibility_input * input);
    ~c_visibility_collection(void);
    c_visibility_collection * compute(e_collection_type type, long flags, struct visibility_projection const * projection,
        long projection_count, real_point3d const * position, float radius, s_cluster_reference cluster, e_output_user_index user,
        long player_window, real_point3d const * camera_position, float distance);
    e_collection_type get_collection_type(void) const
    {
#line 97
        assert_tag_debug_untracked_jul_11_2011(97, m_input!=NULL);
#line 97
        assert_tag_debug_untracked_jul_11_2011(97, m_input->collection_type>=0 && m_input->collection_type<k_number_collection_types);
        return m_input->collection_type;
    }

    s_visibility_input * get_input(void) const;
    s_visibility_region const * get_region(void) const;

    static void expand_sky_object_into_real_object(long object_index);
    void root_object_try_and_add_to_collection(long object_index, long region_cluster_index, bool force_visible, s_cluster_reference const & cluster_reference, s_object_cluster_payload const * payload, s_object_user_marking_data * user_marking_data);
    void sky_object_try_and_add_to_collection(long object_index, s_object_marking_data * marking_data);
    void light_try_and_add_to_collection(long light_index, long light_marker, long region_cluster_index, bool force_visible);
    static long add_root_object(long object_index, float lod_distance, s_cluster_reference const & cluster_reference, c_flags<e_visible_object_heirarchy_flags, unsigned short, k_visible_object_heirarchy_flag_count, s_default_enum_string_resolver> flags, bool ignore_first_person_objects, bool perform_child_object_visibility, short * object_index_map, s_object_user_marking_data * user_marking_data);
    static void setup_object_visibility(long visibility_object_index, long object_index, s_render_object_info * info);

    static bool object_visible_no_portals(long object_index);
    static bool sphere_visible_no_portals(real_point3d const * center, float radius, bool * fully_contained);
    static bool camera_inside_instance_bounding_box(real_point3d const * center, float radius);
    bool get_bsp_visible(long bsp_index) const;
    bool get_bsp_portal_visible(long bsp_index, long portal_index) const;

private:
    bool sphere_visible_through_portals(real_point3d const * center, float radius, short region_cluster_index, bool * fully_contained) const;
    void collect_objects_and_lights_from_regions(void);
    bool object_was_occluded_last_frame(long object_index, long player_window_index, long * out_result);
    bool object_has_visible_shadow(long object_index, bool visible, long region_cluster_index, s_object_cluster_payload const * payload);
    static long object_add_to_items(long object_index, float lod_distance, bool perform_child_object_visibility, bool ignore_first_person_objects, bool flag, short * object_index_map, unsigned short * object_count);

    real_point3d m_camera_position;
    float m_unknown0C;
    float m_radius;
    s_visibility_collection_input * m_input;
    short * m_object_index_map;
};

/* ---------- prototypes */

extern c_visibility_collection * get_global_camera_collection(void);
extern visibility_cluster const * visibility_region_get_cluster(s_visibility_region const * region, long index);
extern visibility_volume const * visibility_region_get_cluster_volume(s_visibility_region const * region, visibility_cluster const * cluster, long projection_index, long volume_index);
extern bool visibility_region_test_sphere(s_visibility_region const * region, long region_cluster_index, real_point3d const * center, float radius, bool * fully_contained);
extern void collision_hierarchy_cluster_test_frustum(s_cluster_reference cluster_reference, c_visibility_collection * collection, long region_cluster_index, s_object_marking_data * marking_data, s_object_user_marking_data * user_marking_data, long cluster_light_marker, long light_marker, bool single_window);
extern bool point_in_sphere(real_point3d const * point, real_point3d const * center, float radius);
extern long main_render_get_player_window_count(void);
extern bool cinematic_in_progress(void);
extern bool screenshot_allow_instance_occlusion(void);
extern bool rasterizer_occlusions_get_result(e_occlusion_query_types query_type, long arg2, long object_index, long player_window_index, long * out_result, long * out_unused);
extern bool render_object_is_current_first_person(long object_index);
extern void prefetch_memory(void const * address, unsigned long offset);

/* ---------- globals */

extern bool visibility_enable_occlusion;

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __VISIBILITY_COLLECTION_H__
