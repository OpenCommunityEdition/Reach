#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_variant.cpp"

/* ---------- headers */

#include "omaha\game\game_variant.h"

#include "blamlib\game_engine_campaign_traits.h"
#include "blamlib\game_engine_survival_traits.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cache\security_functions.h"
#include "omaha\game\game_engine_sandbox_traits.h"
#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_engine_traits_metadata.h"
#include "omaha\game\game_engine_variant.h"
#include "omaha\game\megalogamengine\megalogamengine_traits.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\scenario\scenario_map_variant_blf.h"
#include "omaha\scenario\scenario_map_variant_utilities.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\text\unicode.h"

#include <new>
#include <string.h>

/* ---------- constants */

enum
{
    k_vtable_pointer_size = sizeof(void *),
    k_game_variant_engine_index_bit_count = 4,
    k_game_variant_text_length = 128,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_game_variant::c_game_variant(void) :
    m_game_engine_index(_game_engine_type_none)
{
    memset(m_variant_storage, 0, sizeof(m_variant_storage));
    memset(m_variant_storage, 0, sizeof(m_variant_storage));
}

void c_game_variant::get_storage(c_game_engine_base_variant const ** out_variant, unsigned int * out_variant_size) const
{
#line 55
    assert_tag_debug_untracked_jul_11_2011(55, out_variant);
#line 56
    assert_tag_debug_untracked_jul_11_2011(56, out_variant_size);

    *out_variant = get_active_variant();
    *out_variant_size = get_variant_size_for_game_engine_index(m_game_engine_index);
}

void c_game_variant::get_storage(c_game_engine_base_variant ** out_variant, unsigned int * out_variant_size)
{
#line 66
    assert_tag_debug_untracked_jul_11_2011(66, out_variant);
#line 67
    assert_tag_debug_untracked_jul_11_2011(67, out_variant_size);

    *out_variant = get_active_variant_writeable();
    *out_variant_size = get_variant_size_for_game_engine_index(m_game_engine_index);
}

unsigned __int64 c_game_variant::get_unique_id(void) const
{
    return get_active_variant()->get_metadata()->general.uid;
}

void c_game_variant::encode(c_bitstream * packet) const
{
#line 83
    assert_tag_debug_untracked_jul_11_2011(83, packet);

    packet->write_integer("variant-game-engine-index", get_game_engine_index(), k_game_variant_engine_index_bit_count);
    if (get_game_engine_index() != _game_engine_type_none)
    {
        get_active_variant()->encode(packet);
    }
}

bool c_game_variant::decode(c_bitstream * packet)
{
    bool success = false;

#line 100
    assert_tag_debug_untracked_jul_11_2011(100, packet);

    set_game_engine_index(static_cast<e_game_engine_type>(packet->read_integer("variant-game-engine-index", k_game_variant_engine_index_bit_count)));
    if (get_game_engine_index() != _game_engine_type_none)
    {
        get_active_variant_writeable()->decode(packet);
        success = true;
    }

    return success;
}

bool c_game_variant::lossy_compare(c_game_variant * other)
{
    return get_active_variant_writeable()->lossy_compare(other->get_active_variant_writeable());
}

void c_game_variant::copy_from_unsafe(c_game_variant const * other)
{
#line 125
    assert_tag_debug_untracked_jul_11_2011(125, other!=NULL);

    recreate_variant_vtable_for_game_engine_index(other->m_game_engine_index);

    long structure_size = get_variant_size_for_game_engine_index(other->m_game_engine_index);
#line 130
    assert_tag_debug_untracked_jul_11_2011(130, structure_size>k_vtable_pointer_size);

    memcpy(m_variant_storage + k_vtable_pointer_size, other->m_variant_storage + k_vtable_pointer_size, structure_size - k_vtable_pointer_size);
    if (structure_size < sizeof(m_variant_storage))
    {
        memset(m_variant_storage + structure_size, 0, sizeof(m_variant_storage) - structure_size);
    }
}

void c_game_variant::copy_from_and_validate(c_game_variant const * other)
{
    bool built_in = false;

#line 147
    assert_tag_debug_untracked_jul_11_2011(147, other!=NULL);

    if (IN_RANGE_INCLUSIVE(other->m_game_engine_index, _game_engine_type_none + 1, k_game_engine_type_count - 1))
    {
        copy_from_unsafe(other);
    }
    else
    {
        set_game_engine_index(_game_engine_type_none);
    }

    built_in = get_active_variant()->get_built_in();

    switch (get_game_engine_index())
    {
    case _game_engine_type_none:
        get_active_variant_writeable()->validate();
        break;
    case _game_engine_type_sandbox:
        get_sandbox_variant_writeable()->validate();
        break;
    case _game_engine_type_megalogamengine:
        get_active_variant_writeable()->validate();
        break;
    case _game_engine_type_campaign:
        get_active_variant_writeable()->validate();
        break;
    case _game_engine_type_survival:
        get_active_variant_writeable()->validate();
        break;
    default:
#line 169
        halt_tag_debug_untracked_jul_11_2011(169, "unreachable");
        break;
    }

    get_active_variant_writeable()->set_built_in(built_in);
}

bool c_game_variant::is_equal_to(c_game_variant const * other) const
{
#line 180
    assert_tag_debug_untracked_jul_11_2011(180, other!=NULL);

    bool equal = true;

    equal &= m_game_engine_index == other->get_game_engine_index();
    if (equal)
    {
        long structure_size = get_variant_size_for_game_engine_index(m_game_engine_index);
#line 189
        assert_tag_debug_untracked_jul_11_2011(189, structure_size>k_vtable_pointer_size);

        equal &= memcmp(m_variant_storage + k_vtable_pointer_size, other->m_variant_storage + k_vtable_pointer_size, structure_size - k_vtable_pointer_size) == 0;
    }

    return equal;
}

void c_game_variant::recreate_variant_vtable_for_game_engine_index(e_game_engine_type game_engine_index)
{
    if (VALID_INDEX(game_engine_index, k_game_engine_type_count))
    {
        m_game_engine_index = game_engine_index;
    }
    else
    {
        generate_event(_event_warning, "invalid game engine type #%ld, game options given c_game_engine_base_variant vtable in recreate vtable!", game_engine_index);
        m_game_engine_index = _game_engine_type_none;
    }

    switch (m_game_engine_index)
    {
    case _game_engine_type_none:
        new (m_variant_storage) c_game_engine_base_variant();
        break;
    case _game_engine_type_sandbox:
        new (m_variant_storage) c_game_engine_sandbox_variant();
        break;
    case _game_engine_type_megalogamengine:
        new (m_variant_storage) c_game_engine_custom_variant();
        break;
    case _game_engine_type_campaign:
        new (m_variant_storage) c_game_engine_campaign_variant();
        break;
    case _game_engine_type_survival:
        new (m_variant_storage) c_game_engine_survival_variant();
        break;
    default:
#line 229
        halt_tag_debug_untracked_jul_11_2011(229, "unreachable");
        break;
    }
}

long c_game_variant::get_variant_size_for_game_engine_index(e_game_engine_type game_engine_index) const
{
    long size;

    if (!VALID_INDEX(game_engine_index, k_game_engine_type_count))
    {
        generate_event(_event_warning, "invalid game engine type #%ld requested variant size", game_engine_index);
        game_engine_index = _game_engine_type_none;
    }

    switch (m_game_engine_index)
    {
    case _game_engine_type_none:
        size = sizeof(c_game_engine_base_variant);
        break;
    case _game_engine_type_sandbox:
        size = sizeof(c_game_engine_sandbox_variant);
        break;
    case _game_engine_type_megalogamengine:
        size = sizeof(c_game_engine_custom_variant);
        break;
    case _game_engine_type_campaign:
        size = sizeof(c_game_engine_campaign_variant);
        break;
    case _game_engine_type_survival:
        size = sizeof(c_game_engine_survival_variant);
        break;
    default:
#line 266
        halt_tag_debug_untracked_jul_11_2011(266, "unreachable");
        break;
    }

#line 269
    assert_tag_debug_untracked_jul_11_2011(269, size<=sizeof(m_variant_storage));

    return size;
}

void c_game_variant::set_game_engine_index(e_game_engine_type game_engine_index)
{
    memset(m_variant_storage, 0, sizeof(m_variant_storage));
    recreate_variant_vtable_for_game_engine_index(game_engine_index);
    get_active_variant_writeable()->initialize();
}

bool c_game_variant::get_rules_are_symmetric(void) const
{
    return get_active_variant()->get_rules_are_symmetric();
}

bool c_game_variant::get_integer_game_engine_setting(e_game_variant_parameter parameter, long * out_value) const
{
    return get_game_engine_setting(parameter, _integer_value, out_value);
}

bool c_game_variant::get_string_id_game_engine_setting(e_game_variant_parameter parameter, long * out_value) const
{
    return get_game_engine_setting(parameter, _string_id_value, out_value);
}

bool c_game_variant::set_integer_game_engine_setting(e_game_variant_parameter parameter, long value)
{
    return set_game_engine_setting(parameter, _integer_value, value);
}

bool c_game_variant::set_string_id_game_engine_setting(e_game_variant_parameter parameter, long value)
{
    return set_game_engine_setting(parameter, _string_id_value, value);
}

c_game_engine_base_variant * c_game_variant::get_active_variant_writeable(void)
{
    c_game_engine_base_variant * variant = reinterpret_cast<c_game_engine_base_variant *>(m_variant_storage);

    variant->set_built_in(false);
    return variant;
}

bool s_blffile_game_variant::copy_to_and_validate(c_game_variant * out_variant, bool * out_variant_is_valid) const
{
    bool success = false;
    bool must_byte_swap;
    char const * buffer = reinterpret_cast<char const *>(this);
    long chunk_size = 0;

    if (network_blf_verify_start_of_file(buffer, sizeof(s_blffile_game_variant), &must_byte_swap, &chunk_size))
    {
        char const * chunk_data = NULL;
        bool eof_found = false;

        buffer += chunk_size;
        while (network_blf_read_for_known_chunk(
            buffer,
            sizeof(s_blffile_game_variant) - (buffer - reinterpret_cast<char const *>(this)),
            must_byte_swap,
            s_blf_chunk_game_variant::k_chunk_type,
            s_blf_chunk_game_variant::k_version_major,
            &chunk_size,
            &chunk_data,
            NULL,
            NULL,
            &eof_found) && !eof_found)
        {
            if (must_byte_swap)
            {
                generate_event(_event_critical, "game_variant: doesn't support byte swapping BLF files");
            }
            else if (chunk_data != NULL)
            {
                bool variant_is_valid = false;
                s_blf_chunk_game_variant const * variant_chunk = reinterpret_cast<s_blf_chunk_game_variant const *>(chunk_data - sizeof(s_blf_header));

                variant_is_valid = variant_chunk->decode_to(out_variant);
                if (variant_is_valid)
                {
                    variant_is_valid = game_engine_variant_validate(out_variant);
                }

                if (out_variant_is_valid != NULL)
                {
                    *out_variant_is_valid = variant_is_valid;
                }

                success = true;
                break;
            }

            buffer += chunk_size;
        }
    }

    return success;
}

void s_blf_chunk_game_variant::encode_from(c_game_variant const * variant)
{
    encoded_size = 0;
    memset(encoded_variant, 0, sizeof(*encoded_variant));

    c_bitstream bitstream(encoded_variant, sizeof(encoded_variant));

    bitstream.begin_writing(1);
    variant->encode(&bitstream);
    bitstream.finish_writing(NULL);
    encoded_size = bitstream.get_space_used_in_bytes();

    unsigned char working_memory[0x58];
    bool hash_started = security_incremental_hash_begin(working_memory, sizeof(working_memory), true, NULL, 0);
    if (hash_started)
    {
        security_incremental_hash_update(working_memory, sizeof(working_memory), &encoded_size, sizeof(encoded_size));
        security_incremental_hash_update(working_memory, sizeof(working_memory), encoded_variant, encoded_size);
        security_incremental_hash_finish(working_memory, sizeof(working_memory), &hash);
    }
    else
    {
        memset(&hash, 0, sizeof(hash));
    }
}

bool s_blf_chunk_game_variant::decode_to(c_game_variant * out_variant) const
{
    unsigned char working_memory[0x58];
    bool success = false;
    bool hash_started = security_incremental_hash_begin(working_memory, sizeof(working_memory), true, NULL, 0);

    if (hash_started && encoded_size <= sizeof(encoded_variant))
    {
        s_network_http_request_hash computed_hash;

        security_incremental_hash_update(working_memory, sizeof(working_memory), &encoded_size, sizeof(encoded_size));
        security_incremental_hash_update(working_memory, sizeof(working_memory), encoded_variant, encoded_size);
        security_incremental_hash_finish(working_memory, sizeof(working_memory), &computed_hash);

        bool hash_match = security_hash_compare(&hash, &computed_hash);
        if (!g_require_secure_variants && !hash_match)
        {
            generate_event(_event_error, "game_variant: game variant's signature doesn't match.  inspection_enabled: allowing map variant to be used anyway.");
            hash_match = true;
        }

        if (hash_match)
        {
            c_bitstream bitstream(const_cast<unsigned char *>(encoded_variant), sizeof(encoded_variant));

            bitstream.begin_reading();
            success = out_variant->decode(&bitstream);
            bitstream.finish_reading();
        }
    }

    return success;
}

unsigned __int64 game_variant_get_uid(c_game_variant const * game_variant)
{
#line 452
    assert_tag_debug_untracked_jul_11_2011(452, game_variant);

    c_game_engine_base_variant const * variant = NULL;
    unsigned int variant_size = 0;

    game_variant->get_storage(&variant, &variant_size);
    return game_engine_variant_get_uid(variant, variant_size);
}

void game_variant_initialize_built_in_metadata(c_game_variant * game_variant, unsigned __int64 timestamp)
{
#line 465
    assert_tag_debug_untracked_jul_11_2011(465, game_variant);

    e_game_engine_type game_engine_index = game_variant->get_game_engine_index();
    c_game_engine_base_variant * variant = NULL;
    unsigned int variant_size = 0;

    game_variant->get_storage(&variant, &variant_size);
    variant->set_built_in(true);
    game_engine_variant_initialize_built_in_metadata(variant, variant_size, game_engine_index, timestamp);
}

void game_variant_update_built_in_metadata(c_game_variant * game_variant)
{
#line 479
    assert_tag_debug_untracked_jul_11_2011(479, game_variant);

    c_game_engine_base_variant * variant = NULL;
    unsigned int variant_size = 0;

    game_variant->get_storage(&variant, &variant_size);
    variant->set_built_in(true);
    game_engine_variant_update_built_in_metadata(variant, variant_size);
}

void game_variant_update_built_in_localized_metadata(c_game_variant * game_variant)
{
#line 492
    assert_tag_debug_untracked_jul_11_2011(492, game_variant);

    if (game_variant->get_game_engine_index() == _game_engine_type_megalogamengine)
    {
        c_game_engine_custom_variant * custom_variant = game_variant->get_custom_variant_writeable();
        c_static_wchar_string<k_game_variant_text_length> name;
        c_static_wchar_string<k_game_variant_text_length> description;

        utf8_string_to_wchar_string(custom_variant->get_engine_name(), name.get_buffer(), k_game_variant_text_length, NULL);
        utf8_string_to_wchar_string(custom_variant->get_engine_description(), description.get_buffer(), k_game_variant_text_length, NULL);
        custom_variant->set_name(name.get_string());
        custom_variant->set_description(description.get_string());
        game_variant_update_built_in_metadata(game_variant);
    }
}

bool game_variant_change_custom_variant_type(c_game_variant const * in_game_variant, e_game_engine_type new_game_engine_type, c_game_variant * out_game_variant)
{
#line 515
    assert_tag_debug_untracked_jul_11_2011(515, in_game_variant);
#line 518
    assert_tag_debug_untracked_jul_11_2011(518, new_game_engine_type == _game_engine_type_megalogamengine || new_game_engine_type == _game_engine_type_sandbox);
#line 519
    assert_tag_debug_untracked_jul_11_2011(519, out_game_variant);

    e_game_engine_type old_game_engine_type = in_game_variant->get_game_engine_index();
#line 525
    assert_tag_debug_untracked_jul_11_2011(525, old_game_engine_type == _game_engine_type_megalogamengine || old_game_engine_type == _game_engine_type_sandbox);

    bool result = true;

    if (old_game_engine_type != new_game_engine_type || out_game_variant != in_game_variant)
    {
        unsigned char buffer[s_blf_chunk_game_variant::k_maximum_encoded_size];

        {
            c_bitstream packet(buffer, sizeof(buffer));
            c_game_engine_custom_variant const * custom_variant = in_game_variant->get_custom_variant();

            packet.begin_writing(1);
            custom_variant->c_game_engine_custom_variant::encode(&packet);
            packet.finish_writing(NULL);
        }

        out_game_variant->set_game_engine_index(new_game_engine_type);

        if (new_game_engine_type == _game_engine_type_sandbox)
        {
            c_bitstream packet(buffer, sizeof(buffer));
            c_game_engine_custom_variant decoded_variant;

            decoded_variant.initialize();
            packet.begin_reading();
            decoded_variant.decode(&packet);
            packet.finish_reading();
            decoded_variant.validate();
            result = !packet.error_occurred();

            c_game_engine_custom_variant * custom_variant = out_game_variant->get_custom_variant_writeable();
            custom_variant->copy_label_strings_from(&decoded_variant);
            custom_variant->validate();
        }
        else
        {
            c_bitstream packet(buffer, sizeof(buffer));
            c_game_engine_custom_variant * custom_variant = out_game_variant->get_custom_variant_writeable();

            custom_variant->initialize();
            packet.begin_reading();
            custom_variant->c_game_engine_custom_variant::decode(&packet);
            packet.finish_reading();
            custom_variant->validate();
            result = !packet.error_occurred();
        }
    }

    return result;
}

/* ---------- private code */
