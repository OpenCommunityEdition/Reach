#pragma once
#ifndef __RENDER_METHOD_TYPES_H__
#define __RENDER_METHOD_TYPES_H__

/* ---------- headers */

#include <omaha/cseries/cseries.h>
#include <foundation/baselib/datatypes/static_array.h>
#include <omaha/math/color_math.h>
#include <omaha/game/materials.h>
#include <omaha/tag_files/tag_group_locations.h>

#include <omaha/tag_files/tag_group_definitions.h>
#include <omaha/math/function_definitions.h>
#include <omaha/tag_files/string_ids.h>

/* ---------- constants */

/* ---------- definitions */

struct s_render_method_animated_parameter
{
    long type;
    long input_name;
    long range_name;
    float time_period;
    c_function_definition function;
};

struct s_render_method_parameter
{
    long name;
    long type;
    s_tag_reference bitmap;
    float real_value;
    long int_value;
    unsigned short flags;
    unsigned char bitmap_options[12];
    unsigned short mip_bias;
    s_tag_block animated_parameters;

    void clone(s_render_method_parameter const *other);
};

struct s_render_method_definition_category;

class c_render_method_definition
{
public:
    static c_render_method_definition const *get(long index);
    long get_category_index_by_name(char const *name) const;
    short get_category_count(void) const;
    s_render_method_definition_category const *get_category(short category_index) const;
    bool use_automatic_macros(void) const;
    s_tag_reference const * get_shared_vertex_shader_reference(void) const
    {
        return reinterpret_cast<s_tag_reference const *>(reinterpret_cast<unsigned char const *>(this) + 0x44);
    }
};

struct s_render_method_postprocess_definition
{
    union
    {
    unsigned char data[108];
        struct
        {
            unsigned char unknown_00[0x10];
            s_tag_block m_textures;
        };
    };
    long flags;
    unsigned char runtime_extra[0xAC - 0x70];
    enum e_runtime_queryable_property
    {
        _query_blend_map = 0,
        _query_mux_scale = 25,
        _query_mux_bias = 26,
        _query_mux_count = 27,
        k_runtime_queryable_properties_count = 28,
    };
    bool sample_texture(e_runtime_queryable_property property, real_point2d uv, long filter, argb_color * color) const;
    bool query_real_constant(e_runtime_queryable_property property, vector4d * value) const;
    bool query_property_exists(e_runtime_queryable_property property) const;
};

struct s_render_method_option_parameter
{
    unsigned char data[32];
    float default_real;
};

class c_render_method
{
public:
    s_tag_reference definition;
    s_tag_reference reference_shader;
    s_tag_block options;
    s_tag_block parameters;
    s_tag_block postprocess;
    unsigned char runtime_data[23];
    unsigned char version;
    unsigned char runtime_flags[8];

    static void on_save(long index);
    short get_selected_option(short category) const;
    void set_selected_option(short category, short option) const;
    short get_option_count() const;
    c_render_method const *get_reference_shader(unsigned long group, bool for_editor);
    void fix_template_options(c_render_method_definition const *definition, c_render_method const *reference, bool force);
    void append_parameters_from_reference_shader(c_render_method const *reference);
    static c_render_method const *get(long tag_index);
    static bool get_is_transparent(long tag_index);
    static long get_culling_mode(long tag_index);
    static bool get_is_transparent_for_rendering(long tag_index);
    static bool get_is_decal(long tag_index);
    s_render_method_postprocess_definition *get_postprocess_definition();
    s_render_method_postprocess_definition const *get_postprocess_definition() const;
    s_render_method_option_parameter const *get_default_parameter(char const *category, char const *name) const;
    s_render_method_parameter *find_parameter_editable(long name, long type);
    bool set_category_option(char const *category, char const *option);
    long find_parameter_index(long name, long type) const;
    short add_parameter();
    s_render_method_parameter *get_parameter_modifiable(short index) const;
    s_render_method_parameter const *get_parameter(short index) const;
    bool test_category_option(char const *category, char const *option) const;
    static s_render_method_animated_parameter *get_animated_parameter_modifiable(s_render_method_parameter *parameter, short index);
};

class c_render_method_shader : public c_render_method
{
public:
    enum e_meta_parameter_direction
    {
        _to_roughness,
        _to_power
    };

    long material_name;

    static void missing_shader_proc(unsigned long, char const *, unsigned long, unsigned long, char const *, long *);
    static c_render_method_shader const *get(long index);
    static void version_update(long index, c_render_method_shader *shader);
    static void update_approximate_specular_type(c_render_method_shader *shader);
    static bool copy_across_specular_color_parameters(c_render_method_shader *shader, e_meta_parameter_direction direction);
    static bool find_parameter_indices(c_render_method_shader const *shader, long const *names, long const *types, long count, long *indices);
    static bool postprocess_shader(long index, void *block, bool for_editor);
    static bool new_block_proc(void *block);
    static void convert_parameter_roughness_to_power(s_render_method_parameter *parameter);
    static void convert_parameter_power_to_roughness(s_render_method_parameter *parameter);
    static long copy_or_create_parameter(c_render_method_shader *shader, long source_index, long name, long type, void (*convert)(s_render_method_parameter *));
    static void copy_across_power_to_roughness(c_render_method_shader *shader, e_meta_parameter_direction direction);
};

class c_render_method_shader_custom : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_halogram : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_fur : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_fur_stencil : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_foliage : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_glass : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_skin : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_cortana : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_terrain : public c_render_method
{
public:
    static bool new_block_proc(void *block);
    static bool postprocess_shader(long index, void *block, bool for_editor);
    static void version_update(long index, c_render_method_shader_terrain *shader);
    static c_render_method_shader_terrain const *get(long index);
    s_static_array<long, 4> material_names;
    s_static_array<c_global_material_type, 4> materials;
    bool single_material;
};

class c_render_method_shader_mux_material : public c_render_method_shader
{
public:
    static bool new_block_proc(void *block);
    static bool postprocess_shader(long index, void *block, bool for_editor);
};

class c_render_method_shader_mux : public c_render_method
{
public:
    static bool new_block_proc(void *block);
    static bool postprocess_shader(long index, void *block, bool for_editor);
    static void version_update(long index, c_render_method_shader_mux *shader);
    static c_render_method_shader_mux const *get(long index);
    s_static_array<long, 8> material_names;
    s_static_array<c_global_material_type, 8> materials;
    bool single_material;
};

class c_render_method_shader_particle : public c_render_method
{
public:
    static bool new_block_proc(void *block);
    float defaults[9];
    s_tag_reference palette_texture;
};

class c_render_method_shader_contrail : public c_render_method
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_light_volume : public c_render_method
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_beam : public c_render_method
{
public:
    static bool new_block_proc(void *block);
};

class c_render_method_shader_decal : public c_render_method
{
public:
    static bool new_block_proc(void *block);
    static bool postprocess_shader(long index, void *block, bool for_editor);
    unsigned long specular_multiplier;
    bool get_specular_modulate(void) const { return specular_multiplier != 0xFF000000u; }
};

class c_render_method_shader_water : public c_render_method
{
public:
    static bool new_block_proc(void *block);
    static bool postprocess_shader(long index, void *block, bool for_editor);
    static void version_update(long index, c_render_method_shader_water *shader);
    bool is_ocean() const;
};

class c_render_method_shader_screen : public c_render_method_shader
{
public:
    signed char render_layer;
    signed char sort_order;
    unsigned char render_flags;

    static c_render_method_shader_screen const *get(long index);
    static bool new_block_proc(void *block);
};

/* ---------- prototypes */

float power_to_roughness(float power);
float roughness_to_power(float roughness);

extern void tag_reference_set_from_location(s_tag_reference *, e_tag_group_location, unsigned long, char const *);
extern void tag_unload(long index);
extern long tag_copy(long index);
extern long global_scenario_game_globals_index_get();
extern s_game_globals *scenario_try_and_get_game_globals();
extern unsigned long real_alpha_to_pixel32(float alpha);
extern unsigned long real_rgb_color_to_pixel32(rgb_color const *color);
extern float pow(float, float);

void render_method_shader_set_real_parameter(c_render_method_shader *, long, float, bool);
void render_method_shader_set_real_parameter(s_render_method_parameter *, long, float);
void render_method_shader_set_color_parameter(s_render_method_parameter *, long, rgb_color const *);

/* ---------- globals */

/* ---------- public code */

inline c_render_method_definition const *c_render_method_definition::get(long index)
{
    return static_cast<c_render_method_definition const *>(tag_get('rmdf', index));
}

#endif // __RENDER_METHOD_TYPES_H__

