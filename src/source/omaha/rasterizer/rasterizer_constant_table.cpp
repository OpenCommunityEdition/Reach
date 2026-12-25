#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_constant_table.cpp"

/* ---------- headers */

#include <xtl.h>
#include <d3dx9.h>

#include "omaha\rasterizer\rasterizer_constant_table.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable rasterizer_constant_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition rasterizer_constant_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim rasterizer_constant_block_struct_definition_vtable_shim(&rasterizer_constant_block_struct_definition_legacy_vtable, &rasterizer_constant_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable global_rasterizer_constant_table_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_rasterizer_constant_table_struct_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_rasterizer_constant_table_struct_vtable_shim(&global_rasterizer_constant_table_struct_legacy_vtable, &global_rasterizer_constant_table_struct_manual_fixup);

/* ---------- public code */

long c_rasterizer_constant_table_definition::get_constant_by_name(long name) const
{
    long index = try_get_constant_by_name(name);
    vassert_tag_debug_untracked_jul_11_2011(12, index != NONE, "Couldn't find constant in shader constant table!");
    return index;
}

long c_rasterizer_constant_table_definition::try_get_constant_by_name(long name) const
{
    for (long index = 0; index < m_constants.count; index++)
    {
        c_rasterizer_constant_definition const * constant = get_constant_definition(index);
        if (name == constant->m_name)
        {
            return index;
        }
    }
    return NONE;
}

long c_rasterizer_constant_table_definition::try_get_constant_by_name_and_register_set(long name, long register_set) const
{
    for (long index = 0; index < m_constants.count; index++)
    {
        c_rasterizer_constant_definition const * constant = get_constant_definition(index);
        if (name == constant->m_name && register_set == constant->m_register_set)
        {
            return index;
        }
    }
    return NONE;
}

void c_rasterizer_constant_table_definition::generate(ID3DXConstantTable * constant_table, e_shader_type shader_type)
{
    D3DXCONSTANTTABLE_DESC desc;
    D3DXHANDLE root_handle = NULL;
    HRESULT hr = constant_table->GetDesc(&desc);
    if (SUCCEEDED(hr) && tag_block_resize(&m_constants, desc.Constants))
    {
        for (unsigned int index = 0; index < desc.Constants; index++)
        {
            c_rasterizer_constant_definition * constant_def = get_constant_definition_modifiable(index);
            D3DXHANDLE handle = constant_table->GetConstant(root_handle, index);
            D3DXCONSTANT_DESC constant_desc;
            UINT count = 1;
            HRESULT hr = constant_table->GetConstantDesc(handle, &constant_desc, &count);
            if (SUCCEEDED(hr))
            {
                constant_def->m_name = string_id_retrieve(constant_desc.Name);
                if (constant_def->m_name == k_string_id_invalid)
                {
                    constant_def->m_name = string_id_new(constant_desc.Name);
                }
                constant_def->m_register_set = static_cast<unsigned char>(constant_desc.RegisterSet);
                constant_def->m_register_start = static_cast<unsigned short>(constant_desc.RegisterIndex);
                constant_def->m_register_count = static_cast<unsigned char>(constant_desc.RegisterCount);
            }
        }
    }
    m_shader_type = static_cast<unsigned char>(shader_type);
}

c_rasterizer_constant_definition * c_rasterizer_constant_table_definition::get_constant_definition_modifiable(long index) const
{
    return static_cast<c_rasterizer_constant_definition *>(tag_block_get_element_with_size(&m_constants, index, sizeof(c_rasterizer_constant_definition)));
}

void c_rasterizer_constant_table_definition::clear(void)
{
    tag_block_delete_all_elements(&m_constants);
}

/* ---------- private code */
