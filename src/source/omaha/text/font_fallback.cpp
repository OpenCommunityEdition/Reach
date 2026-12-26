/* ---------- headers */

#include "omaha\text\font_fallback.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\text\font_group.h"
#include "omaha\text\unicode.h"

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\text\\font_fallback.cpp"

/* ---------- constants */

/* ---------- definitions */

typedef unsigned long dword;

/* ---------- prototypes */

/* ---------- globals */

s_font_header const * g_fallback_font_header = 0;

/* ---------- public code */

void fallback_font_initialize(void)
{
    if (!g_fallback_font_header)
    {
        s_font_header * header = reinterpret_cast<s_font_header *>(k_fallback_font_data);
        assert_tag_debug_untracked_jul_11_2011(601, sizeof(k_fallback_font_data)>=sizeof(s_font_header));
        font_header_byteswap(header);

        if (header->kerning_pair_count > 0)
        {
            s_kerning_pair * kerning_pairs = static_cast<s_kerning_pair *>(offset_pointer(k_fallback_font_data, header->kerning_pairs_offset));
            assert_tag_debug_untracked_jul_11_2011(608, header->kerning_pairs_offset>=sizeof(s_font_header) && header->kerning_pairs_offset+header->kerning_pair_count*sizeof(s_kerning_pair)<=NUMBEROF(k_fallback_font_data));
            font_kerning_pairs_byteswap(kerning_pairs, header->kerning_pair_count);
        }

        assert_tag_debug_untracked_jul_11_2011(613, font_header_validate(header));

        {
            long utf_character;
            dword * location_table = reinterpret_cast<dword *>(k_fallback_font_data + header->location_table_offset);

            assert_tag_debug_untracked_jul_11_2011(620, header->location_table_offset>=0 && header->location_table_offset+header->location_table_count*sizeof(dword)<=sizeof(k_fallback_font_data));

            for (utf_character = 0; utf_character < header->location_table_count; utf_character++)
            {
                dword location =
                    (location_table[utf_character] >> 24) |
                    ((location_table[utf_character] >> 8) & 0x0000FF00) |
                    ((location_table[utf_character] << 8) & 0x00FF0000) |
                    (location_table[utf_character] << 24);
                location_table[utf_character] = location;

                if (location != NONE)
                {
                    long page_count = (location & (((1 << k_font_location_page_count_bits) - 1) << k_font_location_page_index_bits)) >> k_font_location_page_index_bits;
                    long page_index = location & ((1 << k_font_location_page_index_bits) - 1);
                    long character_offset = header->character_data_offset + page_index * k_font_character_page_size;
                    s_font_character * character;

                    assert_tag_debug_untracked_jul_11_2011(637, page_count>0 && page_count<=k_font_character_maximum_pages);
                    assert_tag_debug_untracked_jul_11_2011(638, page_index>=0 && page_index+page_count<=header->character_data_size_bytes/k_font_character_page_size);
                    assert_tag_debug_untracked_jul_11_2011(640, character_offset>=0 && character_offset+sizeof(s_font_character)<=sizeof(k_fallback_font_data));

                    character = reinterpret_cast<s_font_character *>(k_fallback_font_data + character_offset);
                    font_character_byteswap(character);
                    assert_tag_debug_untracked_jul_11_2011(645, font_character_validate(character));
                    assert_tag_debug_untracked_jul_11_2011(648, character->packed_size>0 && character->packed_size+sizeof(s_font_character)<=page_count*k_font_character_page_size);
                }
            }
        }

        g_fallback_font_header = header;
    }
}

s_font_header const * fallback_font_get_header(void)
{
    if (!g_fallback_font_header)
    {
        fallback_font_initialize();
    }

    return g_fallback_font_header;
}

bool fallback_font_get_character(e_utf32 utf_character, s_font_character const ** out_character, void const ** out_pixel_data)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(677, g_fallback_font_header);
    assert_tag_debug_untracked_jul_11_2011(678, g_fallback_font_header->location_table_offset+g_fallback_font_header->location_table_count*sizeof(dword)<=sizeof(k_fallback_font_data));

    if (utf_character >= 0 && utf_character < g_fallback_font_header->location_table_count)
    {
        dword const * location_table = reinterpret_cast<dword const *>(k_fallback_font_data + g_fallback_font_header->location_table_offset);
        dword location = location_table[utf_character];

        if (location != NONE)
        {
            long page_count = (location & (((1 << k_font_location_page_count_bits) - 1) << k_font_location_page_index_bits)) >> k_font_location_page_index_bits;
            long page_index = location & ((1 << k_font_location_page_index_bits) - 1);
            long character_offset = g_fallback_font_header->character_data_offset + page_index * k_font_character_page_size;
            s_font_character const * character = reinterpret_cast<s_font_character const *>(k_fallback_font_data + character_offset);

            assert_tag_debug_untracked_jul_11_2011(693, page_count>0 && page_count<=k_font_character_maximum_pages);
            assert_tag_debug_untracked_jul_11_2011(694, page_index>=0 && page_index+page_count<=g_fallback_font_header->character_data_size_bytes/k_font_character_page_size);
            assert_tag_debug_untracked_jul_11_2011(696, character_offset>=0 && character_offset+sizeof(s_font_character)<=sizeof(k_fallback_font_data));
            assert_tag_debug_untracked_jul_11_2011(697, font_character_validate(character));
            assert_tag_debug_untracked_jul_11_2011(698, character->packed_size>0 && character->packed_size+sizeof(s_font_character)<=page_count*k_font_character_page_size);

            *out_character = character;
            *out_pixel_data = offset_pointer(character, sizeof(s_font_character));
            result = true;
        }
    }

    return result;
}

/* ---------- private code */
