#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_item_mini_metadata.cpp"

/* ---------- headers */

#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\memory\ascii_encoder.h"
#include "omaha\memory\bitstream.h"
#include "omaha\saved_games\content\content_container_names.h"

/* ---------- constants */

#ifndef strnlen
#define strnlen csstrnlen
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_ascii_encoder_character_range const k_container_name_character_ranges[] =
{
    { 'a', 'z' },
    { '0', '9' },
    { '_', '_' },
    { '~', '~' },
};

static s_ascii_encoder_dictionary const k_container_name_dictionary =
{
    k_container_name_character_ranges,
    NUMBEROF(k_container_name_character_ranges)
};

char const * content_item_type_prefixes[k_content_item_type_count] =
{
    "d",
    "s",
    "t",
    "f",
    "c",
    "m",
    "g",
    "p",
};

/* ---------- public code */

void s_content_item_mini_metadata_input::initialize_to_defaults(void)
{
    memset(this, 0, sizeof(*this));
    type = k_content_item_type_none;
    activity = k_gui_game_mode_none;
    game_engine_type = _game_engine_type_none;
    map_id = NONE;
    megalo_category_index = NONE;
    game_engine_icon_index = NONE;
    bound_to_profile = true;
}

void s_content_item_mini_metadata::initialize_to_defaults(void)
{
    memset(this, 0, sizeof(*this));
    s_content_item_mini_metadata_input::initialize_to_defaults();
    timestamp = 0;
    session_salt = 0;
}

void content_item_build_mini_metadata_from_metadata(s_content_item_mini_metadata * out_mini_metadata, s_content_item_metadata const * metadata)
{
    out_mini_metadata->initialize_to_defaults();
    out_mini_metadata->type = metadata->general.type;
    out_mini_metadata->timestamp = metadata->modification_history.timestamp & ((1ULL << k_content_item_mini_metadata_timestamp_bits) - 1);
    assert_tag_debug_untracked_jul_11_2011(104, out_mini_metadata->timestamp == metadata->modification_history.timestamp);
    out_mini_metadata->activity = metadata->general.gui_game_mode;
    out_mini_metadata->game_engine_type = metadata->general.game_engine_type;
    out_mini_metadata->map_id = metadata->general.map_id;
    out_mini_metadata->megalo_category_index = metadata->general.megalo_category_index;
    assert_tag_debug_untracked_jul_11_2011(114, IN_RANGE_INCLUSIVE( out_mini_metadata->megalo_category_index, NONE, (1<<k_content_item_mini_metadata_megalo_category_index_valid_bits) - 1));

    if (metadata->general.type == _content_item_type_game_variant)
    {
        out_mini_metadata->game_engine_icon_index = metadata->game_variant.icon_index;
    }
    else
    {
        out_mini_metadata->game_engine_icon_index = NONE;
    }
    assert_tag_debug_untracked_jul_11_2011(129, IN_RANGE_INCLUSIVE( out_mini_metadata->game_engine_icon_index, NONE, (1<<k_content_item_mini_metadata_game_engine_icon_index_valid_bits) - 1));

    unsigned long author_gamertag_length = csstrnlen(metadata->modification_history.author_name, sizeof(metadata->modification_history.author_name));
    out_mini_metadata->author_gamertag_truncated = author_gamertag_length > k_content_item_mini_metadata_author_gamertag_length;
    out_mini_metadata->author_gamertag.set_bounded(
        metadata->modification_history.author_name,
        out_mini_metadata->author_gamertag_truncated ? k_content_item_mini_metadata_author_gamertag_length - 1 : author_gamertag_length);
    if (out_mini_metadata->author_gamertag_truncated)
    {
        out_mini_metadata->author_gamertag.append("...");
        out_mini_metadata->author_gamertag.null_terminate();
    }
}

void content_item_build_metadata_from_mini_metadata(s_content_item_metadata * out_metadata, s_content_item_mini_metadata const * mini_metadata)
{
    content_item_metadata_set_defaults(out_metadata);
    out_metadata->general.type = mini_metadata->type;
    if (mini_metadata->type != _content_item_type_dlc)
    {
        out_metadata->modification_history.timestamp = mini_metadata->timestamp;
        out_metadata->general.gui_game_mode = mini_metadata->activity;
        out_metadata->general.game_engine_type = mini_metadata->game_engine_type;
        out_metadata->general.map_id = mini_metadata->map_id;
        out_metadata->general.megalo_category_index = mini_metadata->megalo_category_index;
        if (mini_metadata->type == _content_item_type_game_variant)
        {
            out_metadata->game_variant.icon_index = mini_metadata->game_engine_icon_index;
        }
        csstrnzcpy(
            out_metadata->modification_history.author_name,
            mini_metadata->author_gamertag.get_string(),
            sizeof(out_metadata->modification_history.author_name));
    }
}

bool content_item_build_mini_metadata_from_container_name(s_content_item_mini_metadata * out_mini_metadata, c_static_string<43> const * container_name)
{
    bool success = true;

    out_mini_metadata->initialize_to_defaults();

    if (success)
    {
        c_static_string<43> type_prefix;
        bool prefix_found = false;

        content_extract_type_prefix_from_container_name(&type_prefix, container_name);
        for (e_content_item_type type = _content_item_type_dlc; type < k_content_item_type_count; type++)
        {
            if (type_prefix.is_equal(content_item_type_prefixes[type]))
            {
                out_mini_metadata->type = type;
                prefix_found = true;
                break;
            }
        }

        if (!prefix_found)
        {
            success = false;
        }
    }

    if (success)
    {
        unsigned char packet_buffer[k_content_item_mini_metadata_maximum_encoded_size];
        c_bitstream packet(packet_buffer, sizeof(packet_buffer));
        s_static_string<42> encoded_portion;

        content_extract_encoded_portion_from_container_name(&encoded_portion, container_name);
        success = ascii_encoder_string_is_valid(encoded_portion.get_string(), encoded_portion.max_length(), &k_container_name_dictionary) &&
            decode_byte_array_from_ascii_string(packet_buffer, sizeof(packet_buffer), NULL, encoded_portion.get_string(), encoded_portion.max_length(), &k_container_name_dictionary);
        if (success)
        {
            packet.begin_reading();
            mini_metadata_decode(&packet, out_mini_metadata);
            packet.finish_reading();
        }
        else
        {
            generate_event(_event_error, "content:mini_metadata: Failed to extract encoded mini metadata from filename \"%s\".", container_name->get_string());
        }
    }

    if (!success)
    {
        generate_event(_event_error, "content:mini_metadata: content_item_build_mini_metadata_from_container_name failed on filename \"%s\".", container_name->get_string());
    }

    return success;
}

bool content_item_build_mini_metadata_from_raw_container_name(s_content_item_mini_metadata * out_mini_metadata, char const * const raw_container_name)
{
    bool success = false;
    c_static_string<43> container_name;

    content_build_container_name_from_raw_container_name(&container_name, raw_container_name);
    success = content_item_build_mini_metadata_from_container_name(out_mini_metadata, &container_name);
    if (!success)
    {
        generate_event(_event_error, "content:overlapped_tasks: Failed to decode metadata from container_name \"%s\", ignoring this item.", container_name.get_string());
    }

    return success;
}

void content_item_build_container_name_from_mini_metadata(c_static_string<43> * out_container_name, s_content_item_mini_metadata const * mini_metadata)
{
    c_static_string<43> container_type_prefix;
    s_static_string<42> encoded_portion;

    assert_tag_debug_untracked_jul_11_2011(281, mini_metadata->type != _content_item_type_dlc);

    encoded_portion.clear();

    assert_tag_debug_untracked_jul_11_2011(287, VALID_INDEX(mini_metadata->type, NUMBEROF(content_item_type_prefixes)));
    container_type_prefix.set(content_item_type_prefixes[mini_metadata->type]);

    {
        bool encoded = false;
        unsigned char packet_bytes[k_content_item_mini_metadata_maximum_encoded_size];
        c_bitstream encoded_packet(packet_bytes, sizeof(packet_bytes));

        encoded_packet.begin_writing(1);
        mini_metadata_encode(&encoded_packet, mini_metadata);
        encoded_packet.finish_writing(NULL);

        long characters_available = encoded_portion.max_length() - 1;
        long required_characters = calculate_required_string_length_for_byte_array(encoded_packet.get_space_used_in_bytes(), &k_container_name_dictionary);
        assert_tag_debug_untracked_jul_11_2011(310, characters_available>=required_characters);

        encoded = encode_byte_array_to_ascii_string(packet_bytes, encoded_packet.get_space_used_in_bytes(), encoded_portion.get_buffer(), encoded_portion.max_length(), &k_container_name_dictionary);
        if (encoded)
        {
            assert_tag_debug_untracked_jul_11_2011(324, strnlen(encoded_portion.get_string(), encoded_portion.max_length()) < encoded_portion.max_length());
        }
        else
        {
            generate_event(_event_error, "content:mini_metadata: Failed to encode mini metadata into filename.");
        }
    }

    content_build_container_name_from_type_prefix_and_encoded_portion(out_container_name, &container_type_prefix, &encoded_portion);
}

void mini_metadata_encode(c_bitstream * packet, s_content_item_mini_metadata const * const mini_metadata)
{
    packet->write_qword("timestamp", mini_metadata->timestamp, k_content_item_mini_metadata_timestamp_bits);
    packet->write_integer("session_salt", mini_metadata->session_salt, k_content_item_mini_metadata_session_salt_bits);
    packet->write_enum("activity", mini_metadata->activity);
    packet->write_integer("game_engine_type", mini_metadata->game_engine_type, k_content_item_mini_metadata_game_engine_type_bits);
    packet->write_integer("map_id", mini_metadata->map_id, k_content_item_mini_metadata_map_id_bits);
    packet->write_integer("megalo_category_index", mini_metadata->megalo_category_index + 1, k_content_item_mini_metadata_megalo_category_index_valid_bits);
    packet->write_integer("game_engine_icon_index", mini_metadata->game_engine_icon_index + 1, k_content_item_mini_metadata_game_engine_icon_index_valid_bits);
    packet->write_bool("bound_to_profile", mini_metadata->bound_to_profile);
    packet->write_bool("author_gamertag_truncated", mini_metadata->author_gamertag_truncated);
    packet->write_raw_data("author_gamertag", static_cast<char const *>(mini_metadata->author_gamertag), k_content_item_mini_metadata_author_gamertag_bits);
}

void mini_metadata_decode(c_bitstream * packet, s_content_item_mini_metadata * const mini_metadata)
{
    mini_metadata->timestamp = packet->read_qword("timestamp", k_content_item_mini_metadata_timestamp_bits);
    mini_metadata->session_salt = static_cast<unsigned char>(packet->read_integer("session_salt", k_content_item_mini_metadata_session_salt_bits));
    packet->read_enum("activity", &mini_metadata->activity);
    mini_metadata->game_engine_type = static_cast<e_game_engine_type>(packet->read_integer("game_engine_type", k_content_item_mini_metadata_game_engine_type_bits));
    mini_metadata->map_id = packet->read_integer("map_id", k_content_item_mini_metadata_map_id_bits);
    mini_metadata->megalo_category_index = static_cast<char>(packet->read_integer("megalo_category_index", k_content_item_mini_metadata_megalo_category_index_valid_bits) - 1);
    mini_metadata->game_engine_icon_index = static_cast<char>(packet->read_integer("game_engine_icon_index", k_content_item_mini_metadata_game_engine_icon_index_valid_bits) - 1);
    mini_metadata->bound_to_profile = packet->read_bool("bound_to_profile");
    mini_metadata->author_gamertag_truncated = packet->read_bool("author_gamertag_truncated");
    packet->read_raw_data("author_gamertag", mini_metadata->author_gamertag.get_buffer(), k_content_item_mini_metadata_author_gamertag_bits);
    if (mini_metadata->author_gamertag_truncated)
    {
        mini_metadata->author_gamertag.set_length(k_content_item_mini_metadata_author_gamertag_length - 1);
        mini_metadata->author_gamertag.append("...");
    }
    mini_metadata->author_gamertag.null_terminate();
}

/* ---------- private code */

/* ---------- reverse engineering */
