/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_film.h"

#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void saved_film_encode_function(
    c_bitstream * packet,
    void const * update_message,
    long update_message_size)
{
    s_saved_film_description const * description = static_cast<s_saved_film_description const *>(update_message);

    packet->push_structure("saved-film", NONE, 0);
    saved_film_reference_encode(packet, &description->reference);
    packet->write_integer("film-category", description->category, k_saved_film_category_bits);
    packet->write_integer("campaign-id", description->campaign_id, 32);
    packet->write_integer("map-id", description->map_id, 32);
    packet->write_integer("difficulty", description->field_210, k_saved_film_campaign_difficulty_bits);
    packet->write_integer("length-seconds", description->field_214, 32);
    packet->write_integer("length-ticks", description->field_218, 32);
    packet->write_integer("start-tick", description->field_21C, 32);
    packet->write_integer("determinism-version", description->field_220, k_saved_film_determinism_version_bits);
    packet->pop_structure("saved-film", NONE);
}

bool saved_film_decode_function(
    c_bitstream * packet,
    void * update_message,
    long update_message_size)
{
    s_saved_film_description * description = static_cast<s_saved_film_description *>(update_message);

    packet->push_structure("saved-film", NONE, 0);
    saved_film_reference_decode(packet, &description->reference);
    description->category = packet->read_integer("film-category", k_saved_film_category_bits);
    description->campaign_id = packet->read_integer("campaign-id", 32);
    description->map_id = packet->read_integer("map-id", 32);
    description->field_210 = packet->read_integer("difficulty", k_saved_film_campaign_difficulty_bits);
    description->field_214 = packet->read_integer("length-seconds", 32);
    description->field_218 = packet->read_integer("length-ticks", 32);
    description->field_21C = packet->read_integer("start-tick", 32);
    description->field_220 = packet->read_integer("determinism-version", k_saved_film_determinism_version_bits);
    packet->pop_structure("saved-film", NONE);

    return !packet->error_occurred();
}

void saved_film_reference_encode(
    c_bitstream * packet,
    s_saved_film_reference const * reference)
{
    packet->push_structure("saved-film-reference", NONE, 0);
    packet->write_enum("type", c_enum<s_saved_film_reference::e_type, char, s_saved_film_reference::_type_none, s_saved_film_reference::k_type_count>(reference->type));
    if (reference->type == s_saved_film_reference::_type_file)
    {
        packet->write_string("file-filename", reference->file.filename, NUMBEROF(reference->file.filename));
        packet->write_string_wchar("file-display-name", reference->file.display_name, NUMBEROF(reference->file.display_name));
    }
    else if (reference->type == s_saved_film_reference::_type_content_item)
    {
        packet->write_integer("content-item-controller-index", reference->content_item.controller_index + 1, k_saved_film_controller_index_bits);
        packet->write_enum("content-item-type", c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count>(reference->content_item.content_item_type));
        packet->write_raw_data("content-item-platform-handle", reference->content_item.platform_handle.get_const(), sizeof(s_content_item_platform_handle) * 8);
    }
    packet->pop_structure("saved-film-reference", NONE);
}

void saved_film_reference_decode(
    c_bitstream * packet,
    s_saved_film_reference * reference)
{
    c_enum<s_saved_film_reference::e_type, char, s_saved_film_reference::_type_none, s_saved_film_reference::k_type_count> type(s_saved_film_reference::_type_none);

    packet->push_structure("saved-film-reference", NONE, 0);
    packet->read_enum("type", &type);
    reference->type = type;
    if (reference->type == s_saved_film_reference::_type_file)
    {
        packet->read_string("file-filename", reference->file.filename, NUMBEROF(reference->file.filename));
        packet->read_string_wchar("file-display-name", reference->file.display_name, NUMBEROF(reference->file.display_name));
    }
    else if (reference->type == s_saved_film_reference::_type_content_item)
    {
        c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> content_item_type(k_content_item_type_none);

        reference->content_item.controller_index = static_cast<e_controller_index>(packet->read_integer("content-item-controller-index", k_saved_film_controller_index_bits) - 1);
        packet->read_enum("content-item-type", &content_item_type);
        reference->content_item.content_item_type = content_item_type;
        packet->read_raw_data("content-item-platform-handle", reference->content_item.platform_handle.get(), sizeof(s_content_item_platform_handle) * 8);
    }
    packet->pop_structure("saved-film-reference", NONE);
}

/* ---------- private code */
