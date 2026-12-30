#pragma once
#ifndef __ANIMATION_COMPUTE_ORIENTATIONS_INTERFACE_H__
#define __ANIMATION_COMPUTE_ORIENTATIONS_INTERFACE_H__

/* ---------- headers */

#include "omaha\animations\animation_bit_counts.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\animation_compute_orientations_interface.h"

/* ---------- constants */

/* ---------- definitions */

struct s_animation_codec_header
{
	unsigned char compression_type;
	unsigned char total_rotated_nodes;
	unsigned char total_translated_nodes;
	unsigned char total_scaled_nodes;
	float error_value;
	float compression_rate;
	unsigned long translation_offset;
	unsigned long scale_offset;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

extern "C" void * __stdcall XMemSet(void * destination, int c, unsigned long size);
extern "C" void * __stdcall XMemCpy(void * destination, void const * source, unsigned long size);
extern long abs(long value);

struct animation_aiming_screen_bounds;
struct s_animation_codec_header;
struct s_blend_screen_data;
struct s_blend_screen_delaunay_triangle;


enum
{
    k_no_blend = 0,
    k_weighted_replacement_blend = 1,
    k_overlay_blend = 2,
    k_weighted_overlay_blend = 3,
    k_retargeted_replacement_blend = 4,
    k_weighted_retargeted_replacement_blend = 5,
    k_no_remapping = 0,
    k_remap_nodes = 1,
};

enum
{
    k_maximum_animation_nodes = 255,
    k_max_nodes_per_animation = 255,
    k_animation_codec_count = 10,
};

#ifndef BIT_VECTOR_SIZE_IN_LONGS
#define BIT_VECTOR_SIZE_IN_LONGS(x) (((x) + 31) >> 5)
#endif

typedef c_big_flags_typed_no_init<long, 256> c_node_flags;

struct __declspec(align(128)) s_base_orientation_workspace
{
    s_static_array<real_orientation, k_maximum_animation_nodes> base_orientations;
};

struct __declspec(align(128)) s_animation_solver_workspace
{
    s_static_array<real_orientation, k_maximum_animation_nodes> intermediate_orientations;
    s_static_array<real_orientation, k_maximum_animation_nodes> temp_orientations_b;
};

class c_scoped_animation_workspace :
    public s_animation_solver_workspace
{
public:
    c_scoped_animation_workspace(void);
    ~c_scoped_animation_workspace(void);
};

struct s_payload_node_codec_pairs_array
{
    s_payload_node_codec_pairs_array(void) : count(0) {}
    short count;
    struct { unsigned char target_node; unsigned char codec_index; } pairs[255];
};

class c_node_component_flags
{
public:
    c_node_component_flags(void) { clear(); }
    c_node_component_flags(c_node_component_flags const * other) { copy(other); }
    ~c_node_component_flags(void) {}
    void clear(void) { XMemSet(this, 0, sizeof(*this)); }
    void copy(c_node_component_flags const * other) { XMemCpy(this, other, sizeof(*this)); }
    void or(c_node_component_flags const * other) { rotation |= other->rotation; translation |= other->translation; scale |= other->scale; }
    void and(c_big_flags_typed_no_init<long, 256> const * mask) { rotation &= *mask; translation &= *mask; scale &= *mask; }

    c_big_flags_typed_no_init<long, 256> rotation;
    c_big_flags_typed_no_init<long, 256> translation;
    c_big_flags_typed_no_init<long, 256> scale;
};

enum e_animation_computation_flags
{
    _animation_computation_flag_0 = 0,
    _animation_computation_flag_1,
    _animation_computation_flag_2,
    k_animation_computation_flag_count,
};





enum e_triangulation_blend_weight_type
{
    _triangulation_blend_weight_type_0 = 0,
    _triangulation_blend_weight_type_1,
    _triangulation_blend_weight_type_2,
    k_triangulation_blend_weight_type_count,
};

template<unsigned int k_count>
struct s_numberof_sizeof_proxy_result { char value[k_count]; };
template<unsigned int k_count, typename t_type, unsigned int k_array_count>
s_numberof_sizeof_proxy_result<k_count> * numberof_sizeof_proxy(t_type const (&)[k_array_count]);

inline long count_consecutive_low_bits_set(long bits)
{
    long inv_bits = ~bits;
    long table_index = abs((-inv_bits & inv_bits) % 37);
#line 177
    assert_tag_debug_untracked_jul_11_2011(177, table_index>=0 && table_index<(sizeof(*numberof_sizeof_proxy<(sizeof((g_bit_count_table))/sizeof((g_bit_count_table)[0]))>((g_bit_count_table)))));
    long result = g_bit_count_table[table_index];
#line 179
    assert_tag_debug_untracked_jul_11_2011(179, !result || (inv_bits&((1<<result)-1))==0);
#line 180
    assert_tag_debug_untracked_jul_11_2011(180, result>=0 && result<=32);
    return result;
}

inline long count_consecutive_low_bits_clear(long bits)
{
    long table_index = abs((-bits & bits) % 37);
#line 188
    assert_tag_debug_untracked_jul_11_2011(188, table_index>=0 && table_index<(sizeof(*numberof_sizeof_proxy<(sizeof((g_bit_count_table))/sizeof((g_bit_count_table)[0]))>((g_bit_count_table)))));
    long result = g_bit_count_table[table_index];
#line 190
    assert_tag_debug_untracked_jul_11_2011(190, !result || (bits&((1<<result)-1))==0);
#line 191
    assert_tag_debug_untracked_jul_11_2011(191, result>=0 && result<=32);
    return result;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ANIMATION_COMPUTE_ORIENTATIONS_INTERFACE_H__
