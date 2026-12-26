#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory\\texture_page.cpp"

/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\integer_math.h"
#include "omaha\memory\texture_page.h"

/* ---------- constants */

#define MAXIMUM_TEXTURES_PER_PAGE 0x7FFF
#define MAXIMUM_TEXTURE_CHANNELS 512

/* ---------- definitions */

/* ---------- prototypes */

static bool qsort_texture_indexes(long texture_index_a, long texture_index_b, void const * sort_data);

/* ---------- globals */

/* ---------- public code */

texture_page * texture_page_new(unsigned long format, short page_width, short page_height, short spacing, c_allocation_interface * allocation)
{
    texture_page * texture_page = static_cast<struct texture_page *>(allocation->allocate(sizeof(struct texture_page), __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 33, "texture page", NULL, NULL));

    assert_tag_debug_untracked_jul_11_2011(35, page_width>0 && page_height>0);

    if (texture_page)
    {
        memset(texture_page, 0, sizeof(struct texture_page));
        texture_page->width = page_width;
        texture_page->height = page_height;
        texture_page->spacing = spacing;
        texture_page->format = format;
        texture_page->used_area = 0;
        texture_page->sorted_area = 0;
        texture_page->contains_unsorted_textures = false;
        texture_page->allocation = allocation;
        texture_page->textures = data_new("texture page textures", MAXIMUM_TEXTURES_PER_PAGE, sizeof(texture_page_texture), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 50, allocation);

        if (texture_page->textures)
        {
            data_make_valid(texture_page->textures);
            texture_page_verify(texture_page);
        }
        else
        {
            allocation->deallocate(texture_page, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 59);
            texture_page = NULL;
        }
    }

    return texture_page;
}

void texture_page_delete(texture_page * texture_page)
{
    texture_page_verify(texture_page);

    data_dispose(texture_page->textures, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 72);
    texture_page->allocation->deallocate(texture_page, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 73);
}

void texture_page_textures_begin(texture_page * texture_page)
{
    texture_page_verify(texture_page);
    assert_tag_debug_untracked_jul_11_2011(82, !texture_page->contains_unsorted_textures);

    texture_page->contains_unsorted_textures = true;
}

long texture_page_texture_new(texture_page * texture_page, short width, short height, bool immediate)
{
    long texture_index = NONE;

    texture_page_verify(texture_page);
    assert_tag_debug_untracked_jul_11_2011(100, immediate || texture_page->contains_unsorted_textures);

    if (width <= texture_page->width && height <= texture_page->height &&
        texture_page->used_area + width * height < texture_page->width * texture_page->height)
    {
        texture_index = datum_new(texture_page->textures);
        if (texture_index != NONE)
        {
            texture_page_texture * texture = texture_page_texture_get(texture_page, texture_index);

            texture->width = width;
            texture->height = height;
            texture->sorted = !texture_page->contains_unsorted_textures;
            texture_page->used_area += width * height;

            if (immediate && !texture_page_resort(texture_page))
            {
                texture_page->used_area -= width * height;
                datum_delete(texture_page->textures, texture_index);
                texture_index = NONE;
            }
        }
    }

    return texture_index;
}

void texture_page_textures_cancel(texture_page * texture_page)
{
    texture_page_verify(texture_page);
    assert_tag_debug_untracked_jul_11_2011(142, texture_page->contains_unsorted_textures);

    texture_page_texture * texture;
    short texture_index;
    for (texture_index = 0, texture = static_cast<texture_page_texture *>(DATA_ARRAY_GET_DATA(texture_page->textures));
        texture_index < texture_page->textures->active_count;
        texture_index++, texture++)
    {
        if (texture->identifier && !texture->sorted)
        {
            texture_page->used_area -= texture->width * texture->height;
            datum_delete(texture_page->textures, texture_index);
        }
    }

    texture_page->contains_unsorted_textures = false;

    bool resort_succeeded = texture_page_resort(texture_page);
    assert_tag_debug_untracked_jul_11_2011(161, resort_succeeded);
}

bool texture_page_textures_end(texture_page * texture_page)
{
    texture_page_verify(texture_page);
    assert_tag_debug_untracked_jul_11_2011(174, texture_page->contains_unsorted_textures);

    bool result = texture_page_resort(texture_page);
    if (result)
    {
        texture_page_texture * texture;
        short texture_index;
        for (texture_index = 0, texture = static_cast<texture_page_texture *>(DATA_ARRAY_GET_DATA(texture_page->textures));
            texture_index < texture_page->textures->active_count;
            texture_index++, texture++)
        {
            if (texture->identifier)
            {
                texture->sorted = true;
            }
        }

        texture_page->contains_unsorted_textures = false;
    }

    return result;
}

void texture_page_texture_delete(texture_page * texture_page, long texture_index)
{
    texture_page_verify(texture_page);

    datum_delete(texture_page->textures, texture_index);
    texture_page_resort(texture_page);
}

texture_page_texture * texture_page_texture_get(texture_page * texture_page, long texture_index)
{
    texture_page_verify(texture_page);

    return DATUM_GET(texture_page->textures, texture_page_texture, texture_index);
}

bool texture_page_resize(texture_page * texture_page, short width, short height)
{
    texture_page_verify(texture_page);

    short original_width = texture_page->width;
    short original_height = texture_page->height;
    bool success;

    texture_page->width = width;
    texture_page->height = height;

    if (texture_page_resort(texture_page))
    {
        success = true;
    }
    else
    {
        texture_page->width = original_width;
        texture_page->height = original_height;
        texture_page_resort(texture_page);
        success = false;
    }

    return success;
}

void texture_page_shrink_to_used_size(texture_page * texture_page)
{
    long width = texture_page->width;
    long height = texture_page->height;

    {
        unsigned long step;
        unsigned long new_width;
        for (step = texture_page->width / 4, new_width = texture_page->width / 2; step > 0; step >>= 1)
        {
            if (texture_page_resize(texture_page, static_cast<short>(new_width), texture_page->height))
            {
                new_width -= step;
            }
            else
            {
                new_width += step;
            }
        }
    }

    {
        unsigned long step;
        unsigned long new_height;
        for (step = texture_page->height / 4, new_height = texture_page->height / 2; step > 0; step >>= 1)
        {
            if (texture_page_resize(texture_page, texture_page->width, static_cast<short>(new_height)))
            {
                new_height -= step;
            }
            else
            {
                new_height += step;
            }
        }
    }
}

float texture_page_fraction_used(texture_page const * texture_page, bool sorted)
{
    return static_cast<float>(sorted ? texture_page->sorted_area : texture_page->used_area) / static_cast<float>(texture_page->width * texture_page->height);
}

void texture_page_verify(texture_page const * texture_page)
{
    assert_tag_debug_untracked_jul_11_2011(306, texture_page);
    assert_tag_debug_untracked_jul_11_2011(307, texture_page->width>0 && texture_page->height>0);

    data_verify(texture_page->textures);
}

bool texture_page_resort(texture_page * texture_page)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(337, (texture_page->spacing==0) || (ceiling_power2(texture_page->spacing)==texture_page->spacing));
    texture_page_verify(texture_page);

    long sorted_texture_indexes[MAXIMUM_TEXTURES_PER_PAGE];
    long sorted_texture_count = 0;
    short texture_index;
    texture_page_texture * current_texture;
    for (texture_index = 0, current_texture = static_cast<texture_page_texture *>(DATA_ARRAY_GET_DATA(texture_page->textures));
        texture_index < texture_page->textures->active_count;
        texture_index++, current_texture++)
    {
        if (current_texture->identifier)
        {
            assert_tag_debug_untracked_jul_11_2011(351, VALID_INDEX(sorted_texture_count, NUMBEROF(sorted_texture_indexes)));
            sorted_texture_indexes[sorted_texture_count] = texture_index | (current_texture->identifier << 16);
            sorted_texture_count++;
        }
    }

    qsort_4byte(sorted_texture_indexes, sorted_texture_count, qsort_texture_indexes, texture_page);

    {
        short spacing = sorted_texture_count > 1 ? texture_page->spacing : 0;
        short spacing_mask = spacing ? ceiling_power2(texture_page->spacing) - 1 : 0;

        texture_page->sorted_area = 0;

        short channel_count = 1;
        texture_page_channel texture_channels[MAXIMUM_TEXTURE_CHANNELS];
        texture_channels[0].x = 0;
        texture_channels[0].y = 0;
        texture_channels[0].height = texture_page->height;

        for (texture_index = 0; texture_index < sorted_texture_count; texture_index++)
        {
            texture_page_texture * texture = texture_page_texture_get(texture_page, sorted_texture_indexes[texture_index]);
            short width = texture->width + spacing * 2;
            short height = texture->height + spacing * 2;

            if (width & spacing_mask)
            {
                width = (width & ~spacing_mask) + spacing;
            }
            if (height & spacing_mask)
            {
                height = (height & ~spacing_mask) + spacing;
            }

            short current_channel_index;
            for (current_channel_index = 0; current_channel_index < channel_count; current_channel_index++)
            {
                texture_page_channel * channel = &texture_channels[current_channel_index];
                if (width <= texture_page->width - channel->x && height <= channel->height)
                {
                    break;
                }
            }

            if (current_channel_index < channel_count)
            {
                texture_page_channel * channel = &texture_channels[current_channel_index];
                short remaining_height = channel->height - height;

                texture->x = channel->x + spacing;
                texture->y = channel->y + spacing;

                if (remaining_height)
                {
                    texture_page_channel * new_channel = &texture_channels[channel_count];
                    channel_count++;
                    assert_tag_debug_untracked_jul_11_2011(405, channel_count<MAXIMUM_TEXTURE_CHANNELS);

                    new_channel->x = channel->x;
                    new_channel->y = channel->y + height;
                    new_channel->height = remaining_height;
                }

                channel->height = height;
                channel->x += width;
                texture_page->sorted_area += width * height;
            }
            else
            {
                success = false;
                break;
            }
        }
    }

    return success;
}

/* ---------- private code */

static bool qsort_texture_indexes(long texture_index_a, long texture_index_b, void const * sort_data)
{
    texture_page * texture_page = static_cast<struct texture_page *>(const_cast<void *>(sort_data));

    return texture_page_texture_get(texture_page, texture_index_b)->height - texture_page_texture_get(texture_page, texture_index_a)->height > 0;
}
