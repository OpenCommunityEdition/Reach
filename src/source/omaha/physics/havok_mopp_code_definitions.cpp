#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\physics\\havok_mopp_code_definitions.cpp"
/* ---------- headers */

#include "omaha\physics\havok_mopp_code_definitions.h"

#include "havok\hkpinternal\hkpMoppCode.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\physics\physics_model_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"

#include <string.h>

/* ---------- constants */

static long const k_minimum_physics_model_shape_reference_count = 128;
static long const k_havok_alignment_bits = 4;

/* ---------- definitions */

struct s_havok_mopp_code_definition
{
    __declspec(align(16)) unsigned char mopp_code_header[sizeof(hkpMoppCode)];
    s_tag_block mopp_code;
};

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable mopp_code_data_definition_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition mopp_code_data_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim mopp_code_data_definition_block_struct_definition_vtable_shim(
    &mopp_code_data_definition_block_struct_definition_legacy_vtable,
    &mopp_code_data_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable mopp_code_definition_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition mopp_code_definition_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim mopp_code_definition_block_struct_definition_vtable_shim(
    &mopp_code_definition_block_struct_definition_legacy_vtable,
    &mopp_code_definition_block_struct_definition_manual_fixup);

/* ---------- public code */

hkpMoppCode * havok_mopp_code_definitions_get_mopp_code(
    s_tag_block const * havok_mopp_code_definitions_block,
    long mopp_code_index)
{
    s_havok_mopp_code_definition * definition = static_cast<s_havok_mopp_code_definition *>(tag_block_get_element_with_size(havok_mopp_code_definitions_block, mopp_code_index, sizeof(s_havok_mopp_code_definition)));
    hkpMoppCode * mopp_code = reinterpret_cast<hkpMoppCode *>(definition->mopp_code_header);

    assert_tag_debug_untracked_jul_11_2011(21, definition->mopp_code.address!=NULL);
    assert_tag_debug_untracked_jul_11_2011(22, definition->mopp_code.count>0);
    assert_tag_debug_untracked_jul_11_2011(23, mopp_code->m_data.begin()==definition->mopp_code.address);

    return mopp_code;
}

long havok_mopp_code_definitions_get_mopp_size(
    s_tag_block const * havok_mopp_code_definitions_block,
    long mopp_code_index)
{
    long result = 0;

    if (havok_mopp_code_definitions_block->count > 0)
    {
        s_havok_mopp_code_definition * definition = static_cast<s_havok_mopp_code_definition *>(tag_block_get_element_with_size(havok_mopp_code_definitions_block, mopp_code_index, sizeof(s_havok_mopp_code_definition)));
        result = definition->mopp_code.count;
    }

    return result;
}

void havok_mopp_code_definitions_fixup(
    s_tag_block * havok_mopp_code_definitions_block)
{
    for (long mopp_code_index = 0; mopp_code_index < havok_mopp_code_definitions_block->count; mopp_code_index++)
    {
        s_havok_mopp_code_definition * definition = static_cast<s_havok_mopp_code_definition *>(tag_block_get_element_with_size(havok_mopp_code_definitions_block, mopp_code_index, sizeof(s_havok_mopp_code_definition)));
        hkpMoppCode * mopp_code = reinterpret_cast<hkpMoppCode *>(definition->mopp_code_header);
        hkpMoppCode::CodeInfo temp_code_info = mopp_code->m_info;

        assert_tag_debug_untracked_jul_11_2011(52, pointer_is_aligned(mopp_code, k_havok_alignment_bits));
        assert_tag_debug_untracked_jul_11_2011(53, definition->mopp_code.address!=NULL);
        assert_tag_debug_untracked_jul_11_2011(54, definition->mopp_code.count>0);

        new (mopp_code) hkpMoppCode(temp_code_info, static_cast<unsigned char const *>(definition->mopp_code.address), definition->mopp_code.count);
        mopp_code->m_referenceCount = k_minimum_physics_model_shape_reference_count;
    }
}

void havok_mopp_code_definitions_teardown(
    s_tag_block * havok_mopp_code_definitions_block)
{
    for (long mopp_code_index = 0; mopp_code_index < havok_mopp_code_definitions_block->count; mopp_code_index++)
    {
        s_havok_mopp_code_definition * definition = static_cast<s_havok_mopp_code_definition *>(tag_block_get_element_with_size(havok_mopp_code_definitions_block, mopp_code_index, sizeof(s_havok_mopp_code_definition)));
        hkpMoppCode * mopp_code = reinterpret_cast<hkpMoppCode *>(definition->mopp_code_header);

        *reinterpret_cast<unsigned long *>(mopp_code) = 0;
        memset(reinterpret_cast<unsigned char *>(mopp_code) + 8, 0, 8);
        memset(reinterpret_cast<unsigned char *>(mopp_code) + 45, 0, 3);
        memset(reinterpret_cast<unsigned char *>(definition) + 60, 0, 4);
        update_referenced_object_definition_reference_count_and_user_data(mopp_code);
        mopp_code->m_data.m_data = NULL;
    }
}

bool havok_mopp_code_definitions_append_mopp_code(
    s_tag_block * havok_mopp_code_definition_block,
    hkpMoppCode const * mopp_code)
{
    long mopp_code_index = tag_block_add_element(havok_mopp_code_definition_block);
    s_havok_mopp_code_definition * definition = static_cast<s_havok_mopp_code_definition *>(tag_block_get_element_with_size(havok_mopp_code_definition_block, mopp_code_index, sizeof(s_havok_mopp_code_definition)));
    hkpMoppCode * tag_mopp_code = reinterpret_cast<hkpMoppCode *>(definition->mopp_code_header);

    assert_tag_debug_untracked_jul_11_2011(97, pointer_is_aligned(tag_mopp_code, k_havok_alignment_bits));

    tag_block_resize(&definition->mopp_code, mopp_code->getCodeSize());
    memcpy(definition->mopp_code.address, mopp_code->m_data.begin(), mopp_code->m_data.getSize());

    assert_tag_debug_untracked_jul_11_2011(102, definition->mopp_code.count==mopp_code->getCodeSize());

    new (tag_mopp_code) hkpMoppCode(mopp_code->m_info, static_cast<unsigned char const *>(definition->mopp_code.address), definition->mopp_code.count);
    tag_mopp_code->m_referenceCount = k_minimum_physics_model_shape_reference_count;

    assert_tag_debug_untracked_jul_11_2011(107, havok_mopp_code_definitions_get_mopp_code(havok_mopp_code_definition_block, mopp_code_index)!=NULL);

    return true;
}

/* ---------- private code */
