/* ---------- headers */

#include "omaha\rasterizer\rasterizer_shader_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cache\cache_file_tag_api_interop.h"
#include "omaha\cseries\cseries.h"
#include "omaha\rasterizer\rasterizer_object_factory.h"
#include "omaha\tag_files\tag_api_interop.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"
#include <exception>
#include <fstream>
#include <string.h>
#include <xgraphics.h>

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_shader_definitions.cpp"

/* ---------- definitions */

/* ---------- prototypes */

bool tag_d3d_vertex_shader_fixup(s_tag_interop * interop, c_tag_interop_verifier * verifier);
bool tag_d3d_vertex_shader_teardown(s_tag_interop * interop);
bool tag_d3d_pixel_shader_fixup(s_tag_interop * interop, c_tag_interop_verifier * verifier);
bool tag_d3d_pixel_shader_teardown(s_tag_interop * interop);

/* ---------- globals */

s_cache_file_tag_interop_vtable const g_d3d_vertex_shader_interop_vtable =
{
    "s_tag_d3d_vertex_shader",
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    sizeof(s_tag_d3d_vertex_shader),
    2,
    tag_d3d_vertex_shader_fixup,
    tag_d3d_vertex_shader_teardown,
    NULL,
};

s_cache_file_tag_interop_vtable const g_d3d_pixel_shader_interop_vtable =
{
    "s_tag_d3d_pixel_shader",
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    sizeof(s_tag_d3d_pixel_shader),
    2,
    tag_d3d_pixel_shader_fixup,
    tag_d3d_pixel_shader_teardown,
    NULL,
};

unsigned long g_platform_compile_flags[2] = { 0, 0 };
char const * g_platform_names[2] = { "xenon", "dx9" };

c_tag_struct_vtable<c_null_tag_vtable> rasterizer_compiled_shader_struct_struct_vtable;
c_tag_struct_vtable<c_null_tag_vtable> rasterizer_vertex_shader_interop_definition_struct_vtable;
c_tag_interop_vtable<c_null_tag_vtable> rasterizer_vertex_shader_interop_definition_interop_vtable;

static s_tag_struct_legacy_vtable const vertex_types_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const vertex_types_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim vertex_types_block_struct_definition_vtable_shim(
    &vertex_types_block_struct_definition_legacy_vtable,
    &vertex_types_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const compiled_vertex_shader_block_struct_definition_legacy_vtable =
{
    NULL,
    c_rasterizer_compiled_vertex_shader::postprocess,
    NULL,
    c_rasterizer_compiled_vertex_shader::on_delete,
    NULL,
    NULL,
    NULL,
};
static s_tag_struct_manual_fixup_definition const compiled_vertex_shader_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim compiled_vertex_shader_block_struct_definition_vtable_shim(
    &compiled_vertex_shader_block_struct_definition_legacy_vtable,
    &compiled_vertex_shader_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const vertex_entry_point_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const vertex_entry_point_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim vertex_entry_point_block_struct_definition_vtable_shim(
    &vertex_entry_point_block_struct_definition_legacy_vtable,
    &vertex_entry_point_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const pixel_entry_point_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const pixel_entry_point_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim pixel_entry_point_block_struct_definition_vtable_shim(
    &pixel_entry_point_block_struct_definition_legacy_vtable,
    &pixel_entry_point_block_struct_definition_manual_fixup);

c_tag_struct_vtable<c_null_tag_vtable> rasterizer_pixel_shader_interop_definition_struct_vtable;
c_tag_interop_vtable<c_null_tag_vtable> rasterizer_pixel_shader_interop_definition_interop_vtable;

static s_tag_struct_legacy_vtable const compiled_pixel_shader_block_struct_definition_legacy_vtable =
{
    NULL,
    c_rasterizer_compiled_pixel_shader::postprocess,
    NULL,
    c_rasterizer_compiled_pixel_shader::on_delete,
    NULL,
    NULL,
    NULL,
};
static s_tag_struct_manual_fixup_definition const compiled_pixel_shader_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim compiled_pixel_shader_block_struct_definition_vtable_shim(
    &compiled_pixel_shader_block_struct_definition_legacy_vtable,
    &compiled_pixel_shader_block_struct_definition_manual_fixup);

c_tag_group_vtable<c_rasterizer_vertex_shader_tag_vtable> vertex_shader_vtable;
c_tag_struct_vtable<c_rasterizer_vertex_shader_tag_vtable> vertex_shader_block_struct_struct_vtable;

c_tag_group_vtable<c_rasterizer_pixel_shader_tag_vtable> pixel_shader_vtable;
c_tag_struct_vtable<c_rasterizer_pixel_shader_tag_vtable> pixel_shader_block_struct_struct_vtable;

static s_tag_struct_legacy_vtable const global_cache_file_pixel_shaders_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const global_cache_file_pixel_shaders_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim global_cache_file_pixel_shaders_struct_definition_vtable_shim(
    &global_cache_file_pixel_shaders_struct_definition_legacy_vtable,
    &global_cache_file_pixel_shaders_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_global_cache_file_pixel_shaders_vtable = {};
s_tag_group_stream_definition legacy_global_cache_file_pixel_shaders_stream_definition = {};
s_tag_group_sync_definition legacy_global_cache_file_pixel_shaders_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_global_cache_file_pixel_shaders_vtable_shim(
    &legacy_global_cache_file_pixel_shaders_vtable,
    &legacy_global_cache_file_pixel_shaders_stream_definition,
    &legacy_global_cache_file_pixel_shaders_xsync_declaration);

static s_tag_struct_legacy_vtable const hlsl_include_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const hlsl_include_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim hlsl_include_struct_definition_vtable_shim(
    &hlsl_include_struct_definition_legacy_vtable,
    &hlsl_include_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_hlsl_include_vtable = {};
s_tag_group_stream_definition legacy_hlsl_include_stream_definition = {};
s_tag_group_sync_definition legacy_hlsl_include_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_hlsl_include_vtable_shim(
    &legacy_hlsl_include_vtable,
    &legacy_hlsl_include_stream_definition,
    &legacy_hlsl_include_xsync_declaration);

static s_tag_struct_legacy_vtable const global_shader_option_dependency_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const global_shader_option_dependency_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim global_shader_option_dependency_struct_definition_vtable_shim(
    &global_shader_option_dependency_struct_definition_legacy_vtable,
    &global_shader_option_dependency_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const global_shader_category_dependency_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const global_shader_category_dependency_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim global_shader_category_dependency_struct_definition_vtable_shim(
    &global_shader_category_dependency_struct_definition_legacy_vtable,
    &global_shader_category_dependency_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const global_shader_entry_point_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const global_shader_entry_point_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim global_shader_entry_point_block_struct_definition_vtable_shim(
    &global_shader_entry_point_block_struct_definition_legacy_vtable,
    &global_shader_entry_point_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const global_vertex_shader_vertex_types_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const global_vertex_shader_vertex_types_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim global_vertex_shader_vertex_types_block_struct_definition_vtable_shim(
    &global_vertex_shader_vertex_types_block_struct_definition_legacy_vtable,
    &global_vertex_shader_vertex_types_block_struct_definition_manual_fixup);

c_tag_group_vtable<c_global_render_method_vertex_shader_tag_vtable> global_vertex_shader_vtable;
c_tag_struct_vtable<c_global_render_method_vertex_shader_tag_vtable> global_vertex_shader_block_struct_struct_vtable;

c_tag_group_vtable<c_global_render_method_pixel_shader_tag_vtable> global_pixel_shader_vtable;
c_tag_struct_vtable<c_global_render_method_pixel_shader_tag_vtable> global_pixel_shader_block_struct_struct_vtable;

/* ---------- public code */

inline void c_tag_struct_vtable_defaults::byte_swap_proc(void * address)
{
    (void)address;
    s_tag_vtable_default_entry<void>::call();
}

inline bool c_tag_struct_vtable_defaults::postprocess_proc(long tag_index, void * address, bool new_tag)
{
    (void)tag_index; (void)address; (void)new_tag;
    return s_tag_vtable_default_entry<bool>::call();
}

inline char * c_tag_struct_vtable_defaults::format_proc(long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    (void)tag_index; (void)locator; (void)block; (void)element_index; (void)buffer; (void)buffer_size;
    return s_tag_vtable_default_entry<char *>::call();
}

inline void c_tag_struct_vtable_defaults::on_delete_proc(void * address)
{
    (void)address;
    s_tag_vtable_default_entry<void>::call();
}

inline bool c_tag_struct_vtable_defaults::on_new_proc(void * address)
{
    (void)address;
    return s_tag_vtable_default_entry<bool>::call();
}

inline bool c_tag_struct_vtable_defaults::on_copy_proc(void const * source, void * destination)
{
    (void)source; (void)destination;
    return s_tag_vtable_default_entry<bool>::call();
}

inline void c_tag_struct_vtable_defaults::write_to_cache_file_proc(long tag_index, s_tag_block * block, s_cache_file_builder_stream_context const * context, void ** cursor, void ** end)
{
    (void)tag_index; (void)block; (void)context; (void)cursor; (void)end;
    s_tag_vtable_default_entry<void>::call();
}

inline bool c_tag_struct_vtable_defaults::block_does_not_exist_in_cache_file(void)
{
    return s_tag_vtable_default_entry<bool>::call();
}

inline s_tag_struct_definition * c_tag_struct_vtable_defaults::get_fixup_source_definition_proc(void)
{
    return s_tag_vtable_default_entry<s_tag_struct_definition *>::call();
}

inline bool c_tag_struct_vtable_defaults::fixup_old_struct_proc(c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk)
{
    (void)source_struct; (void)source_struct_definition; (void)dest_struct; (void)dest_struct_definition; (void)allocator; (void)source_from_disk;
    return s_tag_vtable_default_entry<bool>::call();
}

inline bool c_tag_struct_vtable_defaults::fixup_old_struct_from_disk_proc(s_tag_struct_definition const * root_struct_definition, c_basic_buffer<void> & source_struct, s_tag_struct_definition const * source_struct_definition, c_basic_buffer<void> & dest_struct, s_tag_struct_definition const * dest_struct_definition, c_tag_allocator * allocator, bool source_from_disk)
{
    (void)root_struct_definition; (void)source_struct; (void)source_struct_definition; (void)dest_struct; (void)dest_struct_definition; (void)allocator; (void)source_from_disk;
    return s_tag_vtable_default_entry<bool>::call();
}

inline bool c_tag_group_vtable_defaults::postprocess_tag(long tag_index, bool new_tag)
{
    (void)tag_index; (void)new_tag;
    return s_tag_vtable_default_entry<bool>::call();
}

inline void c_tag_group_vtable_defaults::handle_missing_tag(unsigned long group_tag, char const * name, unsigned long parent_group_tag, unsigned long stream_name, char const * parent_name, long * tag_index)
{
    (void)group_tag; (void)name; (void)parent_group_tag; (void)stream_name; (void)parent_name; (void)tag_index;
    s_tag_vtable_default_entry<void>::call();
}

inline void c_tag_group_vtable_defaults::on_save_tag(long tag_index)
{
    (void)tag_index;
    s_tag_vtable_default_entry<void>::call();
}

inline void c_tag_group_vtable_defaults::write_tag_to_cache_file(long tag_index, unsigned long group_tag, c_cache_file_scratch_allocator * scratch_allocator, c_cache_file_resource_library * resource_library, c_cache_file_tracer * tracer, void ** cursor, void ** end)
{
    (void)tag_index; (void)group_tag; (void)scratch_allocator; (void)resource_library; (void)tracer; (void)cursor; (void)end;
    s_tag_vtable_default_entry<void>::call();
}

inline s_tag_group_stream_list * c_tag_group_vtable_defaults::get_alternate_streams(void)
{
    return s_tag_vtable_default_entry<s_tag_group_stream_list *>::call();
}

inline bool c_tag_group_vtable_defaults::should_load_tag_stream(unsigned long stream_name, bool default_result)
{
    (void)stream_name; (void)default_result;
    return s_tag_vtable_default_entry<bool>::call();
}

inline unsigned long c_tag_group_vtable_defaults::get_xsync_runtime_platforms(void)
{
    return s_tag_vtable_default_entry<unsigned long>::call();
}

inline unsigned long c_tag_group_vtable_defaults::get_current_xsync_version(void)
{
    return s_tag_vtable_default_entry<unsigned long>::call();
}

inline unsigned long c_tag_group_vtable_defaults::get_xsync_version_flags(unsigned long version)
{
    (void)version;
    return s_tag_vtable_default_entry<unsigned long>::call();
}

inline bool c_tag_group_vtable_defaults::postprocess_tag_on_sync(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag)
{
    (void)tag_index; (void)platform; (void)tag_registry; (void)new_tag;
    return s_tag_vtable_default_entry<bool>::call();
}

inline void c_tag_group_vtable_defaults::generate_tag_report(long tag_index, c_tag_group_reporter * reporter)
{
    (void)tag_index; (void)reporter;
    s_tag_vtable_default_entry<void>::call();
}

inline void c_tag_group_vtable_defaults::build_predicted_tag_resources(long tag_index, c_tag_resource_predictor * predictor)
{
    (void)tag_index; (void)predictor;
    s_tag_vtable_default_entry<void>::call();
}

inline void c_tag_group_vtable_defaults::collect_predicted_tag_resources(long tag_index, c_tag_resource_prediction_collector * collector)
{
    (void)tag_index; (void)collector;
    s_tag_vtable_default_entry<void>::call();
}

inline bool c_tag_group_vtable_defaults::can_group_ever_load_in_game(void)
{
    return s_tag_vtable_default_entry<bool>::call();
}

inline unsigned long c_tag_group_vtable_defaults::on_edit_field(long tag_index, __int64 locator, s_tag_field const * field)
{
    (void)tag_index; (void)locator; (void)field;
    return s_tag_vtable_default_entry<unsigned long>::call();
}

inline bool c_tag_group_vtable_defaults::estimate_final_resource_size(long tag_index, s_tag_resource_estimated_size * estimated_size)
{
    (void)tag_index; (void)estimated_size;
    return s_tag_vtable_default_entry<bool>::call();
}

inline bool c_tag_group_vtable_defaults::valid_for_reload_stage(e_tag_reload_stage reload_stage)
{
    (void)reload_stage;
    return s_tag_vtable_default_entry<bool>::call();
}

HRESULT __stdcall BungieD3DXInclude::Open(D3DXINCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID * ppData, UINT * pBytes)
{
    (void)IncludeType;
    (void)pParentData;
    HRESULT result = static_cast<HRESULT>(-1);
    char filename[256];
    csstrnzcpy(filename, "shaders\\", sizeof(filename));
    csstrnzcat(filename, pFileName, sizeof(filename));
    char * dot = strrchr(filename, '.');
    if (dot != NULL)
    {
        *dot = '\0';
    }
    long tag_index = tag_load(HLSL_INCLUDE_TAG, filename, 0);
    if (tag_index != NONE)
    {
        c_rasterizer_hlsl_include_file const * include_file = c_rasterizer_hlsl_include_file::get(tag_index);
        *ppData = include_file->m_include_data.address;
        *pBytes = include_file->m_include_data.size - 1;
        if (ppData != NULL)
        {
            result = S_OK;
        }
    }
    return result;
}

c_rasterizer_hlsl_include_file const * c_rasterizer_hlsl_include_file::get(long tag_index)
{
    return static_cast<c_rasterizer_hlsl_include_file const *>(tag_get(HLSL_INCLUDE_TAG, tag_index));
}

HRESULT __stdcall BungieD3DXInclude::Close(LPCVOID pData)
{
    (void)pData;
    return S_OK;
}

bool tag_d3d_vertex_shader_fixup(s_tag_interop * interop, c_tag_interop_verifier * verifier)
{
    (void)verifier;
    c_typed_tag_interop<s_render_shader_descriptor, s_tag_d3d_vertex_shader> * d3d_vertex_shader_interop =
        static_cast<c_typed_tag_interop<s_render_shader_descriptor, s_tag_d3d_vertex_shader> *>(interop);
    s_tag_d3d_vertex_shader * vertex_shader_object = d3d_vertex_shader_interop->get();
    s_render_shader_descriptor * vertex_shader_descriptor = d3d_vertex_shader_interop->get_descriptor();
    vertex_shader_object->shader = static_cast<D3DVertexShader *>(vertex_shader_descriptor->header.address);
    XGRegisterVertexShader(vertex_shader_object->shader, vertex_shader_descriptor->physical_data.address);
    return true;
}

bool tag_d3d_vertex_shader_teardown(s_tag_interop * interop)
{
    (void)interop;
    return true;
}

bool tag_d3d_pixel_shader_fixup(s_tag_interop * interop, c_tag_interop_verifier * verifier)
{
    (void)verifier;
    c_typed_tag_interop<s_render_shader_descriptor, s_tag_d3d_pixel_shader> * typed_interop =
        static_cast<c_typed_tag_interop<s_render_shader_descriptor, s_tag_d3d_pixel_shader> *>(interop);
    s_tag_d3d_pixel_shader * shader_object = typed_interop->get();
    s_render_shader_descriptor * descriptor = typed_interop->get_descriptor();
    shader_object->shader = static_cast<D3DPixelShader *>(descriptor->header.address);
    XGRegisterPixelShader(shader_object->shader, descriptor->physical_data.address);
    return true;
}

bool tag_d3d_pixel_shader_teardown(s_tag_interop * interop)
{
    (void)interop;
    return true;
}

void c_rasterizer_compiled_shader::generate_constant_table(e_platform platform, c_rasterizer_constant_table_definition::e_shader_type shader_type)
{
    DWORD const * compiled_shader = get_compiled_shader(platform);
    ID3DXConstantTable * constant_table = NULL;
    HRESULT hr = D3DXGetShaderConstantTable(compiled_shader, &constant_table);
    if (hr < 0)
    {
        constant_table = NULL;
        generate_event(_event_error, "create_constant_table failed");
    }
    if (constant_table != NULL)
    {
        m_constant_tables[platform].generate(constant_table, shader_type);
        constant_table->Release();
    }
}

unsigned long const * c_rasterizer_compiled_shader::get_compiled_shader(e_platform platform) const
{
    return static_cast<unsigned long const *>(m_compiled_shaders[platform].address);
}

void c_rasterizer_compiled_shader::set_compiled_shader(e_platform platform, unsigned long * bytecode, unsigned long size, unsigned long gprs, c_rasterizer_constant_table_definition::e_shader_type shader_type)
{
    if (tag_data_resize(&m_compiled_shaders[platform], size))
    {
        if (size > 0)
        {
            memcpy(m_compiled_shaders[platform].address, bytecode, size);
        }
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(207, "halt()");
    }
    generate_constant_table(platform, shader_type);
    if (platform == _platform_xenon)
    {
        m_gprs = gprs;
    }
}

void c_rasterizer_compiled_shader::delete_all_data(void)
{
    tag_data_resize(&m_compiled_shaders[_platform_xenon], 0);
    tag_data_resize(&m_compiled_shaders[_platform_pc], 0);
    delete_constant_tables();
}

void c_rasterizer_compiled_shader::delete_constant_tables(void)
{
    get_constant_table_modifiable(_platform_xenon)->clear();
    get_constant_table_modifiable(_platform_pc)->clear();
}

c_rasterizer_constant_table_definition * c_rasterizer_compiled_shader::get_constant_table_modifiable(e_platform platform)
{
    return &m_constant_tables[platform];
}

void c_rasterizer_compiled_shader::optimize_for_platform(e_platform platform)
{
    for (long i = 0; i < 2UL; i++)
    {
        if (i != platform)
        {
            tag_data_free(&m_compiled_shaders[i]);
            m_constant_tables[i].clear();
        }
    }
}

bool c_rasterizer_compiled_vertex_shader::postprocess(long tag_index, void * data, bool for_editor)
{
    (void)tag_index;
    c_rasterizer_compiled_vertex_shader * compiled_shader = static_cast<c_rasterizer_compiled_vertex_shader *>(data);
    s_rasterizer_object_factory_interface const * factory = rasterizer_object_factory_get();
    if (!for_editor && !rasterizer_object_factory_suppressed() && compiled_shader->m_shader.shader_exists(factory->get_rasterizer_platform()))
    {
        unsigned long const * bytecode = compiled_shader->m_shader.get_compiled_shader(factory->get_rasterizer_platform());
        compiled_shader->m_d3d_shader = static_cast<D3DVertexShader *>(factory->vertex_shader_new(bytecode));
        c_rasterizer_shaders::update_max_vs_gprs(compiled_shader->m_shader.get_gprs());
    }
    else
    {
        compiled_shader->m_d3d_shader = NULL;
    }
    return true;
}

unsigned long const c_rasterizer_compiled_shader::get_gprs(void) const
{
    return m_gprs;
}

bool c_rasterizer_compiled_shader::shader_exists(e_platform platform) const
{
    return m_compiled_shaders[platform].size > 0;
}

void c_rasterizer_compiled_vertex_shader::on_delete(void * data)
{
    c_rasterizer_compiled_vertex_shader * compiled_shader = static_cast<c_rasterizer_compiled_vertex_shader *>(data);
    if (compiled_shader->m_d3d_shader != NULL)
    {
        rasterizer_object_factory_get()->vertex_shader_delete(compiled_shader->m_d3d_shader);
        compiled_shader->m_d3d_shader = NULL;
    }
}

bool c_rasterizer_compiled_pixel_shader::postprocess(long tag_index, void * data, bool for_editor)
{
    (void)tag_index;
    c_rasterizer_compiled_pixel_shader * compiled_shader = static_cast<c_rasterizer_compiled_pixel_shader *>(data);
    s_rasterizer_object_factory_interface const * factory = rasterizer_object_factory_get();
    if (!for_editor && !rasterizer_object_factory_suppressed() && compiled_shader->m_shader.shader_exists(factory->get_rasterizer_platform()))
    {
        unsigned long const * bytecode = compiled_shader->m_shader.get_compiled_shader(factory->get_rasterizer_platform());
        compiled_shader->m_d3d_shader = static_cast<D3DPixelShader *>(factory->pixel_shader_new(bytecode));
        c_rasterizer_shaders::update_max_ps_gprs(compiled_shader->m_shader.get_gprs());
        if ((compiled_shader->m_shader.m_flags & 1) == 0)
        {
            compiled_shader->m_shader.delete_constant_tables();
        }
    }
    else
    {
        compiled_shader->m_d3d_shader = NULL;
    }
    return true;
}

void c_rasterizer_compiled_pixel_shader::on_delete(void * data)
{
    c_rasterizer_compiled_pixel_shader * compiled_shader = static_cast<c_rasterizer_compiled_pixel_shader *>(data);
    if (compiled_shader->m_d3d_shader != NULL)
    {
        rasterizer_object_factory_get()->pixel_shader_delete(compiled_shader->m_d3d_shader);
        compiled_shader->m_d3d_shader = NULL;
    }
}

c_rasterizer_compiled_vertex_shader const * c_rasterizer_vertex_shader::get_compiled_shader(e_vertex_type vertex_type, e_entry_point entry_point, long pass_index) const
{
    c_rasterizer_compiled_vertex_shader const * result = NULL;
    if (entry_point < m_entry_points.count)
    {
        s_rasterizer_vertex_shader_entry_point const * entry_point_ptr = get_entry_point(entry_point);
        if (vertex_type < entry_point_ptr->vertex_types.count)
        {
            s_compiled_shader_reference const * reference = entry_point_ptr->get_shader_reference(vertex_type);
            if (pass_index >= 0 && pass_index < reference->count)
            {
                c_rasterizer_compiled_vertex_shader const * compiled_shader = get_compiled_shader(reference->start_index + pass_index);
                result = compiled_shader;
            }
        }
    }
    if (result == NULL)
    {
        generate_event(_event_error, "rasterizer: vertex shader entry point (%d) doesn't exist - shader probably failed to compile", entry_point);
    }
    return result;
}

s_compiled_shader_reference const * s_rasterizer_vertex_shader_entry_point::get_shader_reference(e_vertex_type vertex_type) const
{
    return static_cast<s_compiled_shader_reference const *>(tag_block_get_element_with_size(&vertex_types, vertex_type, sizeof(s_compiled_shader_reference)));
}

s_rasterizer_vertex_shader_entry_point const * c_rasterizer_vertex_shader::get_entry_point(long entry_point_index) const
{
    return static_cast<s_rasterizer_vertex_shader_entry_point const *>(tag_block_get_element_with_size(&m_entry_points, entry_point_index, sizeof(s_rasterizer_vertex_shader_entry_point)));
}

c_rasterizer_compiled_vertex_shader const * c_rasterizer_vertex_shader::get_compiled_shader(long compiled_shader_index) const
{
    return static_cast<c_rasterizer_compiled_vertex_shader const *>(tag_block_get_element_with_size(&m_compiled_shaders, compiled_shader_index, sizeof(c_rasterizer_compiled_vertex_shader)));
}

D3DVertexShader * c_rasterizer_vertex_shader::get_d3d_shader(e_vertex_type vertex_type, e_entry_point entry_point, long pass_index) const
{
    c_rasterizer_compiled_vertex_shader const * compiled_shader = get_compiled_shader(vertex_type, entry_point, pass_index);
    if (compiled_shader != NULL)
    {
        return compiled_shader->get_d3d_shader();
    }
    else
    {
        return NULL;
    }
}

long c_rasterizer_vertex_shader::get_shader_pass_count(e_entry_point entry_point, e_vertex_type vertex_type) const
{
    long result = 0;
    if (entry_point < m_entry_points.count)
    {
        s_rasterizer_vertex_shader_entry_point const * entry_point_ptr = get_entry_point(entry_point);
        if (vertex_type < entry_point_ptr->vertex_types.count)
        {
            result = entry_point_ptr->get_shader_reference(vertex_type)->count;
        }
    }
    return result;
}

void c_rasterizer_vertex_shader::clear_memory(void)
{
    tag_block_resize(&m_entry_points, 0);
    tag_block_resize(&m_compiled_shaders, 0);
    m_entry_point_flags = 0;
}

void c_rasterizer_pixel_shader::clear_memory(void)
{
    tag_block_resize(&m_entry_points, 0);
    tag_block_resize(&m_compiled_shaders, 0);
    m_entry_point_flags = 0;
}

c_rasterizer_compiled_pixel_shader const * c_rasterizer_pixel_shader::get_compiled_shader(e_entry_point entry_point, long pass_index) const
{
    c_rasterizer_compiled_pixel_shader const * result = NULL;
    if (entry_point < m_entry_points.count)
    {
        s_compiled_shader_reference const * reference = get_entry_point(entry_point);
        if (pass_index >= 0 && pass_index < reference->count)
        {
            c_rasterizer_compiled_pixel_shader const * compiled_shader = get_compiled_shader(reference->start_index + pass_index);
            result = compiled_shader;
        }
    }
    return result;
}

s_compiled_shader_reference const * c_rasterizer_pixel_shader::get_entry_point(long entry_point_index) const
{
    return static_cast<s_compiled_shader_reference const *>(tag_block_get_element_with_size(&m_entry_points, entry_point_index, sizeof(s_compiled_shader_reference)));
}

c_rasterizer_compiled_pixel_shader const * c_rasterizer_pixel_shader::get_compiled_shader(long compiled_shader_index) const
{
    return static_cast<c_rasterizer_compiled_pixel_shader const *>(tag_block_get_element_with_size(&m_compiled_shaders, compiled_shader_index, sizeof(c_rasterizer_compiled_pixel_shader)));
}

D3DPixelShader * c_rasterizer_pixel_shader::get_d3d_shader(e_entry_point entry_point, long pass_index) const
{
    c_rasterizer_compiled_pixel_shader const * compiled_shader = get_compiled_shader(entry_point, pass_index);
    if (compiled_shader != NULL)
    {
        return compiled_shader->get_d3d_shader();
    }
    else
    {
        return NULL;
    }
}

void c_rasterizer_vertex_shader::postprocess(e_entry_point entry_point, long pass_index, e_vertex_type vertex_type)
{
    s_rasterizer_vertex_shader_entry_point const * entry_point_ptr = get_entry_point(entry_point);
    if (vertex_type < entry_point_ptr->vertex_types.count)
    {
        s_compiled_shader_reference const * reference = entry_point_ptr->get_shader_reference(vertex_type);
        if (pass_index >= 0 && pass_index < reference->count)
        {
            c_rasterizer_compiled_vertex_shader const * compiled_shader = get_compiled_shader(reference->start_index + pass_index);
            c_rasterizer_compiled_vertex_shader::postprocess(-1, const_cast<c_rasterizer_compiled_vertex_shader *>(compiled_shader), false);
        }
    }
}

void c_rasterizer_vertex_shader::set_compiled_shader(e_vertex_type vertex_type, e_entry_point entry_point, e_platform platform, unsigned long * bytecode, unsigned long size, long pass_index, unsigned long gprs)
{
    if (entry_point >= m_entry_points.count)
    {
        tag_block_resize(&m_entry_points, entry_point + 1);
    }
    s_rasterizer_vertex_shader_entry_point * entry_point_ptr =
        static_cast<s_rasterizer_vertex_shader_entry_point *>(tag_block_get_element_with_size(&m_entry_points, entry_point, sizeof(s_rasterizer_vertex_shader_entry_point)));
    if (vertex_type >= entry_point_ptr->vertex_types.count)
    {
        tag_block_resize(&entry_point_ptr->vertex_types, vertex_type + 1);
    }
    s_compiled_shader_reference * reference =
        static_cast<s_compiled_shader_reference *>(tag_block_get_element_with_size(&entry_point_ptr->vertex_types, vertex_type, sizeof(s_compiled_shader_reference)));
    if (size > 0)
    {
        if (reference->count == 0)
        {
            reference->start_index = static_cast<unsigned char>(m_compiled_shaders.count);
            for (long i = 0; i <= pass_index; i++)
            {
            }
            tag_block_add_element(&m_compiled_shaders);
            reference->count = static_cast<unsigned char>(pass_index + 1);
        }
        else
        {
            long old_count = reference->count;
            if (pass_index >= old_count)
            {
                for (long i = 0; i <= pass_index; i++)
                {
                    tag_block_insert_element(&m_compiled_shaders, reference->start_index + old_count);
                    reference->count++;
                }
                if (reference->count != old_count)
                {
                    for (long ep = 0; ep < m_entry_points.count; ep++)
                    {
                        s_rasterizer_vertex_shader_entry_point * other_ep =
                            static_cast<s_rasterizer_vertex_shader_entry_point *>(tag_block_get_element_with_size(&m_entry_points, ep, sizeof(s_rasterizer_vertex_shader_entry_point)));
                        for (long vt = 0; vt < other_ep->vertex_types.count; vt++)
                        {
                            s_compiled_shader_reference * other_ref =
                                static_cast<s_compiled_shader_reference *>(tag_block_get_element_with_size(&other_ep->vertex_types, vt, sizeof(s_compiled_shader_reference)));
                            if (other_ref != reference && other_ref->start_index >= reference->start_index)
                            {
                                other_ref->start_index += reference->count - old_count;
                            }
                        }
                    }
                }
            }
        }
    }
    if (pass_index < reference->count)
    {
        c_rasterizer_compiled_vertex_shader * compiled_shader =
            const_cast<c_rasterizer_compiled_vertex_shader *>(get_compiled_shader(reference->start_index + pass_index));
        compiled_shader->m_shader.set_compiled_shader(platform, bytecode, size, gprs, c_rasterizer_constant_table_definition::_shader_vertex);
    }
}

void c_rasterizer_vertex_shader::optimize_for_cache_file(e_platform platform)
{
    for (long i = 0; i < m_compiled_shaders.count; i++)
    {
        const_cast<c_rasterizer_compiled_vertex_shader *>(get_compiled_shader(i))->m_shader.optimize_for_platform(platform);
    }
}

void c_rasterizer_vertex_shader_tag_vtable::optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag)
{
    (void)platform;
    (void)tag_registry;
    (void)new_tag;
    c_rasterizer_vertex_shader::get_modifiable(tag_index)->optimize_for_cache_file(rasterizer_object_factory_get()->get_rasterizer_platform());
}

c_rasterizer_vertex_shader * c_rasterizer_vertex_shader::get_modifiable(long tag_index)
{
    return static_cast<c_rasterizer_vertex_shader *>(tag_get(VERTEX_SHADER_TAG, tag_index));
}

void c_rasterizer_pixel_shader::postprocess(e_entry_point entry_point, long pass_index)
{
    s_compiled_shader_reference const * reference = get_entry_point(entry_point);
    if (pass_index >= 0 && pass_index < reference->count)
    {
        c_rasterizer_compiled_pixel_shader const * compiled_shader = get_compiled_shader(reference->start_index + pass_index);
        c_rasterizer_compiled_pixel_shader::postprocess(-1, const_cast<c_rasterizer_compiled_pixel_shader *>(compiled_shader), false);
    }
}

void c_rasterizer_pixel_shader::set_compiled_shader(e_entry_point entry_point, e_platform platform, unsigned long * bytecode, unsigned long size, long pass_index, unsigned long gprs, bool requires_constant_table)
{
    bool entry_points_resized = false;
    if (entry_point >= m_entry_points.count)
    {
        tag_block_resize(&m_entry_points, entry_point + 1);
        entry_points_resized = true;
    }
    s_compiled_shader_reference * shader_entry_point_reference = const_cast<s_compiled_shader_reference *>(get_entry_point(entry_point));
    assert_tag_debug_untracked_jul_11_2011(1214, shader_entry_point_reference);
    if (shader_entry_point_reference->count == 0)
    {
        shader_entry_point_reference->start_index = static_cast<unsigned char>(m_compiled_shaders.count);
    }
    if (size > 0)
    {
        bool inserted_shader = false;
        assert_tag_debug_untracked_jul_11_2011(1226, pass_index==0 || shader_entry_point_reference->count==1);
        if (shader_entry_point_reference->count == 0 || pass_index > shader_entry_point_reference->count)
        {
            if (pass_index > shader_entry_point_reference->count)
            {
                tag_block_insert_element(&m_compiled_shaders, shader_entry_point_reference->start_index + 1);
            }
            else
            {
                tag_block_add_element(&m_compiled_shaders);
                assert_tag_debug_untracked_jul_11_2011(1239, m_compiled_shaders.count==shader_entry_point_reference->start_index+1);
            }
            shader_entry_point_reference->count++;
        }
        c_rasterizer_compiled_pixel_shader * compiled_shader =
            const_cast<c_rasterizer_compiled_pixel_shader *>(get_compiled_shader(shader_entry_point_reference->start_index + pass_index));
        compiled_shader->m_shader.set_compiled_shader(platform, bytecode, size, gprs, c_rasterizer_constant_table_definition::_shader_pixel);
        requires_constant_table
            ? (compiled_shader->m_shader.m_flags |= 1)
            : (compiled_shader->m_shader.m_flags &= ~1);
        if (inserted_shader)
        {
            for (long i = 0; i < m_entry_points.count; i++)
            {
                s_compiled_shader_reference * other_ref = const_cast<s_compiled_shader_reference *>(get_entry_point(i));
                if (other_ref != shader_entry_point_reference && other_ref->start_index >= shader_entry_point_reference->start_index)
                {
                    other_ref->start_index = static_cast<unsigned char>(other_ref->start_index + 1);
                }
            }
        }
    }
}

void c_rasterizer_pixel_shader::optimize_for_cache_file(e_platform platform)
{
    for (long i = 0; i < m_compiled_shaders.count; i++)
    {
        const_cast<c_rasterizer_compiled_pixel_shader *>(get_compiled_shader(i))->m_shader.optimize_for_platform(platform);
    }
}

void c_rasterizer_pixel_shader_tag_vtable::optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag)
{
    (void)platform;
    (void)tag_registry;
    (void)new_tag;
    c_rasterizer_pixel_shader::get_modifiable(tag_index)->optimize_for_cache_file(rasterizer_object_factory_get()->get_rasterizer_platform());
}

void s_global_render_method_vertex_shader::optimize_for_cache_file(e_platform platform)
{
    for (long i = 0; i < compiled_shaders.count; i++)
    {
        static_cast<c_rasterizer_compiled_vertex_shader *>(tag_block_get_element_with_size(&compiled_shaders, i, sizeof(c_rasterizer_compiled_vertex_shader)))->m_shader.optimize_for_platform(platform);
    }
}

void c_global_render_method_vertex_shader_tag_vtable::optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag)
{
    (void)platform;
    (void)tag_registry;
    (void)new_tag;
    static_cast<s_global_render_method_vertex_shader *>(tag_get(GLOBAL_VERTEX_SHADER_TAG, tag_index))->optimize_for_cache_file(rasterizer_object_factory_get()->get_rasterizer_platform());
}

void s_global_render_method_pixel_shader::optimize_for_cache_file(e_platform platform)
{
    for (long i = 0; i < compiled_shaders.count; i++)
    {
        static_cast<c_rasterizer_compiled_pixel_shader *>(tag_block_get_element_with_size(&compiled_shaders, i, sizeof(c_rasterizer_compiled_pixel_shader)))->m_shader.optimize_for_platform(platform);
    }
}

void c_global_render_method_pixel_shader_tag_vtable::optimize_tag_for_cache_file(long tag_index, e_runtime_platform_type platform, c_cache_file_global_tag_registry * tag_registry, bool new_tag)
{
    (void)platform;
    (void)tag_registry;
    (void)new_tag;
    static_cast<s_global_render_method_pixel_shader *>(tag_get(GLOBAL_PIXEL_SHADER_TAG, tag_index))->optimize_for_cache_file(rasterizer_object_factory_get()->get_rasterizer_platform());
}

void c_rasterizer_compiled_vertex_shader::fixup_shader_for_cache_file(void)
{
}

void c_rasterizer_compiled_pixel_shader::fixup_shader_for_cache_file(void)
{
}

void c_rasterizer_compiled_vertex_shader::teardown_shader_for_cache_file(void)
{
}

void c_rasterizer_compiled_pixel_shader::teardown_shader_for_cache_file(void)
{
}

void fixup_vertex_shader_for_cache_file(c_rasterizer_compiled_vertex_shader * compiled_vertex_shader)
{
    assert_tag_debug_untracked_jul_11_2011(1456, compiled_vertex_shader);
    compiled_vertex_shader->fixup_shader_for_cache_file();
}

void fixup_pixel_shader_for_cache_file(c_rasterizer_compiled_pixel_shader * compiled_pixel_shader)
{
    assert_tag_debug_untracked_jul_11_2011(1466, compiled_pixel_shader);
    compiled_pixel_shader->fixup_shader_for_cache_file();
}

void teardown_vertex_shader_for_cache_file(c_rasterizer_compiled_vertex_shader * compiled_vertex_shader)
{
    assert_tag_debug_untracked_jul_11_2011(1476, compiled_vertex_shader);
    compiled_vertex_shader->teardown_shader_for_cache_file();
}

void teardown_pixel_shader_for_cache_file(c_rasterizer_compiled_pixel_shader * compiled_pixel_shader)
{
    assert_tag_debug_untracked_jul_11_2011(1486, compiled_pixel_shader);
    compiled_pixel_shader->teardown_shader_for_cache_file();
}

void c_global_cache_file_pixel_shaders::fixup_for_cache_file(long tag_index)
{
    c_global_cache_file_pixel_shaders * global_pixel_shaders = get_modifiable(tag_index);
    for (long i = 0; i < global_pixel_shaders->compiled_shader_count(); i++)
    {
        c_rasterizer_compiled_pixel_shader * compiled_pixel_shader = global_pixel_shaders->get_compiled_shader(i);
        fixup_pixel_shader_for_cache_file(compiled_pixel_shader);
    }
}

c_global_cache_file_pixel_shaders * c_global_cache_file_pixel_shaders::get_modifiable(long tag_index)
{
    return static_cast<c_global_cache_file_pixel_shaders *>(tag_get(GLOBAL_CACHE_FILE_PIXEL_SHADERS_TAG, tag_index));
}

c_rasterizer_compiled_pixel_shader * c_global_cache_file_pixel_shaders::get_compiled_shader(long index) const
{
    return static_cast<c_rasterizer_compiled_pixel_shader *>(tag_block_get_element_with_size(&m_compiled_shaders, index, sizeof(c_rasterizer_compiled_pixel_shader)));
}

long c_global_cache_file_pixel_shaders::compiled_shader_count(void)
{
    return m_compiled_shaders.count;
}

void c_rasterizer_vertex_shader::fixup_for_cache_file(long tag_index)
{
    c_rasterizer_vertex_shader * vertex_shader = get_modifiable(tag_index);
    for (long i = 0, count = vertex_shader->m_compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_vertex_shader * compiled_vertex_shader =
            const_cast<c_rasterizer_compiled_vertex_shader *>(vertex_shader->get_compiled_shader(i));
        fixup_vertex_shader_for_cache_file(compiled_vertex_shader);
    }
}

void c_rasterizer_pixel_shader::fixup_for_cache_file(long tag_index)
{
    c_rasterizer_pixel_shader * pixel_shader = get_modifiable(tag_index);
    for (long i = 0, count = pixel_shader->m_compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_pixel_shader * compiled_pixel_shader =
            const_cast<c_rasterizer_compiled_pixel_shader *>(pixel_shader->get_compiled_shader(i));
        fixup_pixel_shader_for_cache_file(compiled_pixel_shader);
    }
}

void global_render_method_vertex_shader_fixup_for_cache_file(long tag_index)
{
    s_global_render_method_vertex_shader * global_vertex_shader =
        static_cast<s_global_render_method_vertex_shader *>(tag_get(GLOBAL_VERTEX_SHADER_TAG, tag_index));
    for (long i = 0, count = global_vertex_shader->compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_vertex_shader * compiled_vertex_shader =
            static_cast<c_rasterizer_compiled_vertex_shader *>(tag_block_get_element_with_size(&global_vertex_shader->compiled_shaders, i, sizeof(c_rasterizer_compiled_vertex_shader)));
        fixup_vertex_shader_for_cache_file(compiled_vertex_shader);
    }
}

void global_render_method_pixel_shader_fixup_for_cache_file(long tag_index)
{
    s_global_render_method_pixel_shader * global_pixel_shader =
        static_cast<s_global_render_method_pixel_shader *>(tag_get(GLOBAL_PIXEL_SHADER_TAG, tag_index));
    for (long i = 0, count = global_pixel_shader->compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_pixel_shader * compiled_pixel_shader =
            static_cast<c_rasterizer_compiled_pixel_shader *>(tag_block_get_element_with_size(&global_pixel_shader->compiled_shaders, i, sizeof(c_rasterizer_compiled_pixel_shader)));
        fixup_pixel_shader_for_cache_file(compiled_pixel_shader);
    }
}

void c_global_cache_file_pixel_shaders::teardown_for_cache_file(long tag_index)
{
    c_global_cache_file_pixel_shaders * global_pixel_shaders = get_modifiable(tag_index);
    for (long i = 0; i < global_pixel_shaders->compiled_shader_count(); i++)
    {
        c_rasterizer_compiled_pixel_shader * compiled_pixel_shader = global_pixel_shaders->get_compiled_shader(i);
        teardown_pixel_shader_for_cache_file(compiled_pixel_shader);
    }
}

void c_rasterizer_vertex_shader::teardown_for_cache_file(long tag_index)
{
    c_rasterizer_vertex_shader * vertex_shader = get_modifiable(tag_index);
    for (long i = 0, count = vertex_shader->m_compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_vertex_shader * compiled_vertex_shader =
            const_cast<c_rasterizer_compiled_vertex_shader *>(vertex_shader->get_compiled_shader(i));
        teardown_vertex_shader_for_cache_file(compiled_vertex_shader);
    }
}

void c_rasterizer_pixel_shader::teardown_for_cache_file(long tag_index)
{
    c_rasterizer_pixel_shader * pixel_shader = get_modifiable(tag_index);
    for (long i = 0, count = pixel_shader->m_compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_pixel_shader * compiled_pixel_shader =
            const_cast<c_rasterizer_compiled_pixel_shader *>(pixel_shader->get_compiled_shader(i));
        teardown_pixel_shader_for_cache_file(compiled_pixel_shader);
    }
}

void global_render_method_vertex_shader_teardown_for_cache_file(long tag_index)
{
    s_global_render_method_vertex_shader * global_vertex_shader =
        static_cast<s_global_render_method_vertex_shader *>(tag_get(GLOBAL_VERTEX_SHADER_TAG, tag_index));
    for (long i = 0, count = global_vertex_shader->compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_vertex_shader * compiled_vertex_shader =
            static_cast<c_rasterizer_compiled_vertex_shader *>(tag_block_get_element_with_size(&global_vertex_shader->compiled_shaders, i, sizeof(c_rasterizer_compiled_vertex_shader)));
        teardown_vertex_shader_for_cache_file(compiled_vertex_shader);
    }
}

void global_render_method_pixel_shader_teardown_for_cache_file(long tag_index)
{
    s_global_render_method_pixel_shader * global_pixel_shader =
        static_cast<s_global_render_method_pixel_shader *>(tag_get(GLOBAL_PIXEL_SHADER_TAG, tag_index));
    for (long i = 0, count = global_pixel_shader->compiled_shaders.count; i < count; i++)
    {
        c_rasterizer_compiled_pixel_shader * compiled_pixel_shader =
            static_cast<c_rasterizer_compiled_pixel_shader *>(tag_block_get_element_with_size(&global_pixel_shader->compiled_shaders, i, sizeof(c_rasterizer_compiled_pixel_shader)));
        teardown_pixel_shader_for_cache_file(compiled_pixel_shader);
    }
}
