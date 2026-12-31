#pragma once
#ifndef __VISIBILITY_COLLECTION_ITEMS_H__
#define __VISIBILITY_COLLECTION_ITEMS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\math\real_math.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_collection_items.h"

/* ---------- constants */

enum
{
    k_maximum_item_markers = 6,
};

enum e_visible_object_heirarchy_flags
{
    _visible_object_heirarchy_visible_bit = 0,
    _visible_object_heirarchy_has_visible_shadow_bit = 1,
    _visible_object_heirarchy_is_sky_bit = 2,
    _visible_object_heirarchy_camera_inside_bounds_bit = 3,
    _visible_object_heirarchy_occluded_bit = 4,
    k_visible_object_heirarchy_flag_count = 5,
};

enum e_visible_object_flags
{
    _visible_object_flag_0 = 0,
    _visible_object_flag_1 = 1,
    _visible_object_flag_2 = 2,
    _visible_object_flag_3 = 3,
    k_visible_object_flag_count = 4,
};

enum e_visibility_object_values_flags
{
    _visibility_object_values_flag_3 = 3,
    _visibility_object_values_flag_4 = 4,
    k_visibility_object_values_flag_count = 9,
};

enum e_visibility_lod_flags
{
    _visibility_lod_flag_0 = 0,
    k_visibility_lod_flag_count = 1,
};

/* ---------- definitions */

#ifndef __LOCATION_H__
struct s_cluster_reference
{
    char cluster_index;
    unsigned char bsp_index;
};
#endif

struct s_shield_parameters;

struct s_visibility_object_values
{
    s_visibility_object_values(void);

    union
    {
        struct
        {
    unsigned char pad0[0x04];
    c_flags<e_visibility_object_values_flags, unsigned short, k_visibility_object_values_flag_count, s_default_enum_string_resolver> flags;
    unsigned char pad6[0x30 - 0x06];
        };
        struct
        {
            unsigned char unknown_00[9];
            unsigned char recent_shield_damage;
            unsigned char current_shield_damage;
            unsigned char unknown_0B;
            union
            {
                real_point3d center;
                vector4d bounding_sphere;
            };
            unsigned char unknown_1C[0x10];
            s_shield_parameters const * shield_parameters;
        };
    };
};

struct s_lod_alphas
{
    s_lod_alphas(void);

    c_flags<e_visibility_lod_flags, unsigned char, k_visibility_lod_flag_count, s_default_enum_string_resolver> flags;
    unsigned char pad1[0x14 - 0x01];
};

struct s_render_object_geometry_info
{
    long region_count;                      // 0x00
    long render_model_index;                // 0x04
    unsigned char unknown_08[0x06];         // 0x08
    unsigned char region_mesh_indices[16];  // 0x0E
};

struct s_render_object_info
{
    s_render_object_info(void);

    union
    {
        s_render_object_geometry_info geometry;
        struct
        {
    unsigned char pad0[0x4C];
    c_flags_no_init<e_visibility_object_values_flags, unsigned short, k_visibility_object_values_flag_count, s_default_enum_string_resolver> flags;
    unsigned char pad4E[0x8C - 0x4E];
        };
        struct
        {
            unsigned char render_data[0x48];
            s_visibility_object_values object_values;
            s_lod_alphas lod_alphas;
        };
        struct
        {
            unsigned char pad_ri_00[0x04];
            long model_index;
            long imposter_index;
            unsigned char pad_ri_0C[0x79 - 0x0C];
            unsigned char object_alpha;
            unsigned char pad_ri_7A;
            unsigned char imposter_alpha;
            unsigned char pad_ri_7C[0x8C - 0x7C];
        };
    };
};

struct s_visible_object_hierarchy
{
    s_visible_object_hierarchy(void);

    c_flags<e_visible_object_heirarchy_flags, unsigned short, k_visible_object_heirarchy_flag_count, s_default_enum_string_resolver> flags;
    unsigned short first_visibility_object_index;
    unsigned short visibility_object_index_count;
    short cluster_reference_count;
    s_cluster_reference cluster_reference;
    short padA;
    long occlusion_result;
};

struct s_visible_object_render_visibility
{
    s_visible_object_render_visibility(void);

    s_render_object_info info;
    long object_index;
    c_flags_no_init<e_visible_object_flags, unsigned short, k_visible_object_flag_count, s_default_enum_string_resolver> flags;
    unsigned short pad92;
};

struct s_visible_instance_list
{
    unsigned char data[0x0E];
};

struct s_visible_instances
{
    s_visible_instances(void);

    union
    {
    unsigned char data[0x08];
        struct
        {
            unsigned char pad_vi_00[5];
            unsigned char visible_flag;
            unsigned char pad_vi_06[2];
        };
    };
};

struct s_visible_clusters
{
    unsigned char data[0x08];
};

struct s_visible_light
{
    long light_index;
    float priority;
    float fade;
};

struct s_visible_instance_imposter_group
{
    unsigned char data[0x08];
};

struct s_visible_instance_imposter
{
    unsigned char data[0x08];
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "c:\\sd\\reach\\publishing\\main\\shared\\engine\\source\\omaha\\visibility\\visibility_collection_items.h"

class c_stack_marker
{
public:
    c_stack_marker(short * count) :
        m_marker_count(NONE),
        m_count(count)
    {
    }

    void push(void)
    {
#line 24
        assert_tag_debug_untracked_jul_11_2011(24, m_marker_count>=NONE && m_marker_count<k_maximum_item_markers-1);
        m_marker_count++;
        m_markers[m_marker_count] = *m_count;
    }

    void pop(void)
    {
#line 25
        assert_tag_debug_untracked_jul_11_2011(25, m_marker_count>=0 && m_marker_count<k_maximum_item_markers);
        *m_count = m_markers[m_marker_count];
        m_marker_count--;
    }

    short get_stack_start(void);

private:
    short m_markers[k_maximum_item_markers];
    short m_marker_count;
    short * m_count;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

template<typename t_type, long k_maximum_count>
class c_simple_list
{
public:
    c_simple_list(void) :
        m_marker(&m_count),
        m_maximum_count(k_maximum_count),
        m_count(0)
    {
        if (k_maximum_count > 32767)
        {
            if (assert_is_debugger_present())
            {
                __debugbreak();
            }
            else
            {
                assert_halt();
            }
        }
    }

    long add(void)
    {
        if (m_count < m_maximum_count)
        {
            return m_count++;
        }
        return NONE;
    }

    void clear(void)
    {
        m_count = 0;
    }

    t_type & operator[](long index)
    {
#line 57
        assert_tag_debug_untracked_jul_11_2011(57, valid(index));
        return m_elements[index];
    }

    bool valid(long index)
    {
        return index >= 0 && index < m_count;
    }

    t_type * list_iterator_new(long * iterator);
    t_type * list_iterator_next(long * iterator);
    long get_count(void);
    void delete_last_element(void);

    union
    {
    unsigned char m_header[20];
        struct
        {
            c_stack_marker m_marker;
        };
    };
    short m_maximum_count;
    short m_count;
    t_type m_elements[k_maximum_count];
};

template<typename t_type, long k_maximum_count>
t_type * c_simple_list<t_type, k_maximum_count>::list_iterator_new(long * iterator)
{
    *iterator = m_marker.get_stack_start() - 1;
    return list_iterator_next(iterator);
}

template<typename t_type, long k_maximum_count>
t_type * c_simple_list<t_type, k_maximum_count>::list_iterator_next(long * iterator)
{
    if (*iterator < m_count - 1)
    {
        (*iterator)++;
        return &m_elements[*iterator];
    }
    else
    {
        *iterator = NONE;
        return NULL;
    }
}

template<typename t_type, long k_maximum_count>
long c_simple_list<t_type, k_maximum_count>::get_count(void)
{
    return m_count;
}

struct s_visible_items
{
    s_visible_items(void);

    c_simple_list<s_visible_object_hierarchy, 1024> root_objects;
    c_simple_list<s_visible_object_render_visibility, 1024> objects;
    union
    {
    unsigned char pad_middle[0x552D0 - (0x4018 + 0x18 + 1024 * sizeof(s_visible_object_render_visibility))];
        struct
        {
            c_simple_list<s_visible_instance_list, 8192> instance_list;
            c_simple_list<s_visible_instances, 8192> instances;
            c_simple_list<s_visible_clusters, 75> clusters;
        };
    };
    c_simple_list<s_visible_light, 800> lights;
    c_simple_list<long, 6> skies;
    union
    {
    unsigned char pad_imposters[0x5C8C8 - 0x57898];
        struct
        {
            c_simple_list<s_visible_instance_imposter_group, 512> imposter_groups;
            c_simple_list<s_visible_instance_imposter, 2048> imposters;
        };
    };
    c_simple_list<long, 6> first_person_objects;
    c_simple_list<long, 1024> rendered_objects;
    s_static_array<short, 2048> object_index_map;
};

class c_visible_items
{
public:
    static s_visible_items & get_global_items(void);
    static void initialize(void);
    static void clear_all(void);
    static void push_marker(void);
    static void pop_marker(void);

private:
    static s_visible_items m_items;
};

class c_visibility_items_globals_keeper
{
public:
    c_visibility_items_globals_keeper(void);
    ~c_visibility_items_globals_keeper(void);
    c_visible_items * get_items(void);
    void initialize(void);

private:
    c_visible_items m_items;
    bool m_initialized;
};

/* ---------- prototypes */

extern void render_object_info_new(s_render_object_info * info);
extern bool visibility_render_objects_setup_render_info(long object_index, float lod_distance, bool flag, s_render_object_info * info, bool * out_add_to_list);
extern s_cluster_reference * cluster_reference_invalidate(s_cluster_reference * reference);

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __VISIBILITY_COLLECTION_ITEMS_H__
