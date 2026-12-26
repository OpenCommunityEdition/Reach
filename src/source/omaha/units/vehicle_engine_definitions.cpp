/* ---------- headers */

#include "omaha\units\vehicle_engine_definitions.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- prototypes */

char * format_gear_function(long tag_index, __int64 block_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size);
char * load_and_cruise_format_block_proc(long tag_index, __int64 block_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size);

/* ---------- globals */

static s_tag_struct_legacy_vtable const torque_curve_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const torque_curve_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim torque_curve_struct_vtable_shim(
    &torque_curve_struct_vtable, &torque_curve_struct_manual_fixup);

static s_tag_struct_legacy_vtable const gear_block_struct_definition_vtable =
{
    0, 0, 0, 0, 0, format_gear_function, 0
};
static s_tag_struct_manual_fixup_definition const gear_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim gear_block_struct_definition_vtable_shim(
    &gear_block_struct_definition_vtable, &gear_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const load_and_cruise_block_struct_definition_vtable =
{
    0, 0, 0, 0, 0, load_and_cruise_format_block_proc, 0
};
static s_tag_struct_manual_fixup_definition const load_and_cruise_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim load_and_cruise_block_struct_definition_vtable_shim(
    &load_and_cruise_block_struct_definition_vtable, &load_and_cruise_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const global_vehicle_engine_struct_vtable = {};
static s_tag_struct_manual_fixup_definition const global_vehicle_engine_struct_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim global_vehicle_engine_struct_vtable_shim(
    &global_vehicle_engine_struct_vtable, &global_vehicle_engine_struct_manual_fixup);

/* ---------- public code */

char * format_gear_function(long tag_index, __int64 block_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    if (element_index == 0)
        csstrnzcpy(buffer, "reverse", buffer_size);
    else
        csnzprintf(buffer, buffer_size, "drive: %d", element_index);

    return buffer;
}

char * load_and_cruise_format_block_proc(long tag_index, __int64 block_offset, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    object_definition const * object = static_cast<object_definition const *>(tag_get(OBJECT_DEFINITION_TAG, tag_index));
    s_load_and_cruise_block const * load_and_cruise = &static_cast<s_load_and_cruise_block const *>(block->address)[element_index];

    // The attachments block is at offset 0x108 in the object definition.
    if (load_and_cruise->attachment_index < 0 ||
        load_and_cruise->attachment_index >= reinterpret_cast<s_tag_block const *>(&object->object.m_pad_D0[0x108 - 0xD0])->count)
    {
        csnzprintf(buffer, buffer_size, "no attachment");
    }
    else if (load_and_cruise->load_cruise_function == _string_id_empty_string)
    {
        csnzprintf(buffer, buffer_size, "no object function");
    }
    else
    {
        s_global_object_attachment_block const * attachment = static_cast<s_global_object_attachment_block const *>(tag_block_get_element_with_size(
            reinterpret_cast<s_tag_block const *>(&object->object.m_pad_D0[0x108 - 0xD0]), load_and_cruise->attachment_index, sizeof(s_global_object_attachment_block)));
        csnzprintf(buffer, buffer_size, "%s -> %s", tag_name_strip_path(attachment->type.name),
            string_id_get_string_const(load_and_cruise->load_cruise_function));
    }

    return buffer;
}
