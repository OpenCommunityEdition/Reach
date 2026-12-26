#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\content\\content_item_metadata.cpp"

#define BITSTREAM_H_INCLUDE_PATH "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory/bitstream.h"

/* ---------- headers */

#include "omaha\saved_games\content\content_item_metadata.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\memory\bitstream.h"
#include "omaha\saved_games\content\content_item_metadata_internal.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"
#include "omaha\text\unicode.h"
#include <string.h>
#include <time.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * g_built_in_author_name = "\xA6";
static char const * g_built_in_author_filename = "metadata_author.txt";

/* ---------- public code */

bool operator==(s_content_item_general_metadata const & lhs, s_content_item_general_metadata const & rhs)
{
    return lhs.type == rhs.type &&
        lhs.file_size == rhs.file_size &&
        lhs.uid == rhs.uid &&
        lhs.parent_uid == rhs.parent_uid &&
        lhs.root_uid == rhs.root_uid &&
        lhs.game_id == rhs.game_id &&
        lhs.gui_game_mode == rhs.gui_game_mode &&
        lhs.game_mode == rhs.game_mode &&
        lhs.game_engine_type == rhs.game_engine_type &&
        lhs.map_id == rhs.map_id &&
        lhs.megalo_category_index == rhs.megalo_category_index;
}

bool operator==(s_content_item_history const & lhs, s_content_item_history const & rhs)
{
    return lhs.timestamp == rhs.timestamp &&
        lhs.author_xuid == rhs.author_xuid &&
        strncmp(lhs.author_name, rhs.author_name, NUMBEROF(lhs.author_name)) == 0 &&
        lhs.author_flags == rhs.author_flags;
}

bool operator==(s_content_item_display_metadata const & lhs, s_content_item_display_metadata const & rhs)
{
    return ustrncmp(lhs.name, rhs.name, NUMBEROF(lhs.name)) == 0 &&
        ustrncmp(lhs.description, rhs.description, NUMBEROF(lhs.description)) == 0;
}

bool operator==(s_content_item_campaign_metadata const & lhs, s_content_item_campaign_metadata const & rhs)
{
    return lhs.campaign_id == rhs.campaign_id &&
        lhs.difficulty == rhs.difficulty &&
        lhs.metagame_scoring == rhs.metagame_scoring &&
        lhs.insertion_point == rhs.insertion_point &&
        lhs.active_skulls == rhs.active_skulls;
}

bool operator==(s_content_item_firefight_metadata const & lhs, s_content_item_firefight_metadata const & rhs)
{
    return lhs.difficulty == rhs.difficulty &&
        lhs.active_skulls == rhs.active_skulls;
}

bool operator==(s_content_item_metadata const & lhs, s_content_item_metadata const & rhs)
{
    bool equal = lhs.general == rhs.general &&
        lhs.creation_history == rhs.creation_history &&
        lhs.modification_history == rhs.modification_history &&
        lhs.display == rhs.display;
    if (equal)
    {
        switch (lhs.general.type)
        {
        case _content_item_type_film:
        case _content_item_type_film_clip:
            equal = lhs.film == rhs.film;
            break;
        case _content_item_type_game_variant:
            equal = lhs.game_variant == rhs.game_variant;
            break;
        }
    }
    if (equal)
    {
        switch (lhs.general.gui_game_mode)
        {
        case _gui_game_mode_matchmaking_lobby:
            equal = lhs.matchmaking == rhs.matchmaking;
            break;
        case _gui_game_mode_map_editor_lobby:
            equal = lhs.forge == rhs.forge;
            break;
        }
    }
    if (equal)
    {
        switch (lhs.general.game_mode)
        {
        case _game_mode_campaign:
            equal = lhs.campaign == rhs.campaign;
            break;
        case _game_mode_survival:
            equal = lhs.firefight == rhs.firefight;
            break;
        case _game_mode_competitive:
            equal = lhs.multiplayer == rhs.multiplayer;
            break;
        }
    }
    return equal;
}

c_content_item_metadata::c_content_item_metadata(void)
{
    content_item_metadata_set_defaults(this);
}

void content_item_metadata_initialize(s_content_item_metadata * metadata, e_content_item_type type, unsigned long file_size, wchar_t const * display_name, wchar_t const * display_description)
{
    content_item_metadata_set_defaults(metadata);
    content_item_metadata_set_file_information(metadata, type, file_size);
    content_item_metadata_set_display_information(metadata, display_name, display_description);
}

void content_item_metadata_create(s_content_item_metadata * metadata, e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(173, metadata);
    s_content_item_general_metadata * general = &metadata->general;
    unsigned __int64 uid = 0;
    do
    {
        uid = content_item_metadata_generate_uid();
    }
    while (uid == 0);
    general->uid = uid;
    if (general->parent_uid == 0 || general->root_uid == 0)
    {
        general->parent_uid = uid;
        general->root_uid = uid;
    }
    content_item_metadata_initialize_history(&metadata->creation_history, controller_index);
    clean_history_strings(&metadata->creation_history);
    memcpy(&metadata->modification_history, &metadata->creation_history, sizeof(metadata->modification_history));
}

void content_item_metadata_modify(s_content_item_metadata * metadata, e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(204, metadata);
    s_content_item_general_metadata * general = &metadata->general;
    assert_tag_debug_untracked_jul_11_2011(209, general->uid);
    general->parent_uid = general->uid;
    do
    {
        general->uid = content_item_metadata_generate_uid();
    }
    while (general->uid == 0);
    bool had_online_author = metadata->modification_history.author_flags.test(_content_item_author_signed_in_to_live_bit);
    content_item_metadata_initialize_history(&metadata->modification_history, controller_index);
    switch (metadata->general.type)
    {
    case _content_item_type_screenshot:
    case _content_item_type_film_clip:
        metadata->modification_history.author_flags.set(_content_item_author_signed_in_to_live_bit, had_online_author);
        break;
    }
    clean_history_strings(&metadata->modification_history);
}

void content_item_metadata_create_or_modify(s_content_item_metadata * metadata, bool force_create, e_controller_index controller_index)
{
    assert_tag_debug_untracked_jul_11_2011(247, metadata);
    unsigned long author_name_length = csstrnlen(metadata->creation_history.author_name, NUMBEROF(metadata->creation_history.author_name));
    if (metadata->general.uid == 0 || force_create || strcspn(metadata->creation_history.author_name, g_built_in_author_name) != author_name_length)
    {
        content_item_metadata_create(metadata, controller_index);
    }
    else
    {
        content_item_metadata_modify(metadata, controller_index);
    }
}

unsigned __int64 content_item_metadata_get_built_in_timestamp(void)
{
    struct tm built_in_time;
    memset(&built_in_time, 0, sizeof(built_in_time));
    built_in_time.tm_year = 110;
    built_in_time.tm_mon = 8;
    built_in_time.tm_mday = 14;
    return _mkgmtime(&built_in_time);
}

void content_item_metadata_initialize_built_in_history(s_content_item_metadata * metadata, unsigned __int64 timestamp)
{
    assert_tag_debug_untracked_jul_11_2011(293, metadata);
    metadata->creation_history.timestamp = timestamp != 0 ? timestamp : content_item_metadata_get_built_in_timestamp();
    metadata->creation_history.author_xuid = 0;
    csstrnzcpy(metadata->creation_history.author_name, g_built_in_author_name, NUMBEROF(metadata->creation_history.author_name));
    metadata->creation_history.author_flags.set(_content_item_author_signed_in_to_live_bit, true);
    memcpy(&metadata->modification_history, &metadata->creation_history, sizeof(metadata->modification_history));
}

e_content_item_category content_item_metadata_get_category(e_content_item_type type)
{
    e_content_item_category category = k_content_item_category_none;
    switch (type)
    {
    case _content_item_type_screenshot:
        category = _content_item_category_screenshot;
        break;
    case _content_item_type_film:
    case _content_item_type_film_clip:
        category = _content_item_category_film;
        break;
    case _content_item_type_map_variant:
        category = _content_item_category_map_variant;
        break;
    case _content_item_type_game_variant:
        category = _content_item_category_game_variant;
        break;
    case _content_item_type_playlist:
        category = _content_item_category_playlist;
        break;
    }
    return category;
}

void content_item_metadata_set_display_name(s_content_item_metadata * metadata, wchar_t const * display_name)
{
    assert_tag_debug_untracked_jul_11_2011(335, metadata);
    assert_tag_debug_untracked_jul_11_2011(336, display_name);
    memset(metadata->display.name, 0, sizeof(metadata->display.name));
    ustrnzcpy(metadata->display.name, display_name, NUMBEROF(metadata->display.name));
}

void content_item_metadata_set_display_description(s_content_item_metadata * metadata, wchar_t const * display_description)
{
    assert_tag_debug_untracked_jul_11_2011(346, metadata);
    assert_tag_debug_untracked_jul_11_2011(347, display_description);
    memset(metadata->display.description, 0, sizeof(metadata->display.description));
    ustrnzcpy(metadata->display.description, display_description, NUMBEROF(metadata->display.description));
}

void content_item_metadata_set_display_information(s_content_item_metadata * metadata, wchar_t const * name, wchar_t const * description)
{
    content_item_metadata_set_display_name(metadata, name);
    content_item_metadata_set_display_description(metadata, description);
}

void content_item_metadata_set_creation_author_name(s_content_item_metadata * metadata, char const * author_name)
{
    assert_tag_debug_untracked_jul_11_2011(366, metadata);
    assert_tag_debug_untracked_jul_11_2011(367, author_name);
    memset(metadata->creation_history.author_name, 0, sizeof(metadata->creation_history.author_name));
    csstrnzcpy(metadata->creation_history.author_name, author_name, NUMBEROF(metadata->creation_history.author_name));
}

void content_item_metadata_clean_strings(s_content_item_metadata * in_out_metadata)
{
    assert_tag_debug_untracked_jul_11_2011(376, in_out_metadata);
    clean_history_strings(&in_out_metadata->creation_history);
    clean_history_strings(&in_out_metadata->modification_history);

    wchar_t clean_display_name[k_content_item_display_string_length];
    memset(clean_display_name, 0, sizeof(clean_display_name));
    ustrnzcpy(clean_display_name, in_out_metadata->display.name, NUMBEROF(clean_display_name));
    memcpy(in_out_metadata->display.name, clean_display_name, sizeof(in_out_metadata->display.name));

    wchar_t clean_display_description[k_content_item_display_string_length];
    memset(clean_display_description, 0, sizeof(clean_display_description));
    ustrnzcpy(clean_display_description, in_out_metadata->display.description, NUMBEROF(clean_display_description));
    memcpy(in_out_metadata->display.description, clean_display_description, sizeof(in_out_metadata->display.description));
}

void content_item_metadata_set_defaults(s_content_item_metadata * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(396, metadata);
    memset(metadata, 0, sizeof(*metadata));
    metadata->general.type = k_content_item_type_none;
    metadata->general.gui_game_mode = k_gui_game_mode_none;
    metadata->general.game_mode = _game_mode_none;
    metadata->general.game_engine_type = _game_engine_type_none;
    metadata->general.map_id = NONE;
    metadata->general.megalo_category_index = NONE;
}

bool content_item_general_metadata_valid(s_content_item_general_metadata const * general)
{
    assert_tag_debug_untracked_jul_11_2011(411, general);
    bool valid = true;
    valid &= general->type.in_range();
    valid &= general->gui_game_mode.in_range();
    valid &= general->game_mode.in_range();
    valid &= general->game_engine_type.in_range();
    return valid;
}

bool content_item_campaign_metadata_valid(s_content_item_campaign_metadata const * campaign)
{
    assert_tag_debug_untracked_jul_11_2011(426, campaign);
    bool valid = true;
    valid &= campaign->difficulty.in_range();
    valid &= campaign->metagame_scoring.in_range();
    valid &= VALID_INDEX(campaign->insertion_point, k_max_campaign_insertion_points);
    return valid;
}

bool content_item_firefight_metadata_valid(s_content_item_firefight_metadata const * firefight)
{
    assert_tag_debug_untracked_jul_11_2011(440, firefight);
    return firefight->difficulty.in_range();
}

bool content_item_metadata_valid(s_content_item_metadata const * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(448, metadata);
    s_content_item_general_metadata const * general = &metadata->general;
    bool valid = true;
    valid &= content_item_general_metadata_valid(general);
    if (valid)
    {
        if (general->game_mode == _game_mode_campaign)
        {
            s_content_item_campaign_metadata const * campaign = &metadata->campaign;
            valid &= content_item_campaign_metadata_valid(campaign);
        }
        else if (general->game_mode == _game_mode_survival)
        {
            s_content_item_firefight_metadata const * firefight = &metadata->firefight;
            valid &= content_item_firefight_metadata_valid(firefight);
        }
    }
    return valid;
}

void content_item_metadata_encode(s_content_item_metadata const * metadata, c_bitstream * packet)
{
    assert_tag_debug_untracked_jul_11_2011(480, metadata);
    assert_tag_debug_untracked_jul_11_2011(481, packet);
    assert_tag_debug_untracked_jul_11_2011(491, content_item_metadata_valid(metadata));
    s_content_item_general_metadata const * general = &metadata->general;
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "general");
        packet->write_enum("type", general->type);
        packet->write_integer("file-size", general->file_size, 32);
        packet->write_qword("uid", general->uid, 64);
        packet->write_qword("parent-uid", general->parent_uid, 64);
        packet->write_qword("root-uid", general->root_uid, 64);
        packet->write_qword("game-id", general->game_id, 64);
        packet->write_enum("activity", general->gui_game_mode);
        packet->write_enum("game-mode", general->game_mode);
        packet->write_enum("game-engine-type", general->game_engine_type);
        packet->write_integer("map-id", general->map_id, 32);
        packet->write_signed_integer("megalo-category-index", general->megalo_category_index, 8);
    }
    encode_history(&metadata->creation_history, packet);
    encode_history(&metadata->modification_history, packet);
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "display");
        packet->write_string_wchar("name", metadata->display.name, NUMBEROF(metadata->display.name));
        packet->write_string_wchar("description", metadata->display.description, NUMBEROF(metadata->display.description));
    }
    if (general->type == _content_item_type_film || general->type == _content_item_type_film_clip)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "film");
        s_content_item_film_metadata const * film = &metadata->film;
        packet->write_integer("seconds", film->length_seconds, 32);
    }
    else if (general->type == _content_item_type_game_variant)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "game-variant");
        s_content_item_game_variant_metadata const * game_variant = &metadata->game_variant;
        packet->write_signed_integer("icon-index", game_variant->icon_index, 8);
    }
    if (general->gui_game_mode == _gui_game_mode_matchmaking_lobby)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "matchmaking");
        s_content_item_matchmaking_metadata const * matchmaking = &metadata->matchmaking;
        packet->write_integer("hopper-id", matchmaking->hopper_identifier, 16);
    }
    if (general->game_mode == _game_mode_campaign)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "campaign");
        s_content_item_campaign_metadata const * campaign = &metadata->campaign;
        packet->write_integer("campaign-id", campaign->campaign_id, 8);
        packet->write_enum("difficulty-level", campaign->difficulty);
        packet->write_enum("metagame-scoring", campaign->metagame_scoring);
        packet->write_integer("insertion-point", campaign->insertion_point, 8);
        packet->write_integer("skull-flags", campaign->active_skulls, 32);
    }
    else if (general->game_mode == _game_mode_survival)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "firefight");
        s_content_item_firefight_metadata const * firefight = &metadata->firefight;
        packet->write_enum("difficulty-level", firefight->difficulty);
        packet->write_integer("skull-flags", firefight->active_skulls, 32);
    }
    else if (general->game_mode == _game_mode_competitive)
    {
        // no multiplayer-specific metadata
    }
}

void content_item_metadata_decode(c_bitstream * packet, s_content_item_metadata * out_metadata)
{
    assert_tag_debug_untracked_jul_11_2011(582, packet);
    assert_tag_debug_untracked_jul_11_2011(583, out_metadata);
    s_content_item_general_metadata * general = &out_metadata->general;
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "general");
        packet->read_enum("type", &general->type);
        general->file_size = packet->read_integer("file-size", 32);
        general->uid = packet->read_qword("uid", 64);
        general->parent_uid = packet->read_qword("parent-uid", 64);
        general->root_uid = packet->read_qword("root-uid", 64);
        general->game_id = packet->read_qword("game-id", 64);
        packet->read_enum("activity", &general->gui_game_mode);
        packet->read_enum("game-mode", &general->game_mode);
        packet->read_enum("game-engine-type", &general->game_engine_type);
        general->map_id = packet->read_integer("map-id", 32);
        general->megalo_category_index = static_cast<char>(packet->read_signed_integer("megalo-category-index", 8));
    }
    decode_history(packet, &out_metadata->creation_history);
    decode_history(packet, &out_metadata->modification_history);
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "display");
        packet->read_string_wchar("name", out_metadata->display.name, NUMBEROF(out_metadata->display.name));
        packet->read_string_wchar("description", out_metadata->display.description, NUMBEROF(out_metadata->display.description));
    }
    if (general->type == _content_item_type_film || general->type == _content_item_type_film_clip)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "film");
        s_content_item_film_metadata * film = &out_metadata->film;
        film->length_seconds = packet->read_integer("seconds", 32);
    }
    else if (general->type == _content_item_type_game_variant)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "game-variant");
        s_content_item_game_variant_metadata * game_variant = &out_metadata->game_variant;
        game_variant->icon_index = static_cast<char>(packet->read_signed_integer("icon-index", 8));
    }
    if (general->gui_game_mode == _gui_game_mode_matchmaking_lobby)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "matchmaking");
        s_content_item_matchmaking_metadata * matchmaking = &out_metadata->matchmaking;
        matchmaking->hopper_identifier = static_cast<unsigned short>(packet->read_integer("hopper-id", 16));
    }
    if (general->game_mode == _game_mode_campaign)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "campaign");
        s_content_item_campaign_metadata * campaign = &out_metadata->campaign;
        campaign->campaign_id = static_cast<char>(packet->read_integer("campaign-id", 8));
        packet->read_enum("difficulty-level", &campaign->difficulty);
        packet->read_enum("metagame-scoring", &campaign->metagame_scoring);
        campaign->insertion_point = static_cast<char>(packet->read_integer("insertion-point", 8));
        campaign->active_skulls = packet->read_integer("skull-flags", 32);
    }
    else if (general->game_mode == _game_mode_survival)
    {
        c_scoped_bitstream_structure bitstream_structure(packet, "firefight");
        s_content_item_firefight_metadata * firefight = &out_metadata->firefight;
        packet->read_enum("difficulty-level", &firefight->difficulty);
        firefight->active_skulls = packet->read_integer("skull-flags", 32);
    }
    else if (general->game_mode == _game_mode_competitive)
    {
        // no multiplayer-specific metadata
    }
}

void content_item_metadata_set_file_information(s_content_item_metadata * metadata, e_content_item_type type, unsigned long file_size)
{
    assert_tag_debug_untracked_jul_11_2011(675, metadata);
    metadata->general.type = type;
    metadata->general.file_size = file_size;
}

void content_item_metadata_set_film_information(s_content_item_metadata * metadata, unsigned long length_seconds)
{
    assert_tag_debug_untracked_jul_11_2011(685, metadata);
    metadata->film.length_seconds = length_seconds;
}

long content_item_metadata_get_game_engine_icon_index(s_content_item_metadata const * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(693, metadata);
    long icon_index = NONE;
    if (metadata->general.type == _content_item_type_game_variant)
    {
        if (metadata->general.game_engine_type == _game_engine_type_megalogamengine)
        {
            icon_index = metadata->game_variant.icon_index;
        }
        else if (metadata->general.game_engine_type == _game_engine_type_sandbox)
        {
            icon_index = 38;
        }
        else if (metadata->general.game_engine_type == _game_engine_type_survival)
        {
            icon_index = 37;
        }
    }
    return icon_index;
}

/* ---------- private code */

void clean_history_strings(s_content_item_history * history)
{
    char clean_author_name[k_content_item_author_name_length];
    memset(clean_author_name, 0, sizeof(clean_author_name));
    csstrnzcpy(clean_author_name, history->author_name, NUMBEROF(clean_author_name));
    memcpy(history->author_name, clean_author_name, sizeof(history->author_name));
}

void encode_history(s_content_item_history const * history, c_bitstream * packet)
{
    c_scoped_bitstream_structure bitstream_structure(packet, "history");
    packet->write_qword("timestamp", history->timestamp, 64);
    packet->write_qword("author-xuid", history->author_xuid, 64);
    packet->write_string("author-gamertag", history->author_name, NUMBEROF(history->author_name));
    packet->write_flags("author-flags", history->author_flags);
}

void decode_history(c_bitstream * packet, s_content_item_history * history)
{
    c_scoped_bitstream_structure bitstream_structure(packet, "history");
    history->timestamp = packet->read_qword("timestamp", 64);
    history->author_xuid = packet->read_qword("author-xuid", 64);
    packet->read_string("author-gamertag", history->author_name, NUMBEROF(history->author_name));
    packet->read_flags("author-flags", &history->author_flags);
}

bool content_item_metadata_get_current_built_in_author(char * out_author_name, long author_buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(757, out_author_name);
    assert_tag_debug_untracked_jul_11_2011(758, author_buffer_size);
    s_file_reference file;
    file_reference_create_from_path(&file, g_built_in_author_filename, false);
    bool read_success = false;
    memset(out_author_name, 0, author_buffer_size);
    unsigned long error_code;
    if (file_open(&file, 1, &error_code))
    {
        unsigned long file_size = file_get_eof(&file);
        char author_name[k_content_item_author_name_length] = { 0 };
        read_success = file_read(&file, MIN(file_size, sizeof(author_name)), false, author_name);
        csstrnzcpy(out_author_name, author_name, author_buffer_size);
        file_close(&file);
    }
    return read_success;
}
