/* ---------- headers */

#include "omaha\text\font_group.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\algorithms\binary_search.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\text\font_fallback.h"
#include "omaha\text\font_loading.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\text\\font_group.cpp"

/* ---------- constants */

enum
{
    k_font_header_version = 0xF0000005,
    k_font_package_file_header_version = 0xC0000003,
    k_font_color_mask = 0x0FFF,
    k_font_max_character_width = 256,
    k_font_max_bitmap_height = 256,
    k_font_max_bitmap_width = 64,
    k_font_max_line_metric = 64,
    k_font_max_leading_width = 256,
    k_font_max_packed_pixel_size_bytes = 8192,
    k_font_max_unpacked_pixel_size_bytes = 32768,
    k_font_max_total_packed_pixel_size_bytes = 0x08000000,
    k_font_max_location_table_count = 65536,
    k_font_max_package_table_count = 65536,
    k_font_max_kerning_pair_count = 255,
    k_font_max_rle_run_length = 63,
    k_font_max_transparent_sub_run = 5,
    k_font_max_opaque_sub_run = 4,
    k_font_quantized_pixel_max = 0x7,
    k_font_pixel_shift = 13,
    k_font_color_extension_shift = 12,
    k_font_default_line_height = 10,
};

/* ---------- definitions */

struct s_font_package_entry
{
    unsigned long first_character_key;
    unsigned long last_character_key;
};

struct s_font_character_metrics
{
    short character_width;
    unsigned short packed_size;
    short bitmap_height;
    short bitmap_width;
    short initial_offset;
    short character_baseline;
};

struct s_font_package_header_entry
{
    long header_offset;
    long header_size;
    short first_package_index;
    short package_count;
};

/* ---------- globals */

extern long const s_font_header_bs_codes[] =
{
    _begin_bs_array, 1,
    _4byte,
    _begin_bs_array, 32, _1byte, _end_bs_array,
    _2byte,
    _2byte,
    _2byte,
    _2byte,
    _4byte,
    _4byte,
    _begin_bs_array, 256, _1byte, _end_bs_array,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

static byte_swap_definition g_font_header_bs_definition =
{
    "s_font_header",
    sizeof(s_font_header),
    s_font_header_bs_codes,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    39,
    'bysw',
    false,
};

extern long const s_kerning_pair_bs_codes[] =
{
    _begin_bs_array, 1,
    _1byte,
    _1byte,
    _end_bs_array,
};

static byte_swap_definition g_kerning_pair_bs_definition =
{
    "s_kerning_pair",
    sizeof(s_kerning_pair),
    s_kerning_pair_bs_codes,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    75,
    'bysw',
    false,
};

extern long const s_font_package_entry_bs_codes[] =
{
    _begin_bs_array, 1,
    _4byte,
    _4byte,
    _end_bs_array,
};

static byte_swap_definition g_font_package_entry_bs_definition =
{
    "s_font_package_entry",
    sizeof(s_font_package_entry),
    s_font_package_entry_bs_codes,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    83,
    'bysw',
    false,
};

extern long const s_font_package_file_header_bs_codes[] =
{
    _begin_bs_array, 1,
    _4byte,
    _4byte,
    _begin_bs_array, k_font_package_maximum_fonts, _4byte, _4byte, _2byte, _2byte, _end_bs_array,
    _begin_bs_array, k_font_package_maximum_fonts, _4byte, _end_bs_array,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

static byte_swap_definition g_font_package_file_header_bs_definition =
{
    "s_font_package_file_header",
    sizeof(s_font_package_file_header),
    s_font_package_file_header_bs_codes,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    91,
    'bysw',
    false,
};

extern long const s_font_package_bs_codes[] =
{
    _begin_bs_array, 1,
    _2byte,
    _2byte,
    _2byte,
    _2byte,
    _end_bs_array,
};

static byte_swap_definition g_font_package_bs_definition =
{
    "s_font_package",
    sizeof(s_font_package),
    s_font_package_bs_codes,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    117,
    'bysw',
    false,
};

extern long const s_font_package_character_bs_codes[] =
{
    _begin_bs_array, 1,
    _4byte,
    _2byte,
    _2byte,
    _end_bs_array,
};

static byte_swap_definition g_font_package_character_bs_definition =
{
    "s_font_package_character",
    sizeof(s_font_package_character),
    s_font_package_character_bs_codes,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    128,
    'bysw',
    false,
};

extern long const s_font_character_bs_codes[] =
{
    _begin_bs_array, 1,
    _2byte,
    _2byte,
    _2byte,
    _2byte,
    _2byte,
    _2byte,
    _end_bs_array,
};

static byte_swap_definition g_font_character_bs_definition =
{
    "s_font_character",
    sizeof(s_font_character),
    s_font_character_bs_codes,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    137,
    'bysw',
    false,
};

/* ---------- prototypes */

long package_table_search_function(void const * key, void const * element, void const * data);
long character_table_search_function(void const * key, void const * element, void const * data);
long font_unpack_character_pixels(long source_packed_size, void const * source_packed, long maximum_destination_pixel_count, unsigned short * destination_pixels);
unsigned char encode_pixel(unsigned short pixel);
unsigned short decode_pixel(unsigned short color, unsigned char quantized_pixel);
long get_run_length(unsigned short current_color, unsigned short const * src, long maximum_length, bool restrict_to_extremes);

/* ---------- public code */

void font_header_byteswap(s_font_header * header)
{
    byte_swap_data(&g_font_header_bs_definition, header, 1);
}

void font_kerning_pairs_byteswap(s_kerning_pair * kerning_pairs, long count)
{
    byte_swap_data(&g_kerning_pair_bs_definition, kerning_pairs, count);
}

void font_package_entries_byteswap(s_font_package_entry * entries, long count)
{
    byte_swap_data(&g_font_package_entry_bs_definition, entries, count);
}

void font_package_file_header_byteswap(s_font_package_file_header * header)
{
    byte_swap_data(&g_font_package_file_header_bs_definition, header, 1);
}

void font_package_header_byteswap(s_font_package * package)
{
    byte_swap_data(&g_font_package_bs_definition, package, 1);
}

void font_package_character_byteswap(s_font_package_character * package_character)
{
    byte_swap_data(&g_font_package_character_bs_definition, package_character, 1);
}

void font_character_byteswap(s_font_character * character)
{
    byte_swap_data(&g_font_character_bs_definition, character, 1);
}

long font_get_line_height(s_font_header const * header)
{
    long line_height = k_font_default_line_height;
    if (header)
    {
        line_height = header->ascending_height + header->descending_height + header->leading_height;
    }
    return line_height;
}

short font_get_kerning_pair_offset(s_font_header const * header, unsigned long first_character, unsigned long second_character)
{
    short kerning_offset = 0;
    assert_tag_debug_untracked_jul_11_2011(236, header);

    if (first_character > 0 && second_character > 0 && first_character <= 255 && second_character <= 255)
    {
        s_kerning_pair const * kerning_pairs = static_cast<s_kerning_pair const *>(offset_pointer(header, header->kerning_pairs_offset));
        long first_kerning_pair_index = header->character_first_kerning_pair_index[first_character];
        long last_kerning_pair_index = first_character < 255
            ? static_cast<long>(header->character_first_kerning_pair_index[first_character + 1])
            : header->kerning_pair_count;
        long kerning_pair_index = 0;

        assert_tag_debug_untracked_jul_11_2011(247, first_kerning_pair_index<=header->kerning_pair_count);
        assert_tag_debug_untracked_jul_11_2011(248, last_kerning_pair_index<=header->kerning_pair_count);
        assert_tag_debug_untracked_jul_11_2011(249, first_kerning_pair_index<=last_kerning_pair_index);

        for (kerning_pair_index = first_kerning_pair_index; kerning_pair_index < last_kerning_pair_index; kerning_pair_index++)
        {
            if (kerning_pairs[kerning_pair_index].second_character == second_character)
            {
                kerning_offset = kerning_pairs[kerning_pair_index].offset;
                break;
            }
            else if (kerning_pairs[kerning_pair_index].second_character > second_character)
            {
                break;
            }
        }
    }

    return kerning_offset;
}

long font_package_table_find_character(s_font_package_file_header const * package_header, unsigned long character_key)
{
    s_font_package_entry const * package_table = static_cast<s_font_package_entry const *>(offset_pointer(package_header, package_header->package_table_offset));
    long package_index = binary_search_elements(
        reinterpret_cast<void const *>(character_key),
        package_table,
        package_header->package_table_count,
        sizeof(s_font_package_entry),
        package_table_search_function,
        0);

    {
        long found_package_index = NONE;
        for (long test_package_index = 0; test_package_index < package_header->package_table_count; test_package_index++)
        {
            assert_tag_debug_untracked_jul_11_2011(312, package_table[test_package_index].first_character_key<=package_table[test_package_index].last_character_key);
            if (test_package_index > 0)
            {
                assert_tag_debug_untracked_jul_11_2011(315, package_table[test_package_index].first_character_key>package_table[test_package_index-1].last_character_key);
            }
            if (test_package_index < package_header->package_table_count - 1)
            {
                assert_tag_debug_untracked_jul_11_2011(319, package_table[test_package_index].last_character_key<package_table[test_package_index+1].first_character_key);
            }
            if (character_key >= package_table[test_package_index].first_character_key &&
                character_key <= package_table[test_package_index].last_character_key)
            {
                assert_tag_debug_untracked_jul_11_2011(325, found_package_index==NONE);
                found_package_index = test_package_index;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(330, package_index==found_package_index);
    }

    return package_index;
}

long package_table_search_function(void const * key, void const * element, void const * data)
{
    unsigned long character_key = reinterpret_cast<unsigned long>(key);
    s_font_package_entry const * entry = static_cast<s_font_package_entry const *>(element);
    if (character_key < entry->first_character_key)
    {
        return -1;
    }
    else if (character_key > entry->last_character_key)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

s_font_character const * font_package_get_character(s_font_package const * package, unsigned long character_key)
{
    s_font_package_character const * character_table = static_cast<s_font_package_character const *>(offset_pointer(package, package->table_offset));
    s_font_character const * character = 0;

    assert_tag_debug_untracked_jul_11_2011(367, package->table_offset>=sizeof(s_font_package) && package->table_offset+package->table_count*sizeof(s_font_package_character)<=k_font_package_size);
    assert_tag_debug_untracked_jul_11_2011(368, package->data_offset>=package->table_offset+package->table_count*sizeof(s_font_package_character));
    assert_tag_debug_untracked_jul_11_2011(369, package->data_offset+package->data_size<=k_font_package_size);

    long character_index = binary_search_elements(
        reinterpret_cast<void const *>(character_key),
        character_table,
        package->table_count,
        sizeof(s_font_package_character),
        character_table_search_function,
        0);

    {
        long test_character_index;
        long found_character_index = NONE;
        for (test_character_index = 0; test_character_index < package->table_count; test_character_index++)
        {
            if (character_table[test_character_index].character_code == character_key)
            {
                assert_tag_debug_untracked_jul_11_2011(385, found_character_index==NONE);
                found_character_index = test_character_index;
            }
        }
        assert_tag_debug_untracked_jul_11_2011(390, character_index==found_character_index);
    }

    if (character_index != NONE)
    {
        unsigned short character_offset = character_table[character_index].offset;
        if (character_offset >= package->data_offset &&
            character_offset + sizeof(s_font_character) <= static_cast<unsigned long>(package->data_offset + package->data_size))
        {
            s_font_character const * candidate = static_cast<s_font_character const *>(offset_pointer(package, character_offset));
            if (font_character_validate(candidate))
            {
                if (character_offset + sizeof(s_font_character) + candidate->packed_size <= static_cast<unsigned long>(package->data_offset + package->data_size))
                {
                    character = candidate;
                }
                else
                {
                    generate_event(
                        _event_error,
                        "fonts: package 0x%08X character key 0x%08X index #%d s_font_character offset %d char_size %d packed_size %d invalid in data [%d, %d+%d)",
                        package,
                        character_key,
                        character_index,
                        character_offset,
                        sizeof(s_font_character),
                        candidate->packed_size,
                        package->data_offset,
                        package->data_offset,
                        package->data_size);
                }
            }
            else
            {
                generate_event(
                    _event_error,
                    "fonts: package 0x%08X character key 0x%08X index #%d has invalid s_font_character",
                    package,
                    character_key,
                    character_index);
            }
        }
        else
        {
            generate_event(
                _event_error,
                "fonts: package 0x%08X character key 0x%08X index #%d s_font_character offset %d char_size %d invalid in data [%d, %d+%d]",
                package,
                character_key,
                character_index,
                character_offset,
                sizeof(s_font_character),
                package->data_offset,
                package->data_offset,
                package->data_size);
        }
    }

    return character;
}

long character_table_search_function(void const * key, void const * element, void const * data)
{
    unsigned long character_key = reinterpret_cast<unsigned long>(key);
    s_font_package_character const * entry = static_cast<s_font_package_character const *>(element);
    if (character_key < entry->character_code)
    {
        return -1;
    }
    else if (character_key > entry->character_code)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

long font_pack_character_pixels(
    long source_pixel_count,
    unsigned short const * source_pixels,
    long maximum_destination_packed_size,
    void * destination_packed)
{
    short current_color = k_font_color_mask;
    long characters_remaining = source_pixel_count;
    long packed_size = 0;
    unsigned short const * src = source_pixels;
    unsigned char * dst = static_cast<unsigned char *>(destination_packed);

    while (characters_remaining > 0)
    {
        long run_length;
        long minor_code;
        long type;
        long characters_encoded = 0;
        long run_length_plus_one;
        unsigned char encoded_pixel;
        bool color_change;

        run_length = get_run_length(current_color, src, characters_remaining, true);
        run_length_plus_one = characters_remaining > 1
            ? get_run_length(current_color, src + 1, characters_remaining - 1, true)
            : 0;
        encoded_pixel = encode_pixel(src[0]);
        color_change = current_color != (src[0] & k_font_color_mask);
        if (characters_remaining > 1 && !color_change)
        {
            color_change = current_color != (src[1] & k_font_color_mask);
        }

        assert_tag_debug_untracked_jul_11_2011(462, run_length<=characters_remaining);
        assert_tag_debug_untracked_jul_11_2011(463, run_length_plus_one<=(characters_remaining-1));

        if (color_change)
        {
            current_color = src[0] & k_font_color_mask;
            type = 0;
            packed_size += 3;
            if (dst)
            {
                assert_tag_debug_untracked_jul_11_2011(474, packed_size<=maximum_destination_packed_size);
                *dst = static_cast<unsigned char>(type << 6);
                dst++;
                *dst = static_cast<unsigned char>((src[0] & 0xFF00) >> 8);
                dst++;
                *dst = static_cast<unsigned char>(src[0] & 0x00FF);
                dst++;
            }
            characters_encoded = 1;
        }
        else if (run_length >= 2)
        {
            type = 0 != encoded_pixel;
            run_length = run_length > k_font_max_rle_run_length ? k_font_max_rle_run_length : run_length;
            packed_size += 1;
            if (dst)
            {
                assert_tag_debug_untracked_jul_11_2011(491, packed_size<=maximum_destination_packed_size);
                *dst = static_cast<unsigned char>((type << 6) | run_length);
                dst++;
            }
            characters_encoded = run_length;
        }
        else if (characters_remaining >= 2 && run_length_plus_one <= 1)
        {
            type = 3;
            packed_size += 1;
            if (dst)
            {
                assert_tag_debug_untracked_jul_11_2011(506, packed_size<=maximum_destination_packed_size);
                *dst = static_cast<unsigned char>((type << 6) | (encode_pixel(src[0]) << 3) | encode_pixel(src[1]));
                dst++;
            }
            characters_encoded = 2;
        }
        else
        {
            type = 2;
            minor_code = 0;
            if (run_length_plus_one >= 2)
            {
                if (encode_pixel(src[1]) == 0)
                {
                    run_length_plus_one = run_length_plus_one > k_font_max_transparent_sub_run ? k_font_max_transparent_sub_run : run_length_plus_one;
                    switch (run_length_plus_one)
                    {
                    case 2: minor_code = 7; break;
                    case 3: minor_code = 6; break;
                    case 4: minor_code = 5; break;
                    case 5: minor_code = 4; break;
                    default:
                        halt_tag_debug_untracked_jul_11_2011(530, "unreachable");
                        break;
                    }
                }
                else
                {
                    assert_tag_debug_untracked_jul_11_2011(535, encode_pixel(src[1])==0x7);
                    run_length_plus_one = run_length_plus_one > k_font_max_opaque_sub_run ? k_font_max_opaque_sub_run : run_length_plus_one;
                    switch (run_length_plus_one)
                    {
                    case 2: minor_code = 3; break;
                    case 3: minor_code = 2; break;
                    case 4: minor_code = 1; break;
                    default:
                        halt_tag_debug_untracked_jul_11_2011(544, "unreachable");
                        break;
                    }
                }
            }
            packed_size += 1;
            if (dst)
            {
                assert_tag_debug_untracked_jul_11_2011(553, packed_size<=maximum_destination_packed_size);
                *dst = static_cast<unsigned char>((type << 6) | ((encode_pixel(src[0]) & k_font_quantized_pixel_max) << 3) | minor_code);
                dst++;
            }
            switch (minor_code)
            {
            case 0: characters_encoded = 1; break;
            case 3:
            case 7: characters_encoded = 3; break;
            case 2:
            case 6: characters_encoded = 4; break;
            case 1:
            case 5: characters_encoded = 5; break;
            case 4: characters_encoded = 6; break;
            default:
                halt_tag_debug_untracked_jul_11_2011(584, "unreachable");
                break;
            }
        }

        assert_tag_debug_untracked_jul_11_2011(588, characters_encoded <= characters_remaining);
        characters_remaining -= characters_encoded;
        src += characters_encoded;

        if (destination_packed)
        {
            long unpacked_size = font_unpack_character_pixels(packed_size, destination_packed, 0, 0);
            assert_tag_debug_untracked_jul_11_2011(598, unpacked_size == (source_pixel_count-characters_remaining));
        }
    }

    if (destination_packed)
    {
        assert_tag_debug_untracked_jul_11_2011(605, packed_size<=maximum_destination_packed_size);
        assert_tag_debug_untracked_jul_11_2011(606, packed_size==(((long) dst)-((long) destination_packed)));
    }

    return packed_size;
}

long font_unpack_character_pixels(
    long source_packed_size,
    void const * source_packed,
    long maximum_destination_pixel_count,
    unsigned short * destination_pixels)
{
    long bytes_remaining = source_packed_size;
    long unpacked_size = 0;
    unsigned char const * src = static_cast<unsigned char const *>(source_packed);
    unsigned short * dst = destination_pixels;
    unsigned short current_color = k_font_color_mask;

    while (bytes_remaining > 0)
    {
        long run_length = 0;
        unsigned short run_pixel = 0;
        long bytes_consumed = 0;
        long type;
        long minor_code;
        type = (src[0] >> 6) & 0x3;

        switch (type)
        {
        case 0:
        case 1:
            run_length = src[0] & 0x3F;
            if (run_length == 0 && type == 0)
            {
                unsigned short color_high = static_cast<unsigned short>(src[1] << 8);
                unsigned short color_low = src[2];
                current_color = (color_high | color_low) & k_font_color_mask;
                unpacked_size += 1;
                if (dst)
                {
                    assert_tag_debug_untracked_jul_11_2011(649, unpacked_size<=maximum_destination_pixel_count);
                    *dst = color_high | color_low;
                    dst++;
                }
                bytes_consumed = 3;
            }
            else
            {
                unpacked_size += run_length;
                if (dst)
                {
                    run_pixel = decode_pixel(current_color, (0 == type) ? 0 : 0x7);
                    assert_tag_debug_untracked_jul_11_2011(663, unpacked_size<=maximum_destination_pixel_count);
                    for (long pixel_index = 0; pixel_index < run_length; pixel_index++)
                    {
                        dst[pixel_index] = run_pixel;
                    }
                    dst += run_length;
                }
                bytes_consumed = 1;
            }
            break;

        case 3:
            unpacked_size += 2;
            if (dst)
            {
                assert_tag_debug_untracked_jul_11_2011(681, unpacked_size<=maximum_destination_pixel_count);
                *dst = decode_pixel(current_color, static_cast<unsigned char>((src[0] >> 3) & k_font_quantized_pixel_max));
                dst++;
                *dst = decode_pixel(current_color, static_cast<unsigned char>(src[0] & k_font_quantized_pixel_max));
                dst++;
            }
            bytes_consumed = 1;
            break;

        case 2:
            unpacked_size += 1;
            if (dst)
            {
                assert_tag_debug_untracked_jul_11_2011(694, unpacked_size<=maximum_destination_pixel_count);
                *dst = decode_pixel(current_color, static_cast<unsigned char>((src[0] >> 3) & k_font_quantized_pixel_max));
                dst++;
            }
            minor_code = src[0] & k_font_quantized_pixel_max;
            switch (minor_code)
            {
            case 0:
                run_length = 0;
                break;
            case 4:
                run_length = 5;
                run_pixel = decode_pixel(current_color, 0);
                break;
            case 1:
                run_length = 4;
                run_pixel = decode_pixel(current_color, k_font_quantized_pixel_max);
                break;
            case 7:
                run_length = 2;
                run_pixel = decode_pixel(current_color, 0);
                break;
            case 3:
                run_length = 2;
                run_pixel = decode_pixel(current_color, k_font_quantized_pixel_max);
                break;
            case 6:
                run_length = 3;
                run_pixel = decode_pixel(current_color, 0);
                break;
            case 2:
                run_length = 3;
                run_pixel = decode_pixel(current_color, k_font_quantized_pixel_max);
                break;
            case 5:
                run_length = 4;
                run_pixel = decode_pixel(current_color, 0);
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(742, "unreachable");
                break;
            }
            unpacked_size += run_length;
            if (run_length != 0 && dst)
            {
                assert_tag_debug_untracked_jul_11_2011(751, unpacked_size<=maximum_destination_pixel_count);
                for (long pixel_index = 0; pixel_index < run_length; pixel_index++)
                {
                    dst[pixel_index] = run_pixel;
                }
                dst += run_length;
            }
            bytes_consumed = 1;
            break;

        default:
            halt_tag_debug_untracked_jul_11_2011(764, "unreachable");
            break;
        }

        bytes_remaining -= bytes_consumed;
        src += bytes_consumed;
    }

    if (dst)
    {
        assert_tag_debug_untracked_jul_11_2011(773, unpacked_size<=maximum_destination_pixel_count);
        assert_tag_debug_untracked_jul_11_2011(774, unpacked_size == (dst - destination_pixels));
    }

    return unpacked_size;
}

bool font_header_validate(s_font_header const * header)
{
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(785, header);

    valid &= header->version == static_cast<long>(k_font_header_version);
    if (!valid)
    {
        generate_event(
            _event_error,
            "fonts: header version mismatch 0x%08X != 0x%08X, maybe you need to get new fonts?",
            header->version,
            k_font_header_version);
    }

    valid &= header->ascending_height >= 0 && header->ascending_height <= k_font_max_line_metric;
    valid &= header->descending_height >= 0 && header->descending_height <= k_font_max_line_metric;
    valid &= header->leading_height >= 0 && header->leading_height <= k_font_max_line_metric;
    valid &= header->leading_width >= 0 && header->leading_width <= k_font_max_leading_width;
    valid &= (header->ascending_height + header->descending_height) > 0;
    valid &= header->kerning_pairs_offset >= sizeof(s_font_header);
    valid &= header->kerning_pair_count >= 0 && header->kerning_pair_count <= k_font_max_kerning_pair_count;

    {
        long character_index;
        long previous_kerning_pair_index = 0;
        for (character_index = 0; character_index <= 255; character_index++)
        {
            long kerning_pair_index = header->character_first_kerning_pair_index[character_index];
            valid &= kerning_pair_index >= 0 && kerning_pair_index <= header->kerning_pair_count;
            valid &= kerning_pair_index >= previous_kerning_pair_index;
            previous_kerning_pair_index = kerning_pair_index;
        }
    }

    valid &= static_cast<unsigned long>(header->location_table_offset) >= header->kerning_pairs_offset + header->kerning_pair_count * sizeof(s_kerning_pair);
    valid &= header->location_table_count >= 0 && header->location_table_count <= k_font_max_location_table_count;
    valid &= header->character_count > 0 && header->character_count <= k_font_max_location_table_count && header->character_count <= header->location_table_count;

    if (valid && header->no_such_character_data_location != static_cast<unsigned long>(NONE))
    {
        long page_count = (header->no_such_character_data_location & 0xFFE00000UL) >> k_font_location_page_index_bits;
        long page_index = header->no_such_character_data_location & ((1UL << k_font_location_page_index_bits) - 1);
        valid &= page_count > 0 && page_count <= k_font_character_maximum_pages;
        valid &= page_index >= 0 && (page_index + page_count) <= (header->character_data_size_bytes / k_font_character_page_size);
    }

    valid &= header->maximum_packed_pixel_size_bytes > 0 && header->maximum_packed_pixel_size_bytes <= k_font_max_packed_pixel_size_bytes;
    valid &= header->maximum_unpacked_pixel_size_bytes > 0 && static_cast<unsigned long>(header->maximum_unpacked_pixel_size_bytes) <= k_font_max_unpacked_pixel_size_bytes;
    valid &= header->total_packed_pixel_size_bytes > 0 && header->total_packed_pixel_size_bytes <= k_font_max_total_packed_pixel_size_bytes;

    return valid;
}

bool font_character_validate(s_font_character const * character)
{
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(844, character);

    valid &= (reinterpret_cast<s_font_character_metrics const *>(character)->character_width >= 0 ? reinterpret_cast<s_font_character_metrics const *>(character)->character_width : -reinterpret_cast<s_font_character_metrics const *>(character)->character_width) <= k_font_max_character_width;
    valid &= reinterpret_cast<s_font_character_metrics const *>(character)->packed_size > 0 && reinterpret_cast<s_font_character_metrics const *>(character)->packed_size <= k_font_max_packed_pixel_size_bytes;
    valid &= reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_height > 0 && reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_height <= k_font_max_bitmap_height;
    valid &= reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_width > 0 && reinterpret_cast<s_font_character_metrics const *>(character)->bitmap_width <= k_font_max_bitmap_width;
    valid &= (reinterpret_cast<s_font_character_metrics const *>(character)->initial_offset >= 0 ? reinterpret_cast<s_font_character_metrics const *>(character)->initial_offset : -reinterpret_cast<s_font_character_metrics const *>(character)->initial_offset) < k_font_max_character_width;
    valid &= (reinterpret_cast<s_font_character_metrics const *>(character)->character_baseline >= 0 ? reinterpret_cast<s_font_character_metrics const *>(character)->character_baseline : -reinterpret_cast<s_font_character_metrics const *>(character)->character_baseline) < k_font_max_bitmap_width;

    return valid;
}

bool font_package_file_header_validate(s_font_package_file_header const * package_header)
{
    bool valid = true;
    long font_index;
    assert_tag_debug_untracked_jul_11_2011(862, package_header);

    valid &= package_header->version == static_cast<long>(k_font_package_file_header_version);
    if (!valid)
    {
        generate_event(
            _event_error,
            "fonts: package header version mismatch 0x%08X != 0x%08X, maybe you need to get new fonts?",
            package_header->version,
            k_font_package_file_header_version);
    }

    valid &= package_header->font_count > 1 && package_header->font_count <= k_font_package_maximum_fonts;
    valid &= package_header->header_data_offset >= sizeof(s_font_package_file_header);
    valid &= package_header->header_data_offset + package_header->header_data_size <= package_header->package_table_offset;
    valid &= package_header->package_table_count > 0 && package_header->package_table_count <= k_font_max_package_table_count;
    valid &= package_header->package_table_offset >= package_header->header_data_offset + package_header->header_data_size;

    for (font_index = 0; valid && font_index < package_header->font_count; font_index++)
    {
        s_font_package_header_entry const * font_entry = &reinterpret_cast<s_font_package_header_entry const *>(package_header->fonts)[font_index];
        valid &= font_entry->header_size >= sizeof(s_font_header);
        valid &= font_entry->header_offset >= package_header->header_data_offset &&
            font_entry->header_offset + font_entry->header_size <= package_header->header_data_offset + package_header->header_data_size;
        valid &= font_entry->first_package_index >= 0 &&
            font_entry->first_package_index + font_entry->package_count <= package_header->package_table_count;

        for (long other_font_index = 0; other_font_index < font_index; other_font_index++)
        {
            s_font_package_header_entry const * other_font_entry = &reinterpret_cast<s_font_package_header_entry const *>(package_header->fonts)[other_font_index];
            valid &= other_font_entry->header_offset + other_font_entry->header_size <= font_entry->header_offset;
            valid &= other_font_entry->first_package_index + other_font_entry->package_count - 1 <= font_entry->first_package_index;
        }
    }

    for (font_index = 0; font_index < NUMBEROF(package_header->font_mapping); font_index++)
    {
        valid &= package_header->font_mapping[font_index] == NONE ||
            (package_header->font_mapping[font_index] >= 0 && package_header->font_mapping[font_index] < package_header->font_count);
    }

    return valid;
}

bool font_package_header_validate(s_font_package const * package)
{
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(915, package);

    valid &= package->table_count > 0;
    valid &= package->table_offset >= sizeof(s_font_package) &&
        package->table_offset + package->table_count * sizeof(s_font_package_character) <= k_font_package_size;
    valid &= package->data_size > 0;
    valid &= package->data_offset >= sizeof(s_font_package) &&
        package->data_offset + package->data_size <= k_font_package_size;
    valid &= static_cast<unsigned long>(package->data_offset) >= package->table_offset + package->table_count * sizeof(s_font_package_character);

    return valid;
}

bool font_package_character_validate(s_font_package const * package, s_font_package_character const * package_character)
{
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(935, package_character);

    long font_index = (package_character->character_code >> 16) & 0xFFFF;
    long character_code = package_character->character_code & 0xFFFF;

    valid &= font_index >= 0 && font_index < k_font_package_maximum_fonts;
    valid &= character_code >= 0 && character_code < 65536;
    valid &= package_character->offset >= package->data_offset &&
        package_character->offset + sizeof(s_font_character) <= static_cast<unsigned long>(package->data_offset + package->data_size);

    return valid;
}

unsigned char encode_pixel(unsigned short pixel)
{
    unsigned char quantized_pixel = static_cast<unsigned char>((pixel >> k_font_pixel_shift) & k_font_quantized_pixel_max);
    return quantized_pixel;
}

unsigned short decode_pixel(unsigned short color, unsigned char quantized_pixel)
{
    long quantized = quantized_pixel;
    unsigned short result = static_cast<unsigned short>((quantized << k_font_pixel_shift) | ((quantized & 1) << k_font_color_extension_shift) | color);
    assert_tag_debug_untracked_jul_11_2011(963, quantized_pixel <= 0x7);
    return result;
}

long get_run_length(unsigned short current_color, unsigned short const * src, long maximum_length, bool restrict_to_extremes)
{
    unsigned char first_pixel;
    long run_length = 0;
    first_pixel = encode_pixel(src[0]);

    if (!restrict_to_extremes || first_pixel == 0 || first_pixel == k_font_quantized_pixel_max)
    {
        while (first_pixel == encode_pixel(src[run_length]) && (src[run_length] & k_font_color_mask) == current_color)
        {
            run_length++;
            if (run_length == maximum_length)
            {
                break;
            }
        }
    }

    return run_length;
}
