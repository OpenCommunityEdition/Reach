#define __RENDER_MESH_IMPLEMENTATION__
/* ---------- headers */

#include <xtl.h>
#include <d3d9.h>
#include <d3d9gpu.h>
#include <pix.h>
#include <stdarg.h>
#include <math.h>
#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "graphicslib\render_globals.h"
#include "omaha\cache\physical_memory_map.h"
#include "omaha\cutscene\cinematics.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\geometry\geometry_definitions.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\math\real_math.h"
#include "omaha\models\model_skinning.h"
#include "omaha\profiler\profiler.h"
#include "omaha\rasterizer\rasterizer_geometry.h"
#include "omaha\rasterizer\rasterizer_main.h"
#include "omaha\rasterizer\rasterizer_performance_throttles.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_shaders.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\render\lighting_interface.h"
#include "omaha\render\render_information.h"
#include "omaha\render\render_mesh.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\render_methods\render_method_types.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

#define assert_msg(expression, message, file, line) do { if(!(expression) && !assert_handle(message, file, line)) { do { if(assert_is_debugger_present()) { __debugbreak(); } else { assert_halt(); } } while(0); } } while(0)
#define k_render_mesh_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\render_mesh.cpp"
#define k_rasterizer_shaders_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_shaders.h"
#define k_rasterizer_geometry_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_geometry.h"

enum
{
    k_gpu_scratch_buffer_size = 589824,
    k_gpu_scratch_vertex_count = 12288,
    k_gpu_scratch_export_vertex_count = 73728,
    k_skinning_constant_register = 16,
    k_skinning_matrix_limit = 70,
    k_skinning_constant_vector_count = 212,
    k_compression_constant_register = 12,
    k_compression_constant_vector_count = 3,
    k_tessellation_vertex_limit = 0x3000,
};

static long const k_tessellation_default_factor_bits[4] = { 0x7FC00000, 0, 0, 0x7FC00000 };
static vector4d const * const k_tessellation_default_constant =
    reinterpret_cast<vector4d const *>(k_tessellation_default_factor_bits);

/* ---------- prototypes */

extern void * tag_get(unsigned long group_tag, long tag_index);
extern char const * tag_get_name(long tag_index);
extern char const * tag_name_strip_path(char const * name);
extern void * tag_block_get_element_with_size(s_tag_block const * block, long index, long element_size);
extern bool is_tessellateable_shader(long shader_tag_index);
extern long get_tessellated_vertex_type(long vertex_type);
extern long cvsnzprintf(char * buffer, unsigned int buffer_size, char const * format, va_list arglist);

/* ---------- globals */

bool render_tessellated_mesh_enabled = false;
bool g_use_single_pass_rendering = false;
bool g_render_debug_foliage_enable = false;
bool g_imposter_cache_build = false;
bool g_imposter_capturing = false;
bool render_tessellated_wireframe_enabled = false;
bool g_force_single_pass_rendering = false;
bool g_disable_prt = false;
bool g_force_render_lightmap_mesh = false;
bool g_render_mesh_part_only = false;
bool g_render_state_cache_should_be_invalidated = false;
bool g_disable_render_state_cache_optimization = false;
c_gpu_scratch_buffer g_gpu_scratch_buffer;

/* ---------- inline definitions */

inline bool valid_real(real const & value)
{
    return (*reinterpret_cast<unsigned long const *>(&value) & 0x7F800000u) != 0x7F800000u;
}

inline float square_root(float x)
{
    return sqrt(x);
}

inline float dot_product3d(vector3d const * a, vector3d const * b)
{
    return a->i * b->i + a->j * b->j + a->k * b->k;
}

inline bool valid_realcmp(float x, float y)
{
    float delta = x - y;
    return valid_real(delta) && fabs(delta) < k_valid_real_epsilon;
}

inline bool valid_real_point3d(real_point3d const * p)
{
    return valid_real(p->x) && valid_real(p->y) && valid_real(p->z);
}

inline float magnitude_squared3d(vector3d const * v)
{
    return v->i * v->i + v->j * v->j + v->k * v->k;
}

inline bool valid_real_normal3d(vector3d const * n)
{
    return valid_realcmp(magnitude_squared3d(n), 1.0f);
}

inline bool valid_real_vector3d_axes3(vector3d const * f, vector3d const * l, vector3d const * u)
{
    return valid_real_normal3d(f)
        && valid_real_normal3d(l)
        && valid_real_normal3d(u)
        && valid_realcmp(dot_product3d(f, l), 0.0f)
        && valid_realcmp(dot_product3d(l, u), 0.0f)
        && valid_realcmp(dot_product3d(u, f), 0.0f);
}

inline bool valid_real_matrix4x3(real_matrix4x3 const * m)
{
    return valid_real(m->scale)
        && valid_real_vector3d_axes3(&m->forward, &m->left, &m->up)
        && valid_real_point3d(&m->position);
}

template<>
void s_static_string<256>::print_va(char const * format, va_list list)
{
    cvsnzprintf(m_string, 256, format, list);
}

c_string_builder::c_string_builder(char const * format, ...)
{
    // static_string.h inherits from s_static_string<256> instead of c_static_string<256>;
    // invoke the zero-overhead c_static_string<256> ctor directly without altering the header.
    reinterpret_cast<c_static_string<256> *>(this)->c_static_string<256>::c_static_string();
    va_list args;
    va_start(args, format);
    print_va(format, args);
    va_end(args);
}

c_string_builder::~c_string_builder(void)
{
}

inline unsigned long c_rasterizer_vertex_buffer::get_vertex_count(void) const
{
    return m_vertex_count;
}

inline D3DVertexBuffer * c_rasterizer_vertex_buffer::get_d3d_buffer(void) const
{
    return m_d3d_buffer;
}

inline long c_rasterizer_index_buffer::get_tessellated_primitive_type(void) const
{
    long result = NONE;
    switch (m_primitive_type)
    {
    case 0:
        break;
    case 1: result = 0; break;
    case 2: result = 1; break;
    case 3: result = 2; break;
    case 4:
        assert_decomp(false, k_rasterizer_geometry_file, 330);
        break;
    case 5: result = 4; break;
    case 6: result = 5; break;
    default:
        break;
    }
    return result;
}

inline long c_rasterizer_index_buffer::calc_primitive_number(long index_count) const
{
    long result = NONE;
    switch (m_primitive_type)
    {
    case 0: result = index_count; break;
    case 1: result = index_count / 2; break;
    case 2: result = index_count - 1; break;
    case 3: result = index_count / 3; break;
    case 4:
        assert_decomp(false, k_rasterizer_geometry_file, 296);
        break;
    case 5: result = index_count - 2; break;
    case 6: result = index_count / 4; break;
    default: break;
    }
    return result;
}

inline c_render_method const * c_render_method::get(long tag_index)
{
    return static_cast<c_render_method const *>(tag_get('rm  ', tag_index));
}

inline s_render_method_postprocess_definition const * c_render_method::get_postprocess_definition(void) const
{
    return static_cast<s_render_method_postprocess_definition const *>(
        tag_block_get_element_with_size(&postprocess, 0, sizeof(s_render_method_postprocess_definition)));
}

inline void c_rasterizer_shaders::begin_vertex_shader_constant(long start_register, long vector_count, vector4d ** constant_address)
{
    assert_decomp(c_rasterizer::get_device(), k_rasterizer_shaders_file, 245);
    c_rasterizer::get_device()->GpuBeginVertexShaderConstantF4(
        start_register,
        reinterpret_cast<__vector4 **>(constant_address),
        vector_count);
    assert_decomp(constant_address, k_rasterizer_shaders_file, 247);
}

inline void c_rasterizer_shaders::end_vertex_shader_constant(void)
{
    assert_decomp(c_rasterizer::get_device(), k_rasterizer_shaders_file, 252);
    c_rasterizer::get_device()->GpuEndVertexShaderConstantF4();
}

/* ---------- c_gpu_scratch_buffer */

c_gpu_scratch_buffer::c_gpu_scratch_buffer(void)
    : m_physical_memory_pool(NULL)
    , m_physical_memory_usable_address(NULL)
{
}

bool c_gpu_scratch_buffer::initialize(void)
{
    bool initialized = false;
    assert_decomp(m_physical_memory_pool == NULL, k_render_mesh_file, 81);
    {
        long buffer_size = k_gpu_scratch_buffer_size;
    }
    m_physical_memory_pool = _physical_memory_malloc(
        _memory_stage_game_initialize,
        "gpu scratch buffer physical section",
        k_gpu_scratch_buffer_size,
        0,
        k_render_mesh_file,
        86);
    if (m_physical_memory_pool != NULL)
    {
        physical_memory_make_range_write_combined(m_physical_memory_pool, k_gpu_scratch_buffer_size);
    }
    else
    {
        goto exit;
    }
    unsigned long buffer_address = reinterpret_cast<unsigned long>(m_physical_memory_pool);
    m_physical_memory_usable_address = reinterpret_cast<void *>((buffer_address >> 12) << 12);
    assert_msg(m_physical_memory_usable_address == reinterpret_cast<void *>(buffer_address), "m_physical_memory_usable_address == buffer_address", k_render_mesh_file, 98);
    e_vertex_buffer_declaration declaration = static_cast<e_vertex_buffer_declaration>(30);
    initialized = reinterpret_cast<c_rasterizer_vertex_buffer *>(m_vertex_buffer_storage)->create_in_place(
        declaration,
        k_gpu_scratch_vertex_count,
        reinterpret_cast<D3DVertexBuffer *>(m_d3d_vertex_buffer_storage),
        m_physical_memory_usable_address);
exit:
    return initialized;
}

bool c_gpu_scratch_buffer::is_initialized(void) const
{
    return m_physical_memory_usable_address != NULL;
}

void * c_gpu_scratch_buffer::get_buffer_address(void)
{
    return m_physical_memory_usable_address;
}

c_rasterizer_vertex_buffer * c_gpu_scratch_buffer::get_vertex_buffer(void)
{
    return reinterpret_cast<c_rasterizer_vertex_buffer *>(m_vertex_buffer_storage);
}

/* ---------- c_fast_constant_setter */

c_fast_constant_setter::c_fast_constant_setter(long start_register, long register_count, bool vertex_shader)
{
    m_mask = D3DTag_ShaderConstantMask(start_register, register_count);
    m_tag_index = vertex_shader
        ? D3DTag_Index(D3DTAG_VERTEXSHADERCONSTANTS)
        : D3DTag_Index(D3DTAG_PIXELSHADERCONSTANTS);
}

void c_fast_constant_setter::mark_dirty(D3DDevice * device)
{
    D3DTagCollection_Set(&device->m_Pending, m_tag_index, m_mask);
}

void c_fast_constant_setter::set_single_vertex_shader_constant_without_dirty(
    D3DDevice * device,
    long register_index,
    float x,
    float y,
    float z,
    float w)
{
    device->m_Constants.VertexShaderF[register_index].x = x;
    device->m_Constants.VertexShaderF[register_index].y = y;
    device->m_Constants.VertexShaderF[register_index].z = z;
    device->m_Constants.VertexShaderF[register_index].w = w;
}

void c_fast_constant_setter::set_single_vertex_shader_constant_vector_without_dirty(
    D3DDevice * device,
    long register_index,
    vector4d const * value)
{
    device->m_Constants.VertexShaderF[register_index].x = value->i;
    device->m_Constants.VertexShaderF[register_index].y = value->j;
    device->m_Constants.VertexShaderF[register_index].z = value->k;
    device->m_Constants.VertexShaderF[register_index].w = value->l;
}

/* ---------- public code */

void real_matrix4x3_to_s_model_skinning_matrix(s_model_skinning_matrix * destination, real_matrix4x3 const * source)
{
    if (!valid_real_matrix4x3(source))
    {
        char const * name = "matrix";
        assert_msg(
            valid_real(source->scale),
            static_cast<char const *>(c_string_builder("%s had a bad scale %f", name, source->scale)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_real_normal3d(&source->forward),
            static_cast<char const *>(c_string_builder("%s had a bad forward (%f,%f,%f)", name, source->forward.i, source->forward.j, source->forward.k)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_real_normal3d(&source->left),
            static_cast<char const *>(c_string_builder("%s had a bad left (%f,%f,%f)", name, source->left.i, source->left.j, source->left.k)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_real_normal3d(&source->up),
            static_cast<char const *>(c_string_builder("%s had a bad up (%f,%f,%f)", name, source->up.i, source->up.j, source->up.k)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_real_point3d(&source->position),
            static_cast<char const *>(c_string_builder("%s had a bad position (%f,%f,%f)", name, source->position.x, source->position.y, source->position.z)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_realcmp(dot_product3d(&source->forward, &source->left), 0.0f),
            static_cast<char const *>(c_string_builder("%s had a forward (%f,%f,%f) not perpendicular to left (%f,%f,%f)", name, source->forward.i, source->forward.j, source->forward.k, source->left.i, source->left.j, source->left.k)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_realcmp(dot_product3d(&source->up, &source->left), 0.0f),
            static_cast<char const *>(c_string_builder("%s had a up (%f,%f,%f) not perpendicular to left (%f,%f,%f)", name, source->up.i, source->up.j, source->up.k, source->left.i, source->left.j, source->left.k)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_realcmp(dot_product3d(&source->forward, &source->up), 0.0f),
            static_cast<char const *>(c_string_builder("%s had a forward (%f,%f,%f) not perpendicular to up (%f,%f,%f)", name, source->forward.i, source->forward.j, source->forward.k, source->up.i, source->up.j, source->up.k)),
            k_render_mesh_file,
            135);
        assert_msg(
            valid_real_matrix4x3(source),
            static_cast<char const *>(c_string_builder("%s: assert_valid_real_matrix4x3", name)),
            k_render_mesh_file,
            135);
    }

    destination->x.i = source->scale * source->forward.i;
    destination->x.j = source->scale * source->left.i;
    destination->x.k = source->scale * source->up.i;
    destination->x.l = source->position.x;
    destination->y.i = source->scale * source->forward.j;
    destination->y.j = source->scale * source->left.j;
    destination->y.k = source->scale * source->up.j;
    destination->y.l = source->position.y;
    destination->z.i = source->scale * source->forward.k;
    destination->z.j = source->scale * source->left.k;
    destination->z.k = source->scale * source->up.k;
    destination->z.l = source->position.z;
}

void s_model_skinning_matrix_to_real_matrix4x3(real_matrix4x3 * destination, s_model_skinning_matrix const * source)
{
    float scale = square_root(SQR(source->x.i) + SQR(source->y.i) + SQR(source->z.i));
    float safe_scale;
    if (scale > 0.0001f)
    {
        safe_scale = scale;
    }
    else
    {
        safe_scale = 0.0001f;
    }
    float inverse_scale = 1.0f / safe_scale;
    destination->scale = scale;
    destination->forward.i = inverse_scale * source->x.i;
    destination->forward.j = inverse_scale * source->y.i;
    destination->forward.k = inverse_scale * source->z.i;
    destination->left.i = inverse_scale * source->x.j;
    destination->left.j = inverse_scale * source->y.j;
    destination->left.k = inverse_scale * source->z.j;
    destination->up.i = inverse_scale * source->x.k;
    destination->up.j = inverse_scale * source->y.k;
    destination->up.k = inverse_scale * source->z.k;
    destination->position.x = source->x.l;
    destination->position.y = source->y.l;
    destination->position.z = source->z.l;
}

void render_mesh_submit_compression(s_compression_info const * compression_info)
{
    static c_fast_constant_setter compression_setter(k_compression_constant_register, k_compression_constant_vector_count, true);

    compression_setter.set_single_vertex_shader_constant_without_dirty(
        c_rasterizer::get_device(),
        12,
        compression_info->position_bounds.x1 - compression_info->position_bounds.x0,
        compression_info->position_bounds.y1 - compression_info->position_bounds.y0,
        compression_info->position_bounds.z1 - compression_info->position_bounds.z0,
        1.0f);
    compression_setter.set_single_vertex_shader_constant_without_dirty(
        c_rasterizer::get_device(),
        13,
        compression_info->position_bounds.x0,
        compression_info->position_bounds.y0,
        compression_info->position_bounds.z0,
        0.0f);
    compression_setter.set_single_vertex_shader_constant_without_dirty(
        c_rasterizer::get_device(),
        14,
        compression_info->texcoord_bounds.x1 - compression_info->texcoord_bounds.x0,
        compression_info->texcoord_bounds.y1 - compression_info->texcoord_bounds.y0,
        compression_info->texcoord_bounds.x0,
        compression_info->texcoord_bounds.y0);
    compression_setter.mark_dirty(c_rasterizer::get_device());
}

void render_mesh_submit_compression_instance_optimized(s_compression_optimized_info const * compression_info)
{
    static c_fast_constant_setter instance_compression_setter(k_compression_constant_register, k_compression_constant_vector_count, true);

    instance_compression_setter.set_single_vertex_shader_constant_vector_without_dirty(
        c_rasterizer::get_device(),
        12,
        &compression_info->position_scale);
    instance_compression_setter.set_single_vertex_shader_constant_vector_without_dirty(
        c_rasterizer::get_device(),
        13,
        &compression_info->position_offset);
    instance_compression_setter.set_single_vertex_shader_constant_vector_without_dirty(
        c_rasterizer::get_device(),
        14,
        &compression_info->texcoord_transform);
    instance_compression_setter.mark_dirty(c_rasterizer::get_device());
}

void render_mesh_submit_compression_with_constant_scale(s_compression_info const * compression_info, float scale)
{
    s_compression_shader_constants constants;
    set_real_vector4d(
        &constants.position_offset,
        compression_info->position_bounds.x0 * scale,
        compression_info->position_bounds.y0 * scale,
        compression_info->position_bounds.z0 * scale,
        0.0f);
    set_real_vector4d(
        &constants.position_scale,
        (compression_info->position_bounds.x1 - compression_info->position_bounds.x0) * scale,
        (compression_info->position_bounds.y1 - compression_info->position_bounds.y0) * scale,
        (compression_info->position_bounds.z1 - compression_info->position_bounds.z0) * scale,
        1.0f);
    set_real_vector4d(
        &constants.texcoord_bounds,
        compression_info->texcoord_bounds.x1 - compression_info->texcoord_bounds.x0,
        compression_info->texcoord_bounds.y1 - compression_info->texcoord_bounds.y0,
        compression_info->texcoord_bounds.x0,
        compression_info->texcoord_bounds.y0);
    c_rasterizer_shaders::set_vertex_shader_constant(
        k_compression_constant_register,
        k_compression_constant_vector_count,
        &constants.position_scale);
}

void render_mesh_submit_rigid_matrix(real_matrix4x3 const * matrix)
{
    s_model_skinning_matrix skinning_matrix;
    real_matrix4x3_to_s_model_skinning_matrix(&skinning_matrix, matrix);
    if (c_render_globals::get_skinning_constants_owned())
    {
        vector4d * constants;
        c_rasterizer_shaders::begin_vertex_shader_constant(k_skinning_constant_register, 4, &constants);
        *reinterpret_cast<s_model_skinning_matrix *>(constants) = skinning_matrix;
        c_rasterizer_shaders::end_vertex_shader_constant();
    }
    else
    {
        c_rasterizer_shaders::set_vertex_shader_constant(
            k_skinning_constant_register,
            3,
            reinterpret_cast<vector4d const *>(&skinning_matrix));
    }
}

bool part_is_renderable_inline(s_part const * part)
{
    return part->specialized_render == 0;
}

bool part_is_renderable(s_part const * part, geometry_material const * materials, long material_count)
{
    bool renderable = part_is_renderable_inline(part);
    renderable = renderable
        || (g_force_render_lightmap_mesh
            && static_cast<unsigned char>(part->part_type) != static_cast<unsigned char>(5)
            && part->render_method_index != NONE
            && materials[part->render_method_index].render_method.index != NONE);
    assert_decomp(
        VALID_INDEX(part->render_method_index, material_count) || (part->render_method_index == NONE),
        k_render_mesh_file,
        274);
    if (renderable)
    {
        assert_decomp(
            part->render_method_index!=NONE && (materials[part->render_method_index].render_method.index!=NONE),
            k_render_mesh_file,
            277);
    }
    return renderable;
}

void render_mesh_submit_matrices(real_matrix4x3 const * matrices, long matrix_count)
{
    if (c_render_globals::get_skinning_constants_owned())
    {
        vector4d * constants = NULL;
        c_rasterizer_shaders::begin_vertex_shader_constant(k_skinning_constant_register, k_skinning_constant_vector_count, &constants);
        for (long index = 0; index < matrix_count; ++index)
        {
            real_matrix4x3_to_s_model_skinning_matrix(
                &reinterpret_cast<s_model_skinning_matrix *>(constants)[index],
                &matrices[index]);
        }
        c_rasterizer_shaders::end_vertex_shader_constant();
    }
    else
    {
        s_model_skinning_matrix default_skinning_matrices[k_skinning_matrix_limit];
        for (long index = 0; index < matrix_count; ++index)
        {
            s_model_skinning_matrix skinning_matrix;
            real_matrix4x3_to_s_model_skinning_matrix(&skinning_matrix, &matrices[index]);
            c_rasterizer_shaders::set_vertex_shader_constant(
                k_skinning_constant_register + index * 3,
                3,
                reinterpret_cast<vector4d const *>(&skinning_matrix));
        }
        c_rasterizer_shaders::set_vertex_shader_constant(
            k_skinning_constant_register + matrix_count * 3,
            (k_skinning_matrix_limit - matrix_count) * 3,
            reinterpret_cast<vector4d const *>(default_skinning_matrices));
    }
}

void render_mesh_submit_skinning(s_model_skinning_matrix const * matrices, long matrix_count)
{
    if (c_render_globals::get_skinning_constants_owned())
    {
        vector4d * constants;
        c_rasterizer_shaders::begin_vertex_shader_constant(k_skinning_constant_register, k_skinning_constant_vector_count, &constants);
        memcpy(constants, matrices, matrix_count * 3 * sizeof(vector4d));
        c_rasterizer_shaders::end_vertex_shader_constant();
    }
    else
    {
        s_model_skinning_matrix default_skinning_matrices[k_skinning_matrix_limit];
        c_rasterizer_shaders::set_vertex_shader_constant(
            k_skinning_constant_register,
            matrix_count * 3,
            reinterpret_cast<vector4d const *>(matrices));
        if (matrix_count < k_skinning_matrix_limit)
        {
            c_rasterizer_shaders::set_vertex_shader_constant(
                k_skinning_constant_register + matrix_count * 3,
                (k_skinning_matrix_limit - matrix_count) * 3,
                reinterpret_cast<vector4d const *>(default_skinning_matrices));
        }
    }
    c_rasterizer::last_skinning_matrix_pointer_of_this_frame = matrices;
    c_rasterizer::last_skinning_matrix_count_of_this_frame = matrix_count;
}

void render_dynamic_mesh(
    void const * vertices,
    long primitive_count,
    long render_method_index,
    long cull_mode,
    long pass,
    s_shader_extern_info const * extern_info,
    bool triangle_strip)
{
    bool submitted = true;
    bool has_lighting = false;
    assert_decomp(!g_render_mesh_part_only, k_render_mesh_file, 379);
    if (extern_info != NULL)
    {
        render_method_submit_data(global_structure_bsp_first_active_index_get(), extern_info);
        has_lighting = c_lighting_interface::setup_object_lighting_for_pass(
            reinterpret_cast<render_lighting const *>(&extern_info->lighting),
            0.0f,
            static_cast<e_pass>(pass));
    }
    c_rasterizer_states::set_cull_mode(static_cast<e_cull_mode>(cull_mode));
    if (render_method_index != NONE)
    {
        c_render_method const * render_method = c_render_method::get(render_method_index);
        e_entry_point entry_point = select_entry_point_for_pass(
            static_cast<e_pass>(pass),
            _lighting_policy_modifier_default);
        submitted = render_method_submit(
            render_method_index,
            render_method,
            static_cast<e_vertex_type>(0),
            static_cast<e_transfer_vector_vertex_types>(0),
            entry_point);
    }
    if (submitted)
    {
        c_rasterizer::draw_primitive_up(
            triangle_strip ? _primitive_type_triangle_strip : _primitive_type_triangle_list,
            primitive_count,
            vertices,
            28);
    }
    if (extern_info != NULL)
    {
        render_method_submit_valid(false);
    }
}

void render_mesh_part_default(
    s_render_geometry const * geometry,
    s_mesh const * mesh,
    s_part const * part,
    e_entry_point entry_point,
    e_pass pass,
    unsigned long const * visibility_mask,
    s_tag_reference const * render_method,
    long subpart_offset)
{
    assert_decomp(mesh->lighting_policy < k_number_of_lighting_policies, k_render_mesh_file, 439);
    assert_decomp(part->render_method_index>=0, k_render_mesh_file, 441);

    e_cull_mode previous_cull_mode;
    {
        c_rasterizer_index_buffer * index_buffer = render_geometry_get_index_buffer(geometry, static_cast<unsigned short>(mesh->index_buffer_index));
        bool submitted = true;
        {
            e_cull_mode desired_cull_mode;
            {
                long prt_vertex_type_storage;
                {
                    c_render_method const * method;
    c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_standard);
    c_rasterizer_shaders::set_vertex_stream(vertex_buffer);

    if (pass == _pass_static_lighting || pass == _pass_single_pass_lighting || render_lightmap_debug_mode > 0)
    {
        if (entry_point == _entry_point_static_lighting_per_pixel
            || entry_point == _entry_point_static_lighting_per_pixel_18
            || entry_point == _entry_point_vertex_color_lighting
            || entry_point == _entry_point_lightmap_debug_mode)
        {
            c_rasterizer_vertex_buffer const * secondary_vertex_buffer = NULL;
            if (mesh->vertex_buffer_indices[_vertex_buffer_usage_vert_color] != 0xFFFF)
            {
                secondary_vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_vert_color);
            }
            else if ((pass == _pass_static_lighting || pass == _pass_single_pass_lighting)
                && mesh->vertex_buffer_indices[_vertex_buffer_usage_lightmap_uv] != 0xFFFF)
            {
                secondary_vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_lightmap_uv);
            }
            if (secondary_vertex_buffer != NULL)
            {
                c_rasterizer_shaders::set_vertex_stream(secondary_vertex_buffer);
            }
        }
        if (mesh->vertex_buffer_indices[_vertex_buffer_usage_prt] != 0xFFFF)
        {
            c_rasterizer_vertex_buffer const * prt_vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_prt);
            c_rasterizer_shaders::set_vertex_stream(prt_vertex_buffer);
        }
    }

    if (render_debug_pix_events)
    {
        char const * shader_name = tag_name_strip_path(tag_get_name(render_method->index));
        RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], shader_name);
    }

    method = c_render_method::get(render_method->index);
    previous_cull_mode = c_rasterizer_states::get_cull_mode();
    desired_cull_mode = static_cast<e_cull_mode>(c_render_method::get_culling_mode(render_method->group_tag));
    if (desired_cull_mode == previous_cull_mode)
    {
        previous_cull_mode = _cull_mode_none;
    }
    else
    {
        c_rasterizer_states::set_cull_mode(desired_cull_mode);
    }

    prt_vertex_type_storage = mesh->prt_vertex_type;
    submitted = render_method_submit(
        render_method->index,
        method,
        static_cast<e_vertex_type>(mesh->vertex_type),
        static_cast<e_transfer_vector_vertex_types>(prt_vertex_type_storage),
        entry_point);

    if (submitted)
    {
        if (pass == _pass_albedo)
        {
            c_render_method_shader_decal const * decal_shader = static_cast<c_render_method_shader_decal const *>(method);
            if (decal_shader->get_specular_modulate())
            {
                c_rasterizer_states::set_color_write_enable(0, 15);
                c_rasterizer_states::set_separate_alpha_blend_mode(_separate_alpha_blend_constant_alpha);
                c_rasterizer_states::set_blend_factor(decal_shader->specular_multiplier);
            }
            else
            {
                c_rasterizer_states::set_color_write_enable(0, 7);
            }
        }

        if (visibility_mask == NULL && NONE == subpart_offset)
        {
            c_render_information::add_index_count(part->index_count);
            c_render_information::add_vertex_count(part->budget_vertex_count);
            c_rasterizer::draw_indexed_primitive(
                index_buffer,
                0,
                vertex_buffer->get_vertex_count(),
                part->index_start,
                part->index_count);
        }
        else if (NONE != subpart_offset)
        {
            s_subpart const * subpart = static_cast<s_subpart const *>(
                tag_block_get_element_with_size(&mesh->subparts, part->subpart_start + subpart_offset, sizeof(s_subpart)));
            c_render_information::add_index_count(subpart->index_count);
            c_render_information::add_vertex_count(subpart->budget_vertex_count);
            c_rasterizer::draw_indexed_primitive(
                index_buffer,
                0,
                vertex_buffer->get_vertex_count(),
                subpart->index_start,
                subpart->index_count);
        }
        else
        {
            long batch_end;
            {
                long batch_start = NONE;
                batch_end = NONE;
                for (long subpart_offset_index = 0; subpart_offset_index < part->subpart_count; ++subpart_offset_index)
            {
                if ((visibility_mask[subpart_offset_index >> 5] & (1u << (subpart_offset_index & 31))) != 0)
                {
                    s_subpart const * subpart = static_cast<s_subpart const *>(
                        tag_block_get_element_with_size(&mesh->subparts, part->subpart_start + subpart_offset_index, sizeof(s_subpart)));
                    if (batch_start == NONE)
                    {
                        batch_start = subpart->index_start;
                        batch_end = subpart->index_start + subpart->index_count - 1;
                    }
                    else if (subpart->index_start != batch_end + 1)
                    {
                        c_render_information::add_index_count(batch_end - batch_start + 1);
                        c_rasterizer::draw_indexed_primitive(
                            index_buffer,
                            0,
                            vertex_buffer->get_vertex_count(),
                            batch_start,
                            batch_end - batch_start + 1);
                        batch_start = subpart->index_start;
                        batch_end = subpart->index_start + subpart->index_count - 1;
                    }
                    else
                    {
                        batch_end = subpart->index_start + subpart->index_count - 1;
                    }
                }
            }
            if (batch_start != NONE)
            {
                c_render_information::add_index_count(batch_end - batch_start + 1);
                c_render_information::add_vertex_count(part->budget_vertex_count);
                c_rasterizer::draw_indexed_primitive(
                    index_buffer,
                    0,
                    vertex_buffer->get_vertex_count(),
                    batch_start,
                    batch_end - batch_start + 1);
            }
            }
        }
    }
    else
    {
        generate_event(_event_warning, "render:mesh: failed to load entry point [%d] of shader: %s", entry_point, render_method->name);
    }

    RASTERIZER_PIX_END_EVENT();

    if (NONE != previous_cull_mode)
    {
        c_rasterizer_states::set_cull_mode(previous_cull_mode);
    }
    }
    }
    }
    }
}

bool is_tessellateable_mesh_part(
    s_render_geometry const * geometry,
    s_mesh const * mesh,
    s_part const * part,
    geometry_material const * materials)
{
    bool tessellateable = false;
    if (part->tessellation == 0)
    {
        goto exit;
    }
    {
        long render_method_index = materials[part->render_method_index].render_method.index;
        c_rasterizer_index_buffer * index_buffer = render_geometry_get_index_buffer(geometry, static_cast<unsigned short>(mesh->index_buffer_index));
        c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_standard);
        if (!is_tessellateable_shader(render_method_index))
        {
            goto exit;
        }
        long tessellated_primitive_type = index_buffer->get_tessellated_primitive_type();
        if (tessellated_primitive_type == NONE)
        {
            goto exit;
        }
        if (vertex_buffer->get_vertex_count() > k_tessellation_vertex_limit)
        {
            goto exit;
        }
        tessellateable = true;
    }
exit:
    return tessellateable;
}

void render_mesh_tessellated_region(
    s_render_geometry const * geometry,
    s_mesh const * mesh,
    s_part const ** const parts,
    short part_count,
    e_entry_point entry_point,
    geometry_material const * materials,
    float tessellation_factor)
{
    assert_decomp(geometry && materials, k_render_mesh_file, 696);

    GPU_MEMEXPORT_STREAM_CONSTANT export_stream_constant;
    long submit_vertex_type;
    {
        bool submitted;
        {
            c_rasterizer_index_buffer * index_buffer;
            {
                c_rasterizer_vertex_buffer const * secondary_vertex_buffer;
                {
                    long tessellated_primitive_type;
                    {
                        e_transfer_vector_vertex_types prt_vertex_type;
                        {
                            void * scratch_address;
                            D3DDevice * device;
                            {
                            index_buffer = render_geometry_get_index_buffer(geometry, static_cast<unsigned short>(mesh->index_buffer_index));
                            c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_standard);

                            tessellated_primitive_type = index_buffer->get_tessellated_primitive_type();
                            assert_decomp(NONE!=tessellated_primitive_type, k_render_mesh_file, 705);

                            submit_vertex_type = get_tessellated_vertex_type(mesh->vertex_type);
                            assert_decomp(NONE!=submit_vertex_type, k_render_mesh_file, 708);

                            submitted = true;
    c_rasterizer_shaders::set_vertex_stream(vertex_buffer);

    secondary_vertex_buffer = NULL;
    if (mesh->vertex_buffer_indices[_vertex_buffer_usage_vert_color] != 0xFFFF)
    {
        secondary_vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_vert_color);
    }
    else if (entry_point == _entry_point_static_lighting_per_pixel
        && mesh->vertex_buffer_indices[_vertex_buffer_usage_lightmap_uv] != 0xFFFF)
    {
        secondary_vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_lightmap_uv);
    }
    if (secondary_vertex_buffer != NULL)
    {
        c_rasterizer_shaders::set_vertex_stream(secondary_vertex_buffer);
    }
    if (mesh->vertex_buffer_indices[_vertex_buffer_usage_prt] != 0xFFFF)
    {
        c_rasterizer_vertex_buffer const * prt_vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_prt);
        c_rasterizer_shaders::set_vertex_stream(prt_vertex_buffer);
    }

    prt_vertex_type = static_cast<e_transfer_vector_vertex_types>(mesh->prt_vertex_type);

    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], "tessellated_region");

    scratch_address = g_gpu_scratch_buffer.get_buffer_address();
    GPU_SET_MEMEXPORT_STREAM_CONSTANT(
        &export_stream_constant,
        scratch_address,
        k_gpu_scratch_export_vertex_count,
        static_cast<GPUSURFACESWAP>(0),
        GPUSURFACENUMBER_FLOAT,
        static_cast<GPUCOLORFORMAT>(32),
        static_cast<GPUENDIAN128>(1));

    device = c_rasterizer::get_device();
    device->BeginExport(0, g_gpu_scratch_buffer.get_vertex_buffer()->get_d3d_buffer(), 0);

    for (short part_index = 0; part_index < part_count; ++part_index)
    {
        s_part const * part = parts[part_index];
        assert_decomp(part->render_method_index>=0, k_render_mesh_file, 775);

        long render_method_index;
        {
            c_render_method const * method;
            if (render_debug_pix_events)
            {
                char const * shader_name = tag_name_strip_path(tag_get_name(materials[part->render_method_index].render_method.index));
                RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], shader_name);
            }

            render_method_index = materials[part->render_method_index].render_method.index;
            method = c_render_method::get(materials[part->render_method_index].render_method.index);
            submitted = render_method_submit(
                render_method_index,
                method,
                static_cast<e_vertex_type>(submit_vertex_type),
                prt_vertex_type,
                entry_point);
        }
        submitted &= c_rasterizer_shaders::set_explicit_pixel_shader(17, _entry_point_active_camo);

        if (submitted)
        {
            c_render_information::add_index_count(part->index_count);
            c_render_information::add_vertex_count(part->budget_vertex_count);
            long primitive_count = index_buffer->calc_primitive_number(part->index_count);
            assert_decomp(primitive_count>0, k_render_mesh_file, 807);
            assert_decomp(tessellated_primitive_type >= 0, k_render_mesh_file, 808);
            c_rasterizer_shaders::set_vertex_shader_constant(248, 1, k_tessellation_default_constant);
            c_rasterizer_shaders::set_vertex_shader_constant(249, 1, reinterpret_cast<vector4d const *>(&export_stream_constant));
            c_rasterizer::draw_indexed_primitive(
                index_buffer,
                0,
                vertex_buffer->get_vertex_count(),
                part->index_start,
                part->index_count);
        }

        if (render_debug_pix_events)
        {
            RASTERIZER_PIX_END_EVENT();
        }
    }

    device->EndExport(0, g_gpu_scratch_buffer.get_vertex_buffer()->get_d3d_buffer(), 0);
    c_rasterizer_shaders::set_vertex_stream(g_gpu_scratch_buffer.get_vertex_buffer());

    for (short part_index = 0; part_index < part_count; ++part_index)
    {
        s_part const * part = parts[part_index];
        assert_decomp(part->render_method_index>=0, k_render_mesh_file, 838);

        long render_method_index = materials[part->render_method_index].render_method.index;
        {
            bool alpha_to_coverage;
            {
                c_render_method const * method = c_render_method::get(materials[part->render_method_index].render_method.index);
                if (render_debug_pix_events)
                {
                    char const * shader_name = tag_name_strip_path(tag_get_name(materials[part->render_method_index].render_method.index));
                    RASTERIZER_PIX_BEGIN_EVENT(g_rasterizer_profile_pix_colors[_rasterizer_profile_element_total], shader_name);
                }

                alpha_to_coverage = false;
                submitted = render_method_submit(
                    render_method_index,
                    method,
                    static_cast<e_vertex_type>(25),
                    prt_vertex_type,
                    entry_point);

                {
                    long primitive_count;
                    if (submitted)
                    {
                        {
                            s_render_method_postprocess_definition const * postprocess_definition = method->get_postprocess_definition();
                            if ((postprocess_definition->flags & 2) != 0)
                            {
                                c_rasterizer_states::set_alpha_to_coverage_enabled(true, reinterpret_cast<long>(part) >> 4);
                                alpha_to_coverage = true;
                            }
                        }
            c_render_information::add_index_count(part->index_count);
            c_render_information::add_vertex_count(part->budget_vertex_count);
            c_rasterizer_states::set_tessellation_mode(_rasterizer_tessellation_mode_none);
            c_rasterizer_states::set_tessellation_level(1.0f, 1.0f);
            primitive_count = index_buffer->calc_primitive_number(part->index_count);
            assert_decomp(primitive_count>0, k_render_mesh_file, 900);
            assert_decomp(tessellated_primitive_type >= 0, k_render_mesh_file, 901);
            c_rasterizer_shaders::set_vertex_shader_constant(248, 1, k_tessellation_default_constant);
            vector4d tessellation_constant;
            tessellation_constant.i = tessellation_constant.j = tessellation_constant.k = tessellation_constant.l = tessellation_factor;
            c_rasterizer_shaders::set_vertex_shader_constant(249, 1, &tessellation_constant);
            if (render_tessellated_wireframe_enabled)
            {
                c_rasterizer_states::set_fill_mode(static_cast<e_fill_mode>(37));
            }
            c_rasterizer::draw_indexed_tessellated_primitive(
                index_buffer,
                static_cast<e_tessellation_primitive_type>(tessellated_primitive_type),
                0,
                part->index_start,
                primitive_count);
            if (render_tessellated_wireframe_enabled)
            {
                c_rasterizer_states::set_fill_mode(static_cast<e_fill_mode>(0));
            }
            if (alpha_to_coverage)
            {
                c_rasterizer_states::set_alpha_to_coverage_enabled(false, 0);
            }
        }
                }
        }
        }

        if (render_debug_pix_events)
        {
            RASTERIZER_PIX_END_EVENT();
        }
    }

    RASTERIZER_PIX_END_EVENT();
    }}}}}}}
}

e_entry_point select_mesh_entry_point_for_pass(
    s_mesh const * mesh,
    e_pass pass,
    e_lightmap_availability_setting lightmap_availability,
    e_lighting_policy_modifier lighting_policy_modifier)
{
    e_entry_point entry_point = _entry_point_albedo;
    switch (pass)
    {
    case _pass_default:
        break;
    case _pass_albedo:
        entry_point = _entry_point_default;
        break;
    case _pass_static_lighting:
        entry_point = _entry_point_static_lighting_sh;
        if (render_lightmap_debug_mode > 0)
        {
            entry_point = _entry_point_lightmap_debug_mode;
        }
        else if (lightmap_availability == 1)
        {
            if (lighting_policy_modifier == 2)
            {
                entry_point = _entry_point_static_lighting_per_vertex;
            }
            else if (lighting_policy_modifier == 1)
            {
                entry_point = _entry_point_static_lighting_per_pixel;
            }
        }
        else
        {
            switch (static_cast<e_mesh_lighting_policy>(mesh->lighting_policy))
            {
            case _mesh_lighting_policy_single_probe:
                entry_point = _entry_point_static_lighting_sh;
                if (g_imposter_capturing)
                {
                    entry_point = _entry_point_22;
                }
                break;
            case _mesh_lighting_policy_prt_ambient:
            {
                bool disable_prt = false;
                if (!cinematic_in_progress())
                {
                    disable_prt = TEST_BIT(c_performance_throttles::get_current_performance_throttles()->flags, 0) != 0;
                }
                disable_prt = g_disable_prt;
                if (disable_prt)
                {
                    entry_point = _entry_point_static_lighting_sh;
                }
                else
                {
                    entry_point = _entry_point_static_lighting_prt_ambient;
                }
                if (g_imposter_capturing)
                {
                    if (disable_prt)
                    {
                        entry_point = _entry_point_22;
                    }
                    else
                    {
                        entry_point = _entry_point_static_lighting_prt_23;
                    }
                }
                break;
            }
            case _mesh_lighting_policy_vertex_color:
                entry_point = _entry_point_vertex_color_lighting;
                break;
            default:
                assert_msg(false, "Unsupported mesh lighting policy specified during static lighting setup", k_render_mesh_file, 1064);
                break;
            }
        }
        break;
    case _pass_active_camo:
        entry_point = _entry_point_active_camo;
        break;
    case _pass_water_tessellation:
        entry_point = _entry_point_water_tessellation;
        break;
    case _pass_water_shading:
        entry_point = _entry_point_water_shading;
        break;
    case _pass_shadow_generate:
    case _pass_shadow_generate_11:
        entry_point = _entry_point_shadow_generate;
        break;
    case _pass_shadow_apply:
        entry_point = _entry_point_shadow_apply;
        break;
    case _pass_dynamic_lighting:
        if (cinematic_in_progress() || g_force_cinematic_dynamic_lights)
        {
            entry_point = _entry_point_dynamic_lighting_cinematic;
        }
        else
        {
            entry_point = _entry_point_dynamic_lighting;
        }
        break;
    case _pass_single_pass_lighting:
        entry_point = _entry_point_20;
        if (render_lightmap_debug_mode > 0)
        {
            entry_point = _entry_point_lightmap_debug_mode;
        }
        else if (lightmap_availability == 1)
        {
            if (lighting_policy_modifier == 2)
            {
                entry_point = _entry_point_static_lighting_per_vertex_19;
            }
            else if (lighting_policy_modifier == 1)
            {
                entry_point = _entry_point_static_lighting_per_pixel_18;
            }
        }
        else
        {
            switch (static_cast<e_mesh_lighting_policy>(mesh->lighting_policy))
            {
            case _mesh_lighting_policy_single_probe:
                entry_point = _entry_point_20;
                break;
            case _mesh_lighting_policy_prt_ambient:
                entry_point = _entry_point_static_lighting_prt_21;
                break;
            case _mesh_lighting_policy_vertex_color:
                entry_point = _entry_point_vertex_color_lighting;
                break;
            default:
                assert_msg(false, "Unsupported mesh lighting policy specified during single pass lighting setup", k_render_mesh_file, 1162);
                break;
            }
        }
        break;
    default:
        break;
    }
    return entry_point;
}

e_entry_point select_entry_point_for_pass(e_pass pass, e_lighting_policy_modifier lighting_policy_modifier)
{
    e_entry_point entry_point = _entry_point_albedo;
    switch (pass)
    {
    case _pass_default:
        break;
    case _pass_albedo:
        entry_point = _entry_point_default;
        break;
    case _pass_static_lighting:
        if (render_lightmap_debug_mode > 0)
        {
            entry_point = _entry_point_lightmap_debug_mode;
        }
        else if (lighting_policy_modifier == 1)
        {
            entry_point = _entry_point_static_lighting_per_pixel;
        }
        else if (lighting_policy_modifier == 2)
        {
            entry_point = _entry_point_static_lighting_per_vertex;
        }
        else
        {
            entry_point = _entry_point_static_lighting_sh;
        }
        break;
    case _pass_shadow_generate:
    case _pass_shadow_generate_11:
        entry_point = _entry_point_shadow_generate;
        break;
    case _pass_shadow_apply:
        entry_point = _entry_point_shadow_apply;
        break;
    case _pass_dynamic_lighting:
        if (cinematic_in_progress() || g_force_cinematic_dynamic_lights)
        {
            entry_point = _entry_point_dynamic_lighting_cinematic;
        }
        else
        {
            entry_point = _entry_point_dynamic_lighting;
        }
        break;
    case _pass_single_pass_lighting:
        entry_point = _entry_point_20;
        if (render_lightmap_debug_mode > 0)
        {
            entry_point = _entry_point_lightmap_debug_mode;
        }
        else if (lighting_policy_modifier == 1)
        {
            entry_point = _entry_point_static_lighting_per_pixel_18;
        }
        else if (lighting_policy_modifier == 2)
        {
            entry_point = _entry_point_static_lighting_per_vertex_19;
        }
        break;
    case _pass_active_camo:
        entry_point = _entry_point_active_camo;
        break;
    case _pass_water_tessellation:
        entry_point = _entry_point_water_tessellation;
        break;
    case _pass_water_shading:
        entry_point = _entry_point_water_shading;
        break;
    default:
        break;
    }
    return entry_point;
}

void render_mesh_part(
    s_render_geometry const * render_geometry,
    s_mesh const * mesh,
    s_part const * part,
    e_pass pass,
    unsigned long const * constant_buffer,
    s_tag_reference const * render_method,
    e_lightmap_availability_setting lightmap_availability,
    e_lighting_policy_modifier lighting_policy_modifier,
    bool disable_depth_bias,
    bool const disable_alpha_test,
    long node_index)
{
    assert_decomp(!TEST_BIT(part->flags, _part_is_water_surface), k_render_mesh_file, 1326);
    assert_decomp(render_method->index!=NONE, k_render_mesh_file, 1327);

    bool skip_rendering = false;
    c_render_information::add_shader_count(1);
    {
        e_entry_point entry_point = select_mesh_entry_point_for_pass(mesh, pass, lightmap_availability, lighting_policy_modifier);
        if (!skip_rendering)
        {
            if (g_render_state_cache_should_be_invalidated)
            {
                c_rasterizer_states::invalidate_render_state_cache();
                render_method_submit_invalidate_cache();
                g_render_state_cache_should_be_invalidated = false;
            }
            render_mesh_part_default(render_geometry, mesh, part, entry_point, pass, constant_buffer, render_method, node_index);
        }
        else
        {
            c_render_information::add_index_count(part->index_count);
            c_render_information::add_vertex_count(part->budget_vertex_count);
        }
    }
}

void render_mesh_part_imposter(
    s_render_geometry const * geometry,
    s_mesh const * mesh,
    s_part const * part,
    bool has_alpha)
{
    static long profile_definition_index = profiler_add_new_definition("render_mesh_part_imposter", 0, k_render_mesh_file, 1383);
    c_profile_instance profile_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    assert_decomp(geometry, k_render_mesh_file, 1384);
    {
        bool submitted = true;
        c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_standard);
        submitted = c_rasterizer_shaders::set_vertex_stream(vertex_buffer);
        c_rasterizer_vertex_buffer const * prt_vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_prt);
        submitted &= c_rasterizer_shaders::set_vertex_stream(prt_vertex_buffer);

        if (submitted)
        {
            int alpha_flag = has_alpha;
            c_rasterizer_shaders::set_vertex_shader_constant_bool(24, 1, &alpha_flag);
            c_render_information::add_index_count(part->index_count);
            c_render_information::add_vertex_count(part->budget_vertex_count);
            if (TEST_BIT(mesh->flags, _mesh_flag_unindexed_bit))
            {
                if (mesh->index_buffer_type == _primitive_type_triangle_strip)
                {
                    c_rasterizer::draw_primitive(
                        static_cast<e_primitive_type>(mesh->index_buffer_type),
                        part->index_start,
                        part->index_count - 2);
                }
                else if (mesh->index_buffer_type == _primitive_type_triangle_list)
                {
                    c_rasterizer::draw_primitive(
                        static_cast<e_primitive_type>(mesh->index_buffer_type),
                        part->index_start,
                        part->index_count / 3);
                }
            }
            else
            {
                c_rasterizer_index_buffer * index_buffer = render_geometry_get_index_buffer(geometry, static_cast<unsigned short>(mesh->index_buffer_index));
                c_rasterizer::draw_indexed_primitive(
                    index_buffer,
                    0,
                    vertex_buffer->get_vertex_count(),
                    part->index_start,
                    part->index_count);
            }
        }
    }
}

void render_mesh_part_instance_imposter(
    s_render_geometry const * geometry,
    s_mesh const * mesh,
    s_part const * part)
{
    static long profile_definition_index = profiler_add_new_definition("render_mesh_part_imposter", 0, k_render_mesh_file, 1430);
    c_profile_instance profile_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    assert_decomp(mesh->vertex_buffer_indices[_vertex_buffer_usage_standard] != NONE, k_render_mesh_file, 1432);
    assert_msg(reinterpret_cast<unsigned short const &>(mesh->index_buffer_index) != NONE, "mesh->index_buffer_index != NONE", k_render_mesh_file, 1433);

    {
        c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_standard);
        bool submitted = c_rasterizer_shaders::set_vertex_stream(vertex_buffer);
        if (submitted)
        {
            c_rasterizer_index_buffer * index_buffer = render_geometry_get_index_buffer(geometry, static_cast<unsigned short>(mesh->index_buffer_index));
            c_render_information::add_index_count(part->index_count);
            c_render_information::add_vertex_count(part->budget_vertex_count);
            c_rasterizer::draw_indexed_primitive(
                index_buffer,
                0,
                vertex_buffer->get_vertex_count(),
                part->index_start,
                part->index_count);
        }
    }
}

void render_mesh_subpart_instance_imposter(
    s_render_geometry const * geometry,
    s_mesh const * mesh,
    s_subpart const * subpart)
{
    static long profile_definition_index = profiler_add_new_definition("render_mesh_part_imposter", 0, k_render_mesh_file, 1455);
    c_profile_instance profile_instance(profile_definition_index);
    if (g_profiler_collection_enabled)
    {
        profile_instance.begin();
    }

    if (subpart->index_count > 0)
    {
        assert_decomp(mesh->vertex_buffer_indices[_vertex_buffer_usage_standard] != NONE, k_render_mesh_file, 1460);
        assert_msg(reinterpret_cast<unsigned short const &>(mesh->index_buffer_index) != NONE, "mesh->index_buffer_index != NONE", k_render_mesh_file, 1461);
        assert_msg(reinterpret_cast<long const &>(geometry->api_resource) != NONE, "geometry->api_resource.resource_handle != NONE", k_render_mesh_file, 1462);

        c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_standard);
        bool submitted = c_rasterizer_shaders::set_vertex_stream(vertex_buffer);
        if (submitted)
        {
            c_rasterizer_index_buffer * index_buffer = render_geometry_get_index_buffer(geometry, static_cast<unsigned short>(mesh->index_buffer_index));
            c_render_information::add_index_count(subpart->index_count);
            c_render_information::add_vertex_count(subpart->budget_vertex_count);
            c_rasterizer::draw_indexed_primitive(
                index_buffer,
                0,
                vertex_buffer->get_vertex_count(),
                subpart->index_start,
                subpart->index_count);
        }
    }
}

void render_mesh_part_no_material(
    s_render_geometry const * geometry,
    s_mesh const * mesh,
    s_part const * part,
    unsigned long const * visibility_mask)
{
    bool submitted;
    c_rasterizer_index_buffer * index_buffer;
    {
        static long profile_definition_index = profiler_add_new_definition("render_mesh_part_no_material", 0, k_render_mesh_file, 1486);
        c_profile_instance profile_instance(profile_definition_index);
        if (g_profiler_collection_enabled)
        {
            profile_instance.begin();
        }

        assert_decomp(geometry, k_render_mesh_file, 1487);

        index_buffer = render_geometry_get_index_buffer(geometry, static_cast<unsigned short>(mesh->index_buffer_index));
        submitted = true;
    {
        c_rasterizer_vertex_buffer const * vertex_buffer = mesh_get_vertex_buffer(geometry, mesh, _vertex_buffer_usage_standard);
        submitted = c_rasterizer_shaders::set_vertex_stream(vertex_buffer);
        if (submitted)
        {
            if (visibility_mask == NULL)
            {
                c_render_information::add_index_count(part->index_count);
                c_render_information::add_vertex_count(part->budget_vertex_count);
                c_rasterizer::draw_indexed_primitive(
                    index_buffer,
                    0,
                    vertex_buffer->get_vertex_count(),
                    part->index_start,
                    part->index_count);
            }
            else
            {
                long batch_end;
                {
                    long batch_start = NONE;
                    batch_end = NONE;
                    for (long subpart_index = part->subpart_start; subpart_index < part->subpart_start + part->subpart_count; ++subpart_index)
                {
                    if ((visibility_mask[subpart_index >> 5] & (1u << (subpart_index & 31))) != 0)
                    {
                        s_subpart const * subpart = static_cast<s_subpart const *>(
                            tag_block_get_element_with_size(&mesh->subparts, subpart_index, sizeof(s_subpart)));
                        if (batch_start == NONE)
                        {
                            batch_start = subpart->index_start;
                            batch_end = subpart->index_start + subpart->index_count - 1;
                        }
                        else if (subpart->index_start != batch_end + 1)
                        {
                            c_rasterizer::draw_indexed_primitive(
                                index_buffer,
                                0,
                                vertex_buffer->get_vertex_count(),
                                batch_start,
                                batch_end - batch_start + 1);
                            batch_start = subpart->index_start;
                            batch_end = subpart->index_start + subpart->index_count - 1;
                        }
                        else
                        {
                            batch_end = subpart->index_start + subpart->index_count - 1;
                        }
                    }
                }
                if (batch_start != NONE)
                {
                    c_render_information::add_index_count(batch_end - batch_start + 1);
                    c_render_information::add_vertex_count(part->budget_vertex_count);
                    c_rasterizer::draw_indexed_primitive(
                        index_buffer,
                        0,
                        vertex_buffer->get_vertex_count(),
                        batch_start,
                        batch_end - batch_start + 1);
                }
                }
            }
        }
    }
    }
}

void begin_render_mesh_part_only(void)
{
    g_render_mesh_part_only = !g_disable_render_state_cache_optimization;
}

void end_render_mesh_part_only(void)
{
    g_render_mesh_part_only = false;
    if (g_render_state_cache_should_be_invalidated)
    {
        c_rasterizer_states::invalidate_render_state_cache();
        render_method_submit_invalidate_cache();
        g_render_state_cache_should_be_invalidated = false;
    }
}
