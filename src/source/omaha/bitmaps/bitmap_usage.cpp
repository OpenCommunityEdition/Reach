#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\bitmaps\\bitmap_usage.cpp"

/* ---------- headers */

#include "omaha\bitmaps\bitmap_usage.h"
#include "omaha\bitmaps\bitmap_tag_definition.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_tag_group_legacy_vtable legacy_bitmap_usage_vtable;
s_tag_group_stream_definition legacy_bitmap_usage_stream_definition;
s_tag_group_sync_definition legacy_bitmap_usage_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_bitmap_usage_vtable_shim(&legacy_bitmap_usage_vtable, &legacy_bitmap_usage_stream_definition, &legacy_bitmap_usage_xsync_declaration);

static s_tag_struct_legacy_vtable bitmap_usage_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition bitmap_usage_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim bitmap_usage_block_struct_definition_vtable_shim(&bitmap_usage_block_struct_definition_legacy_vtable, &bitmap_usage_block_struct_definition_manual_fixup);

/* ---------- public code */

long c_bitmap_usage::get_pc_bitmap_format(e_format format)
{
    static long const k_pc_bitmap_formats[k_format_count] =
    {
        _bitmap_format_dxt5,
        _bitmap_format_dxt5,
        _bitmap_format_a8r8g8b8,
        _bitmap_format_v8u8,
        _bitmap_format_v8u8,
        _bitmap_format_y8,
        _bitmap_format_y8,
        _bitmap_format_y8,
        NONE,
        NONE,
        NONE,
        NONE,
        NONE,
        NONE,
        _bitmap_format_dxt1,
        _bitmap_format_dxt3,
        _bitmap_format_dxt5,
        _bitmap_format_a8r8g8b8,
        _bitmap_format_a8y8,
        _bitmap_format_dxt3a_1111,
        _bitmap_format_a2r10g10b10,
        _bitmap_format_a16b16g16r16,
        _bitmap_format_abgrfp16,
        _bitmap_format_abgrfp32,
        _bitmap_format_ay8,
        _bitmap_format_ay8,
        _bitmap_format_ay8,
        _bitmap_format_a8y8,
        _bitmap_format_a4r4g4b4,
        NONE,
        _bitmap_format_y8,
        NONE,
        NONE,
        _bitmap_format_l16,
        _bitmap_format_r16g16,
        _bitmap_format_abgr16,
        _bitmap_format_16f_red,
        NONE,
        NONE,
        NONE,
        _bitmap_format_16f_red,
        _bitmap_format_y8,
        _bitmap_format_y8,
        _bitmap_format_a8r8g8b8,
        _bitmap_format_a8r8g8b8,
        _bitmap_format_a8r8g8b8,
        NONE,
        _bitmap_format_a8,
        _bitmap_format_a8,
        _bitmap_format_a8,
        NONE,
        NONE,
        NONE,
        NONE,
        _bitmap_format_v8u8,
        _bitmap_format_v8u8,
        _bitmap_format_v8u8,
        _bitmap_format_v16u16,
        _bitmap_format_q8w8v8u8,
    };

    long bitmap_format = NONE;

    if (format != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(96, format>=0 && format<k_format_count);
        bitmap_format = k_pc_bitmap_formats[format];
    }

    return bitmap_format;
}

long c_bitmap_usage::get_xenon_bitmap_format(e_format format)
{
    static long const k_xenon_bitmap_formats[k_format_count] =
    {
        _bitmap_format_dxt5,
        _bitmap_format_dxt5,
        _bitmap_format_a8r8g8b8,
        _bitmap_format_ctx1,
        _bitmap_format_v8u8,
        _bitmap_format_dxt5a_mono,
        _bitmap_format_y8,
        _bitmap_format_dxt5a_mono,
        NONE,
        NONE,
        NONE,
        NONE,
        NONE,
        NONE,
        _bitmap_format_dxt1,
        _bitmap_format_dxt3,
        _bitmap_format_dxt5,
        _bitmap_format_a8r8g8b8,
        _bitmap_format_a8y8,
        _bitmap_format_dxt3a_1111,
        _bitmap_format_a2r10g10b10,
        _bitmap_format_a16b16g16r16,
        _bitmap_format_abgrfp16,
        _bitmap_format_abgrfp32,
        _bitmap_format_ay8,
        _bitmap_format_dxt3a,
        _bitmap_format_dxt5a,
        _bitmap_format_dxn_mono_alpha,
        _bitmap_format_a4r4g4b4,
        NONE,
        _bitmap_format_y8,
        NONE,
        NONE,
        _bitmap_format_l16,
        _bitmap_format_r16g16,
        _bitmap_format_abgr16,
        _bitmap_format_16f_red,
        NONE,
        NONE,
        NONE,
        _bitmap_format_16f_mono,
        _bitmap_format_dxt3a_mono,
        _bitmap_format_dxt5a_mono,
        _bitmap_format_dxt5_red,
        _bitmap_format_dxt5_green,
        _bitmap_format_dxt5_blue,
        NONE,
        _bitmap_format_dxt3a_alpha,
        _bitmap_format_dxt5a_alpha,
        _bitmap_format_a8,
        NONE,
        NONE,
        NONE,
        NONE,
        _bitmap_format_dxn,
        _bitmap_format_ctx1,
        _bitmap_format_v8u8,
        _bitmap_format_v16u16,
        _bitmap_format_q8w8v8u8,
    };

    long bitmap_format = NONE;

    if (format != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(187, format>=0 && format<k_format_count);
        bitmap_format = k_xenon_bitmap_formats[format];
    }

    return bitmap_format;
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: static class c_bitmap_usage const *const const c_bitmap_usage::k_globals; // "?k_globals@c_bitmap_usage@@2QBV1@B"
// char const **bitmap_usage_global_enum_strings; // "?bitmap_usage_global_enum_strings@@3PAPBDA"
// struct s_string_list_definition bitmap_usage_global_enum; // "?bitmap_usage_global_enum@@3Us_string_list_definition@@A"
// public: static char const **c_bitmap_usage::k_global_suffixes; // "?k_global_suffixes@c_bitmap_usage@@2PAPBDA"
// char const **bitmap_usage_format_def_strings; // "?bitmap_usage_format_def_strings@@3PAPBDA"
// struct s_string_list_definition bitmap_usage_format_def; // "?bitmap_usage_format_def@@3Us_string_list_definition@@A"
// struct s_tag_struct_definition bitmap_usage_block_struct_definition; // "?bitmap_usage_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition bitmap_usage_block; // "?bitmap_usage_block@@3Us_tag_block_definition@@A"
// struct s_tag_group bitmap_usage_group; // "?bitmap_usage_group@@3Us_tag_group@@A"
