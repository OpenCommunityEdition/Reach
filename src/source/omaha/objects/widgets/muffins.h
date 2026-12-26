#pragma once
#ifndef __MUFFINS_H__
#define __MUFFINS_H__

/* ---------- headers */

#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\math\function_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    MUFFIN_DEFINITION_TAG = 'mffn',
};

enum e_muffin_type_flags
{
    _muffin_type_debug_disable_bit = 0,
    _muffin_type_jump_to_marker_on_transition_bit = 1,
    k_muffin_type_flag_count,
};

/* ---------- definitions */

struct s_data_array;

struct s_muffin_scalar_function
{
    c_function_definition mapping;
};

struct s_muffin_marker
{
    long name;
    short muffinage_chance;
    unsigned short allowed_muffin_types;
};

struct s_muffin_type
{
    short permutation_index;                    // 0x00
    unsigned short flags;                       // 0x02
    float delay_min;                            // 0x04
    float delay_max;                            // 0x08
    float scale_min;                            // 0x0C
    float scale_max;                            // 0x10
    c_function_definition growth_function;      // 0x14
    float growth_time;                          // 0x28
    c_function_definition scale_noise_function; // 0x2C
    float jiggle_amount;                        // 0x40
    float jiggle_spring_length;                 // 0x44
    float jiggle_spring_strength;               // 0x48
    float jiggle_velocity_damp;                 // 0x4C
    float jiggle_max_velocity;                  // 0x50
    float lifetime_min;                         // 0x54
    float lifetime_max;                         // 0x58
    float immortal_percentage;                  // 0x5C
    s_tag_reference death_effect;               // 0x60

    void set_defaults(void);
    void postprocess(bool for_editor);
};

struct s_muffin_definition
{
    s_tag_reference render_model;                // 0x00
    s_tag_block render_model_permutation_names;  // 0x10
    long render_model_permutation_count;         // 0x1C
    s_tag_block muffin_markers;                  // 0x20
    s_tag_block muffin_types;                    // 0x2C

    static s_muffin_definition const * get(long tag_index);
    static bool postprocess(long tag_index, void * definition_data, bool for_editor);
    s_muffin_type * get_muffin_type(long index) const;
    long * get_render_model_permutation_name(long index) const;
    void link_render_model(void);
    void remove_invalid_links(void);
};

struct s_muffin_datum
{
    struct s_muffin
    {
        enum e_flags
        {
            _muffin_initialize_bit = 0,
            _muffin_visible_bit = 1,
            _muffin_dead_bit = 2,
            _muffin_immortal_bit = 3,
            _muffin_matrices_valid_bit = 4,
            k_num_flags,
        };

        unsigned char flags;                            // 0x00
        unsigned char type_index;                       // 0x01
        unsigned char attached_node_index;              // 0x02
        unsigned char mesh_index;                       // 0x03
        unsigned short event_delay;                     // 0x04
        unsigned char scale;                            // 0x06
        unsigned char unused;                           // 0x07
        long marker_name;                               // 0x08
        long birth_time;                                // 0x0C
        real_point3d jiggle_position;                   // 0x10
        vector3d jiggle_velocity;                       // 0x1C
        real_matrix4x3 fixed_node_to_muffin_matrix;     // 0x28
        real_matrix4x3 fixed_world_to_muffin_matrix;    // 0x5C
        real_matrix4x3 jiggle_world_to_muffin_matrix;   // 0x90

        void calculate_jiggle_target_position(real_point3d * target_position, s_muffin_type const * type) const;
        void calculate_jiggle(s_muffin_type const * type);
        void kill_muffin(s_muffin_datum const * muffin, s_muffin_type const * type);
    };

    short identifier;           // 0x00
    unsigned char unused;       // 0x02
    unsigned char muffin_count; // 0x03
    s_muffin muffins[32];       // 0x04
    long definition_index;      // 0x1884
    long object_index;          // 0x1888
    float time_accumulator;     // 0x188C

    static s_muffin_datum * get(long muffin_datum_index);
};

class c_global_muffin_type_struct_vtable
{
public:
    static bool on_new_proc(void * data);
};

/* ---------- prototypes */

extern void __tls_set_g_muffin_data_allocator(void * new_address);
extern void muffins_update(float dt);
extern void script_muffins_create(char const * name, long object_index);
extern void muffins_create(long muffin_definition_index, long object_index);
extern void muffins_transfer_to_new_object(long old_object_index, long new_object_index);
extern bool object_has_muffins(long object_index);
extern long muffins_new(long muffin_definition_index, long object_index, real_matrix4x3 * unattached_matrix);
extern void muffins_delete(long muffin_datum_index);
extern void muffins_initialize(void);
extern void muffins_initialize_for_new_map(void);
extern void muffins_dispose_from_old_map(void);
extern void muffins_dispose(void);
extern void muffins_render_opaque(long muffin_index, long entry_point);
extern void muffins_render_debug(long object_index, long muffin_index);
extern bool muffins_get_is_transparent(long muffin_index);
extern void muffins_render_transparent(void const * user_data, long context);
extern void muffins_get_sorting_position(long widget_index, real_point3d * position);
extern void muffins_transfer(long object_widget_index, long old_object_index, long new_object_index);
extern void muffin_link_to_render_model_callback(long tag_index, long field, char * buffer, long buffer_size);

/* ---------- globals */

extern s_tag_struct_definition muffin_permutation_name_block_struct_definition;
extern s_tag_block_definition muffin_permutation_name_block;
extern s_tag_struct_definition global_muffin_type_struct;
extern s_tag_block_definition global_muffin_type_block;
extern s_tag_struct_definition muffin_marker_block_struct_definition;
extern s_tag_block_definition muffin_marker_block;
extern s_custom_tool_command_definition muffin_link_to_render_model_definition;
extern s_tag_struct_definition muffin_block_struct_definition;
extern s_tag_block_definition muffin_block;
extern s_tag_group muffin_group;
extern bool g_render_debug_muffins;
extern bool g_render_muffins;
extern __declspec(thread) s_data_array * muffin_data;
extern t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_muffin_data_allocator> g_muffin_data_allocator;

/* ---------- public code */

#endif // __MUFFINS_H__

