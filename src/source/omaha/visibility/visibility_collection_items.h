#pragma once
#ifndef __VISIBILITY_COLLECTION_ITEMS_H__
#define __VISIBILITY_COLLECTION_ITEMS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\visibility\\visibility_collection_items.h"

/* ---------- constants */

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

/* ---------- definitions */

#ifndef __LOCATION_H__
struct s_cluster_reference
{
    char cluster_index;
    unsigned char bsp_index;
};
#endif

struct s_render_object_info
{
    s_render_object_info(void);

    unsigned char pad0[0x4C];
    c_flags_no_init<e_visibility_object_values_flags, unsigned short, k_visibility_object_values_flag_count, s_default_enum_string_resolver> flags;
    unsigned char pad4E[0x8C - 0x4E];
};

struct s_visible_object_hierarchy
{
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
    s_render_object_info info;
    long object_index;
    c_flags_no_init<e_visible_object_flags, unsigned short, k_visible_object_flag_count, s_default_enum_string_resolver> flags;
    unsigned short pad92;
};

struct s_visible_light
{
    long light_index;
    float priority;
    float fade;
};

template<typename t_type, long k_maximum_count>
class c_simple_list
{
public:
    long add(void)
    {
        if (m_count < m_maximum_count)
        {
            return m_count++;
        }
        return NONE;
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

    long get_count(void);
    void delete_last_element(void);

    unsigned char m_header[20];
    short m_maximum_count;
    short m_count;
    t_type m_elements[k_maximum_count];
};

struct s_visible_items
{
    c_simple_list<s_visible_object_hierarchy, 1024> root_objects;
    c_simple_list<s_visible_object_render_visibility, 1024> objects;
    unsigned char pad_middle[0x552D0 - (0x4018 + 0x18 + 1024 * sizeof(s_visible_object_render_visibility))];
    c_simple_list<s_visible_light, 800> lights;
    c_simple_list<long, 6> skies;
    unsigned char pad_imposters[0x5C8C8 - 0x57898];
    c_simple_list<long, 6> first_person_objects;
    c_simple_list<long, 1024> rendered_objects;
    s_static_array<short, 2048> object_index_map;
};

class c_visible_items
{
public:
    static s_visible_items & get_global_items(void);
};

/* ---------- prototypes */

extern void render_object_info_new(s_render_object_info * info);
extern bool visibility_render_objects_setup_render_info(long object_index, float lod_distance, bool flag, s_render_object_info * info, bool * out_add_to_list);

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __VISIBILITY_COLLECTION_ITEMS_H__
