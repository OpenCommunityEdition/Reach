#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\meter_definitions.cpp"

/* ---------- headers */

#include "omaha\interface\meter_definitions.h"
#include "omaha\bitmaps\bitmaps.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable const meter_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const meter_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim meter_struct_definition_vtable_shim(&meter_struct_definition_legacy_vtable, &meter_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_meter_vtable = { meter_definition_postprocess };
s_tag_group_stream_definition legacy_meter_stream_definition;
s_tag_group_sync_definition legacy_meter_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_meter_vtable_shim(&legacy_meter_vtable, &legacy_meter_stream_definition, &legacy_meter_xsync_declaration);

/* ---------- public code */

void byte_swap_meter_stencil_data(
    meter_definition * meter,
    void * data,
    long size)
{
}

bool meter_definition_postprocess(
    long tag_index,
    bool for_editor)
{
    meter_definition * meter = (meter_definition *)tag_get(METER_GROUP_TAG, tag_index);
    meter->interpolate_colors = (short)PIN(meter->interpolate_colors, _meter_color_interpolation_linearly, k_meter_color_interpolation_mode_count);
    tag_data_resize(&meter->encoded_stencil, 0);
    meter->stencil_bitmaps.index = tag_load(meter->stencil_bitmaps.group_tag, meter->stencil_bitmaps.name, 0x82);
    if (meter->stencil_bitmaps.index != NONE)
    {
        bitmap_group * bitmap = (bitmap_group *)tag_get(BITMAP_GROUP_TAG, meter->stencil_bitmaps.index);
        if (bitmap->sequences.count > meter->stencil_sequence_index)
        {
            bitmap_group_sequence * sequence = (bitmap_group_sequence *)tag_block_get_element_with_size(&bitmap->sequences, meter->stencil_sequence_index, sizeof(bitmap_group_sequence));
            bitmap_data * mask_bitmap = (bitmap_data *)tag_block_get_element_with_size(&bitmap->bitmaps, sequence->first_bitmap_index, sizeof(bitmap_data));
            bitmap_data * levels_bitmap = (bitmap_data *)tag_block_get_element_with_size(&bitmap->bitmaps, sequence->first_bitmap_index + 1, sizeof(bitmap_data));
            if (static_cast<unsigned int>(mask_bitmap->format) == _bitmap_format_y8 && static_cast<unsigned int>(levels_bitmap->format) == _bitmap_format_y8)
            {
                bitmap_data * source_bitmap;
                if (mask_bitmap->width == levels_bitmap->width &&
                    mask_bitmap->height == levels_bitmap->height &&
                    (meter->source_bitmap.index == NONE ||
                     !(source_bitmap = bitmap_group_try_and_get_bitmap(meter->source_bitmap.index, 0)) ||
                     (mask_bitmap->width == source_bitmap->width && mask_bitmap->height == source_bitmap->height)))
                {
                    meter->stencil_width = mask_bitmap->width;
                    meter->stencil_height = mask_bitmap->height;
                    meter->stencil_anchor = mask_bitmap->registration_point;
                    long size;
                    if (tag_data_resize(&meter->encoded_stencil, k_maximum_encoded_stencil_size) &&
                        meter_encode_stencil(mask_bitmap, levels_bitmap, (unsigned char *)meter->encoded_stencil.address, &size))
                    {
                        tag_data_resize(&meter->encoded_stencil, size);
                        assert_tag_debug_untracked_jul_11_2011(168, meter->encoded_stencil.size==size);
                    }
                    else
                    {
                        tag_data_resize(&meter->encoded_stencil, 0);
                        assert_tag_debug_untracked_jul_11_2011(174, !meter->encoded_stencil.size);
                        generate_event(_event_warning, "the meter definition %s exceeds the limit for stencil size.", tag_get_name(tag_index));
                    }
                }
                else
                {
                    generate_event(_event_warning, "the stencil bitmaps and source bitmaps for the meter definition %s are of different dimensions.", tag_get_name(tag_index));
                }
            }
            else
            {
                generate_event(_event_warning, "the meter definition %s specifies stencil bitmaps which are not 16 bits intensity per pixel.", tag_get_name(tag_index));
            }
        }
        else
        {
            generate_event(_event_warning, "the meter definition %s must specify %d stencil bitmaps.", tag_get_name(tag_index), k_meter_stencil_bitmap_count);
        }
        tag_unload(meter->stencil_bitmaps.index);
    }
    else
    {
        generate_event(_event_warning, "the meter definition %s does not specify a stencil bitmap group.", tag_get_name(tag_index));
    }
    return true;
}

bool meter_encode_stencil(
    bitmap_data * mask_bitmap,
    bitmap_data * levels_bitmap,
    unsigned char * encoded_data,
    long * encoded_data_size)
{
    short x;
    short y;
    meter_stencil_header * encoded_row = NULL;
    meter_stencil_pixel * encoded_pixels = NULL;

    assert_tag_debug_untracked_jul_11_2011(214, mask_bitmap && levels_bitmap);
    vassert_tag_debug_untracked_jul_11_2011(215, static_cast<unsigned int>(mask_bitmap->format) == _bitmap_format_y8, "mask_bitmap->format==_bitmap_format_y8");
    vassert_tag_debug_untracked_jul_11_2011(216, static_cast<unsigned int>(levels_bitmap->format) == _bitmap_format_y8, "levels_bitmap->format==_bitmap_format_y8");
    assert_tag_debug_untracked_jul_11_2011(217, mask_bitmap->width==levels_bitmap->width);
    assert_tag_debug_untracked_jul_11_2011(218, mask_bitmap->height==levels_bitmap->height);
    assert_tag_debug_untracked_jul_11_2011(219, encoded_data);

    *encoded_data_size = 0;
    texture_cache_bitmap_load(mask_bitmap, 0.0f);
    texture_cache_bitmap_load(levels_bitmap, 0.0f);

    for (y = 0; y < mask_bitmap->height; y++)
    {
        unsigned char * mask_pixel = (unsigned char *)bitmap_2d_address(mask_bitmap, 0, y, 0);
        unsigned char * levels_pixel = (unsigned char *)bitmap_2d_address(levels_bitmap, 0, y, 0);
        for (x = 0; x < mask_bitmap->width; x++)
        {
            if (*mask_pixel)
            {
                if (!encoded_row)
                {
                    *encoded_data_size += sizeof(meter_stencil_header);
                    if (*encoded_data_size > k_maximum_encoded_stencil_size)
                    {
                        return false;
                    }
                    encoded_row = (meter_stencil_header *)encoded_data;
                    encoded_row->x = x;
                    encoded_row->y = y;
                    encoded_row->count = 0;
                    encoded_data += sizeof(meter_stencil_header);
                    encoded_pixels = (meter_stencil_pixel *)encoded_data;
                }
                assert_tag_debug_untracked_jul_11_2011(254, encoded_pixels);
                *encoded_data_size += sizeof(meter_stencil_pixel);
                encoded_data += sizeof(meter_stencil_pixel);
                if (*encoded_data_size > k_maximum_encoded_stencil_size)
                {
                    return false;
                }
                encoded_pixels[encoded_row->count].mask = *mask_pixel;
                encoded_pixels[encoded_row->count].level = (unsigned short)(*levels_pixel << 8);
                encoded_row->count++;
            }
            else if (encoded_row)
            {
                encoded_row = NULL;
                encoded_pixels = NULL;
            }
            mask_pixel++;
            levels_pixel++;
        }
        encoded_row = NULL;
        encoded_pixels = NULL;
    }

    return true;
}

void * texture_cache_bitmap_load(
    bitmap_data * bitmap,
    float priority)
{
    return (void *)1;
}

/* ---------- private code */
