#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\bitmaps\\bitmap_tag_definition.cpp"

/* ---------- headers */

#include "omaha\bitmaps\bitmap_tag_definition.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\bitmaps\bitmap_group_tag_definition.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_struct_fixup.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char const * bitmap_types_strings[] =
{
    "2D texture",
    "3D texture",
    "cube map",
    "array",
};

s_string_list_definition bitmap_types =
{
    "bitmap_types",
    NUMBEROF(bitmap_types_strings),
    bitmap_types_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    40,
};

static char const * bitmap_formats_strings[] =
{
    "a8",
    "y8",
    "ay8",
    "a8y8",
    "unused1",
    "unused2",
    "r5g6b5",
    "unused3",
    "a1r5g5b5",
    "a4r4g4b4",
    "x8r8g8b8",
    "a8r8g8b8",
    "unused4",
    "unused5",
    "dxt1",
    "dxt3",
    "dxt5",
    "a4r4g4b4 font",
    "unused7",
    "unused8",
    "software rgbfp32",
    "unused9",
    "v8u8",
    "g8b8",
    "abgrfp32",
    "abgrfp16",
    "16f_mono",
    "16f_red",
    "q8w8v8u8",
    "a2r10g10b10",
    "a16b16g16r16",
    "v16u16",
    "l16",
    "r16g16",
    "signedr16g16b16a16",
    "dxt3a",
    "dxt5a",
    "dxt3a_1111",
    "dxn",
    "ctx1",
    "dxt3a_alpha",
    "dxt3a_mono",
    "dxt5a_alpha",
    "dxt5a_mono",
    "dxn_mono_alpha",
    "dxt5_red",
    "dxt5_green",
    "dxt5_blue",
    "depth 24",
};

static s_string_list_definition bitmap_formats =
{
    "bitmap_formats",
    NUMBEROF(bitmap_formats_strings),
    bitmap_formats_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    48,
};

static char const * bitmap_flags_strings[] =
{
    "power of two dimensions*#DO NOT CHANGE",
    "compressed*#DO NOT CHANGE",
    "swap axes*#DO NOT CHANGE",
};

static s_string_list_definition bitmap_flags =
{
    "bitmap_flags",
    NUMBEROF(bitmap_flags_strings),
    bitmap_flags_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    132,
};

char const * bitmap_curve_enum_strings[] =
{
    "unknown",
    "xRGB (gamma about 2.0){SRGB (gamma 2.2)}",
    "gamma 2.0",
    "linear",
    "offset log",
    "sRGB (gamma 2.2)",
};

s_string_list_definition bitmap_curve_enum =
{
    "bitmap_curve_enum",
    NUMBEROF(bitmap_curve_enum_strings),
    bitmap_curve_enum_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    164,
};

s_tag_field bitmap_tags_v1[] =
{
    { _field_tag, "signature*", NULL, NULL },
    { _field_short_integer, "width*:pixels", NULL, NULL },
    { _field_short_integer, "height*:pixels", NULL, NULL },
    { _field_short_integer, "depth*:pixels#depth is 1 for 2D textures and cube maps", NULL, NULL },
    { _field_enum, "type*#determines bitmap 'geometry'", &bitmap_types, NULL },
    { _field_enum, "format*#determines how pixels are represented internally", &bitmap_formats, NULL },
    { _field_word_flags, "flags*", &bitmap_flags, NULL },
    { _field_point_2d, "registration point*", NULL, NULL },
    { _field_short_integer, "mipmap count*", NULL, NULL },
    { _field_pad, "LIXVT", reinterpret_cast<void const *>(2), NULL },
    { _field_long_integer, "pixels offset*", NULL, NULL },
    { _field_pad, "DQHVF", reinterpret_cast<void const *>(4), NULL },
    { _field_pad, "DFEQIFITH", reinterpret_cast<void const *>(4), NULL },
    { _field_pad, "GFTORTKQQ", reinterpret_cast<void const *>(4), NULL },
    { _field_pad, "TKNMMAWFC", reinterpret_cast<void const *>(8), NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static char const * bitmap_more_flags_definition_strings[] =
{
    "delete from cache file*#is this even used anymore?",
    "xbox360 pitch (memory spacing)!*#DO NOT CHANGE",
    "xbox360 byte order!*#DO NOT CHANGE",
    "xbox360 tiled texture!*#DO NOT CHANGE",
    "xbox360 created correctly (hack for bumpmaps)!*#DO NOT CHANGE",
    "xbox360 high resolution offset is valid!*#DO NOT CHANGE",
    "xbox360 use interleaved textures!*#DO NOT CHANGE",
    "xbox360 use on demand only!*#DO NOT CHANGE",
};

static s_string_list_definition bitmap_more_flags_definition =
{
    "bitmap_more_flags_definition",
    NUMBEROF(bitmap_more_flags_definition_strings),
    bitmap_more_flags_definition_strings,
    0,
    0,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    233,
};

s_tag_field bitmap_tags_v2[] =
{
    { _field_short_integer, "width*:pixels#DO NOT CHANGE", NULL, NULL },
    { _field_short_integer, "height*:pixels#DO NOT CHANGE", NULL, NULL },
    { _field_char_integer, "depth*:pixels#DO NOT CHANGE", NULL, NULL },
    { _field_byte_flags, "more flags*", &bitmap_more_flags_definition, NULL },
    { _field_char_enum, "type*#DO NOT CHANGE", &bitmap_types, NULL },
    { _field_char_integer, "four times log2 size*#DO NOT CHANGE", &bitmap_types, NULL },
    { _field_enum, "format*#DO NOT CHANGE", &bitmap_formats, NULL },
    { _field_byte_flags, "flags*", &bitmap_flags, NULL },
    { _field_char_integer, "exponent bias", NULL, NULL },
    { _field_point_2d, "registration point#the 'center' of the bitmap - i.e. for particles", NULL, NULL },
    { _field_char_integer, "mipmap count*#DO NOT CHANGE (not counting the highest resolution)", NULL, NULL },
    { _field_char_enum, "curve#how to convert from pixel value to linear", &bitmap_curve_enum, NULL },
    { _field_char_block_index, "interleaved interop", &bitmap_texture_interleaved_interop_block, NULL },
    { _field_char_integer, "interleaved texture index", NULL, NULL },
    { _field_long_integer, "pixels offset*:bytes#DO NOT CHANGE (offset of the beginning of this bitmap, into pixel data)", NULL, NULL },
    { _field_long_integer, "pixels size*:bytes#DO NOT CHANGE (total bytes used by this bitmap)", NULL, NULL },
    { _field_long_integer, "high res pixels offset offset*#DO NOT CHANGE", NULL, NULL },
    { _field_long_integer, "high res pixels size*#DO NOT CHANGE", NULL, NULL },
    { _field_long_integer, "hardware format*!", NULL, NULL },
    { _field_long_integer, "runtime tag base address*!", NULL, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition bitmap_data_block_field_set[] =
{
    declare_legacy_field_set(bitmap_tags_v1, "bitmap_tags_v1", sizeof(s_bitmap_data_v1), 0, NONE, load_old_bitmap),
    declare_legacy_field_set(bitmap_tags_v2, "bitmap_tags_v2", sizeof(bitmap_data), 0, NONE, NULL),
};

s_tag_block_definition bitmap_data_block_def =
{
    "bitmap_data_block_def",
    "bitmap_data_block_def",
    MAXIMUM_BITMAPS_PER_BITMAP_GROUP,
    "MAXIMUM_BITMAPS_PER_BITMAP_GROUP",
    &bitmap_data_block_def_struct_definition,
};

static s_tag_struct_legacy_vtable bitmap_data_block_def_struct_definition_legacy_vtable =
{
    NULL,
    postprocess_bitmap,
    NULL,
    delete_bitmap,
};
static s_tag_struct_manual_fixup_definition bitmap_data_block_def_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim bitmap_data_block_def_struct_definition_vtable_shim(&bitmap_data_block_def_struct_definition_legacy_vtable, &bitmap_data_block_def_struct_definition_manual_fixup);

s_tag_struct_definition bitmap_data_block_def_struct_definition =
{
    "bitmap_data_block_def",
    "bitmap_data_block_def",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    529,
    { 0xDEB0516A, 0x021C4498, 0x9941C6CD, 0xC294AA69 },
    bitmap_data_block_field_set[NUMBEROF(bitmap_data_block_field_set) - 1].fields,
    bitmap_data_block_field_set[NUMBEROF(bitmap_data_block_field_set) - 1].struct_size,
    bitmap_data_block_field_set[NUMBEROF(bitmap_data_block_field_set) - 1].size_string,
    bitmap_data_block_field_set[NUMBEROF(bitmap_data_block_field_set) - 1].alignment_bits,
    static_cast<unsigned long>(NONE),
    NONE,
    NULL,
    NUMBEROF(bitmap_data_block_field_set) - 1,
    bitmap_data_block_field_set,
    NUMBEROF(bitmap_data_block_field_set),
    NUMBEROF(bitmap_data_block_field_set) > 1 ? &bitmap_data_block_field_set[NUMBEROF(bitmap_data_block_field_set) - 2] : NULL,
    false,
    &bitmap_data_block_def_struct_definition_vtable_shim,
};

/* ---------- public code */

bool load_old_bitmap(
    unsigned long struct_tag,
    s_tag_field const * old_fields,
    long old_element_count,
    long old_element_size,
    void * old_elements,
    s_tag_field const * new_fields,
    long new_element_count,
    long new_element_size,
    void * new_elements)
{
    if (struct_tag != 0)
    {
        assert_tag_debug_untracked_jul_11_2011(329, 0);
        return false;
    }

    long common_count = old_element_count > new_element_count ? new_element_count : old_element_count;
    s_bitmap_data_v1 * old_bitmaps = static_cast<s_bitmap_data_v1 *>(old_elements);
    bitmap_data * new_bitmaps = static_cast<bitmap_data *>(new_elements);

    memset(new_bitmaps, 0, new_element_count * sizeof(bitmap_data));
    for (long bitmap_index = 0; bitmap_index < common_count; bitmap_index++)
    {
        s_bitmap_data_v1 * old_bitmap = &old_bitmaps[bitmap_index];
        bitmap_data * new_bitmap = &new_bitmaps[bitmap_index];

        memcpy(new_bitmap, old_bitmap, sizeof(s_bitmap_data_v1));
        memset(old_bitmap, 0, sizeof(s_bitmap_data_v1));
    }

    return true;
}

bool postprocess_bitmap(long tag_index, void * element, bool for_editor)
{
    bool result = true;

    if (!for_editor)
    {
        bitmap_data * bitmap = static_cast<bitmap_data *>(element);
        result = bitmap_verify(bitmap, false);
    }

    return result;
}

void delete_bitmap(void * element)
{
    bitmap_data * bitmap = static_cast<bitmap_data *>(element);
    bitmap_delete(bitmap);
}

/* ---------- private code */
