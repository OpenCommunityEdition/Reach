#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\files\\online_file_transfer.cpp"

/* ---------- headers */

#include "omaha\networking\online\files\online_file_transfer.h"

#include <string.h>
#include <xtl.h>

#include "baselib\system_time_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_options.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private code */

template<typename t_container_name>
static void add_file_reference_content_directory_and_name(s_file_reference * in_out_file_reference, t_container_name const & container_name)
{
    c_static_string<k_online_file_transfer_container_name_length> name;

#line 58
    assert_tag_debug_untracked_jul_11_2011(58, container_name.length());
    name.set_bounded(container_name.get_string(), 1);
    file_reference_add_directory(in_out_file_reference, name.get_string());
    name.set(container_name.get_string() + 1);
    file_reference_set_name(in_out_file_reference, name.get_string());
}

/* ---------- public code */

bool operator==(s_online_file_transfer_id const & lhs, s_online_file_transfer_id const & rhs)
{
    bool equal = lhs.type == rhs.type;

    if (equal && lhs.type != s_online_file_transfer_types::_type_none)
    {
        equal = lhs.owner == rhs.owner && lhs.user_xuid == rhs.user_xuid;

        if (equal)
        {
            if (lhs.type == s_online_file_transfer_types::_type_upload)
            {
                equal =
                    lhs.upload.source == rhs.upload.source &&
                    lhs.upload.target == rhs.upload.target &&
                    lhs.upload.metadata == rhs.upload.metadata &&
                    lhs.upload.share_id == rhs.upload.share_id;

                if (equal)
                {
                    if (lhs.upload.source == s_online_file_transfer_types::_upload_source_file)
                    {
                        equal = lhs.upload.filename.is_equal_case_insensitive(rhs.upload.filename.get_string());
                    }
                    else if (lhs.upload.source == s_online_file_transfer_types::_upload_source_content_item)
                    {
                        equal = lhs.upload.container_name.is_equal(rhs.upload.container_name.get_string());
                    }
                }
            }
            else if (lhs.type == s_online_file_transfer_types::_type_download)
            {
                equal =
                    lhs.download.share_id == rhs.download.share_id &&
                    lhs.download.metadata == rhs.download.metadata &&
                    lhs.download.target == rhs.download.target &&
                    lhs.download.flags == rhs.download.flags;

                if (equal)
                {
                    if (lhs.download.target == s_online_file_transfer_types::_download_target_file)
                    {
                        equal = lhs.download.filename.is_equal_case_insensitive(rhs.download.filename.get_string());
                    }
                }
            }
        }
    }

    return equal;
}

c_online_file_transfer::c_online_file_transfer(void)
{
    m_id.type = _type_none;
    m_id.owner = _owner_none;
    m_id.user_xuid = 0;
    memset(&m_id.upload, 0, sizeof(m_id.upload));
    memset(&m_id.download, 0, sizeof(m_id.download));
    m_priority = 0;
    m_progress = 0.0f;
    m_creation_time = 0;
    m_upload_file_id = 0;
    m_status = _status_none;
    m_flags.clear();
}

c_online_file_transfer::c_online_file_transfer(char const * upload_filename, s_content_item_metadata const * upload_metadata, unsigned __int64 upload_share_id)
{
#line 150
    assert_tag_debug_untracked_jul_11_2011(150, upload_filename);
    assert_tag_debug_untracked_jul_11_2011(151, upload_metadata);
    assert_tag_debug_untracked_jul_11_2011(152, content_item_metadata_valid(upload_metadata));
    assert_tag_debug_untracked_jul_11_2011(153, upload_share_id);

    m_id.type = _type_upload;
    m_id.owner = _owner_system;
    m_id.user_xuid = 0;
    m_id.upload.source = _upload_source_file;
    m_id.upload.target = _upload_target_share;
    m_id.upload.filename.set(upload_filename);
    m_id.upload.metadata = *upload_metadata;
    m_id.upload.share_id = upload_share_id;
    initialize_state();
}

c_online_file_transfer::c_online_file_transfer(unsigned __int64 user_xuid, char const * upload_filename)
{
#line 172
    assert_tag_debug_untracked_jul_11_2011(172, upload_filename);
    c_content_item_metadata metadata;
#line 176
    assert_tag_debug_untracked_jul_11_2011(176, content_item_metadata_valid(&metadata));

    m_id.type = _type_upload;
    m_id.owner = _owner_system;
    m_id.user_xuid = user_xuid;
    m_id.upload.source = _upload_source_file;
    m_id.upload.target = _upload_target_user_image;
    m_id.upload.filename.set(upload_filename);
    m_id.upload.metadata = metadata;
    m_id.upload.share_id = 0;
    initialize_state();
}

c_online_file_transfer::c_online_file_transfer(unsigned __int64 user_xuid, char const * upload_filename, s_content_item_metadata const * upload_metadata, unsigned __int64 upload_share_id)
{
#line 197
    assert_tag_debug_untracked_jul_11_2011(197, upload_filename);
    assert_tag_debug_untracked_jul_11_2011(198, upload_metadata);
    assert_tag_debug_untracked_jul_11_2011(199, content_item_metadata_valid(upload_metadata));
    assert_tag_debug_untracked_jul_11_2011(200, upload_share_id);

    m_id.type = _type_upload;
    m_id.owner = _owner_user;
    m_id.user_xuid = user_xuid;
    m_id.upload.source = _upload_source_file;
    m_id.upload.target = _upload_target_share;
    m_id.upload.filename.set(upload_filename);
    m_id.upload.metadata = *upload_metadata;
    m_id.upload.share_id = upload_share_id;
    initialize_state();
}

c_online_file_transfer::c_online_file_transfer(unsigned __int64 user_xuid, s_content_item_platform_handle const * upload_content_item_platform_handle, s_content_item_metadata const * upload_metadata, unsigned __int64 upload_share_id)
{
#line 221
    assert_tag_debug_untracked_jul_11_2011(221, upload_content_item_platform_handle);
    assert_tag_debug_untracked_jul_11_2011(222, upload_metadata);
    assert_tag_debug_untracked_jul_11_2011(223, content_item_metadata_valid(upload_metadata));
    assert_tag_debug_untracked_jul_11_2011(224, upload_share_id);

    m_id.type = _type_upload;
    m_id.owner = _owner_user;
    m_id.user_xuid = user_xuid;
    m_id.upload.source = _upload_source_content_item;
    m_id.upload.target = _upload_target_share;
    XCONTENT_DATA const * content_data = upload_content_item_platform_handle->content_data.get_const();
    m_id.upload.container_name.set_bounded(content_data->szFileName, XCONTENT_MAX_FILENAME_LENGTH);
    m_id.upload.metadata = *upload_metadata;
    m_id.upload.share_id = upload_share_id;
    initialize_state();
}

c_online_file_transfer::c_online_file_transfer(unsigned __int64 user_xuid, s_content_item_platform_handle const * upload_content_item_platform_handle, s_content_item_metadata const * upload_metadata)
{
#line 253
    assert_tag_debug_untracked_jul_11_2011(253, upload_content_item_platform_handle);
    assert_tag_debug_untracked_jul_11_2011(254, upload_metadata);
    assert_tag_debug_untracked_jul_11_2011(255, content_item_metadata_valid(upload_metadata));

    m_id.type = _type_upload;
    m_id.owner = _owner_user;
    m_id.user_xuid = user_xuid;
    m_id.upload.source = _upload_source_content_item;
    m_id.upload.target = _upload_target_recent_screenshots;
    XCONTENT_DATA const * content_data = upload_content_item_platform_handle->content_data.get_const();
    m_id.upload.container_name.set_bounded(content_data->szFileName, XCONTENT_MAX_FILENAME_LENGTH);
    m_id.upload.metadata = *upload_metadata;
    m_id.upload.share_id = 0;
    initialize_state();
}

c_online_file_transfer::c_online_file_transfer(unsigned __int64 user_xuid, unsigned __int64 download_share_id, s_online_file_metadata const * download_metadata, char const * download_filename)
{
#line 285
    assert_tag_debug_untracked_jul_11_2011(285, download_share_id);
    assert_tag_debug_untracked_jul_11_2011(286, download_metadata);
    assert_tag_debug_untracked_jul_11_2011(287, online_file_metadata_valid(download_metadata));
    assert_tag_debug_untracked_jul_11_2011(288, download_filename);

    m_id.type = _type_download;
    m_id.owner = _owner_user;
    m_id.user_xuid = user_xuid;
    m_id.download.share_id = download_share_id;
    m_id.download.metadata = *download_metadata;
    m_id.download.target = _download_target_file;
    m_id.download.flags.clear();
    m_id.download.filename.set(download_filename);
    initialize_state();
}

c_online_file_transfer::c_online_file_transfer(unsigned __int64 user_xuid, unsigned __int64 download_share_id, s_online_file_metadata const * download_metadata)
{
#line 308
    assert_tag_debug_untracked_jul_11_2011(308, download_share_id);
    assert_tag_debug_untracked_jul_11_2011(309, download_metadata);
    assert_tag_debug_untracked_jul_11_2011(310, online_file_metadata_valid(download_metadata));

    m_id.type = _type_download;
    m_id.owner = _owner_user;
    m_id.user_xuid = user_xuid;
    m_id.download.share_id = download_share_id;
    m_id.download.metadata = *download_metadata;
    m_id.download.target = _download_target_content_item;
    m_id.download.flags.clear();
    initialize_state();
}

bool c_online_file_transfer::is_valid(void) const
{
    bool valid =
        VALID_INDEX(m_id.type, k_type_count) &&
        VALID_INDEX(m_id.owner, k_owner_count) &&
        m_priority >= 0;

    if (valid)
    {
        if (is_upload())
        {
            valid =
                VALID_INDEX(m_id.upload.source, k_upload_source_count) &&
                VALID_INDEX(m_id.upload.target, k_upload_target_count) &&
                content_item_metadata_valid(&m_id.upload.metadata) &&
                ((m_id.upload.target == _upload_target_share && m_id.upload.share_id != 0) || m_id.upload.share_id == 0) &&
                m_status != _status_downloading &&
                m_status != _status_decompressing;
        }
        else if (is_download())
        {
            valid =
                m_id.download.share_id != 0 &&
                online_file_metadata_valid(&m_id.download.metadata) &&
                VALID_INDEX(m_id.download.target, k_download_target_count) &&
                m_status != _status_compressing &&
                m_status != _status_uploading &&
                !m_flags.test(_flag_delete_upload_source_file);
        }
    }

    return valid;
}

void c_online_file_transfer::get_upload_source_filename(s_static_string<256> * out_filename) const
{
#line 358
    assert_tag_debug_untracked_jul_11_2011(358, out_filename);
    assert_tag_debug_untracked_jul_11_2011(359, is_upload());
    assert_tag_debug_untracked_jul_11_2011(360, is_upload_source_file());
    out_filename->set(m_id.upload.filename.get_string());
}

void c_online_file_transfer::get_upload_source_file_reference(s_file_reference * out_file_reference) const
{
#line 368
    assert_tag_debug_untracked_jul_11_2011(368, out_file_reference);
    assert_tag_debug_untracked_jul_11_2011(369, is_upload());
    assert_tag_debug_untracked_jul_11_2011(370, is_upload_source_file());
    file_reference_create_from_path(out_file_reference, m_id.upload.filename, false);
}

void c_online_file_transfer::get_upload_source_content_item_container_name(s_static_string<k_online_file_transfer_container_name_length> * out_container_name) const
{
#line 378
    assert_tag_debug_untracked_jul_11_2011(378, out_container_name);
    assert_tag_debug_untracked_jul_11_2011(379, is_upload());
    assert_tag_debug_untracked_jul_11_2011(380, is_upload_source_content_item());
    out_container_name->set(m_id.upload.container_name.get_string());
}

void c_online_file_transfer::get_upload_source_content_item_container_name(c_static_string<k_online_file_transfer_container_name_length> * out_container_name) const
{
#line 388
    assert_tag_debug_untracked_jul_11_2011(388, out_container_name);
    assert_tag_debug_untracked_jul_11_2011(389, is_upload());
    assert_tag_debug_untracked_jul_11_2011(390, is_upload_source_content_item());
    out_container_name->set(m_id.upload.container_name.get_string());
}

void c_online_file_transfer::get_download_target_file_reference(s_file_reference * out_file_reference) const
{
#line 398
    assert_tag_debug_untracked_jul_11_2011(398, out_file_reference);
    assert_tag_debug_untracked_jul_11_2011(399, is_download());
    assert_tag_debug_untracked_jul_11_2011(400, is_download_target_file());
    file_reference_create_from_path(out_file_reference, m_id.download.filename, false);
}

void c_online_file_transfer::get_metadata(s_content_item_metadata * out_metadata) const
{
#line 408
    assert_tag_debug_untracked_jul_11_2011(408, out_metadata);
    assert_tag_debug_untracked_jul_11_2011(409, is_upload() || is_download());

    if (is_upload())
    {
        *out_metadata = m_id.upload.metadata;
    }
    else if (is_download())
    {
        online_file_metadata_to_content_item_metadata(&m_id.download.metadata, out_metadata);
    }
}

e_content_item_type c_online_file_transfer::get_metadata_type(void) const
{
#line 423
    assert_tag_debug_untracked_jul_11_2011(423, is_upload() || is_download());

    e_content_item_type type = k_content_item_type_none;
    if (is_upload())
    {
        type = m_id.upload.metadata.general.type;
    }
    else if (is_download())
    {
        type = m_id.download.metadata.general.type;
    }

    return type;
}

unsigned long c_online_file_transfer::get_metadata_file_size(void) const
{
#line 441
    assert_tag_debug_untracked_jul_11_2011(441, is_upload() || is_download());

    unsigned long file_size = 0;
    if (is_upload())
    {
        file_size = m_id.upload.metadata.general.file_size;
    }
    else if (is_download())
    {
        file_size = m_id.download.metadata.general.file_size;
    }

    return file_size;
}

e_gui_game_mode c_online_file_transfer::get_metadata_activity(void) const
{
#line 459
    assert_tag_debug_untracked_jul_11_2011(459, is_upload() || is_download());

    e_gui_game_mode activity = k_gui_game_mode_none;
    if (is_upload())
    {
        activity = m_id.upload.metadata.general.gui_game_mode;
    }
    else if (is_download())
    {
        activity = m_id.download.metadata.general.gui_game_mode;
    }

    return activity;
}

e_game_mode c_online_file_transfer::get_metadata_game_mode(void) const
{
#line 477
    assert_tag_debug_untracked_jul_11_2011(477, is_upload() || is_download());

    e_game_mode game_mode = _game_mode_none;
    if (is_upload())
    {
        game_mode = m_id.upload.metadata.general.game_mode;
    }
    else if (is_download())
    {
        game_mode = m_id.download.metadata.general.game_mode;
    }

    return game_mode;
}

e_game_engine_type c_online_file_transfer::get_metadata_game_engine_type(void) const
{
#line 495
    assert_tag_debug_untracked_jul_11_2011(495, is_upload() || is_download());

    e_game_engine_type game_engine_type = _game_engine_type_none;
    if (is_upload())
    {
        game_engine_type = m_id.upload.metadata.general.game_engine_type;
    }
    else if (is_download())
    {
        game_engine_type = m_id.download.metadata.general.game_engine_type;
    }

    return game_engine_type;
}

e_map_id c_online_file_transfer::get_metadata_map_id(void) const
{
#line 513
    assert_tag_debug_untracked_jul_11_2011(513, is_upload() || is_download());

    e_map_id map_id = k_map_id_none;
    if (is_upload())
    {
        map_id = static_cast<e_map_id>(m_id.upload.metadata.general.map_id);
    }
    else if (is_download())
    {
        map_id = static_cast<e_map_id>(m_id.download.metadata.general.map_id);
    }

    return map_id;
}

s_content_item_history const * c_online_file_transfer::get_creation_history_metadata(void) const
{
#line 531
    assert_tag_debug_untracked_jul_11_2011(531, is_upload() || is_download());

    s_content_item_history const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.creation_history;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.creation_history;
    }

    return metadata;
}

s_content_item_history const * c_online_file_transfer::get_modification_history_metadata(void) const
{
#line 549
    assert_tag_debug_untracked_jul_11_2011(549, is_upload() || is_download());

    s_content_item_history const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.modification_history;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.modification_history;
    }

    return metadata;
}

s_content_item_display_metadata const * c_online_file_transfer::get_display_metadata(void) const
{
#line 567
    assert_tag_debug_untracked_jul_11_2011(567, is_upload() || is_download());

    s_content_item_display_metadata const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.display;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.display;
    }

    return metadata;
}

s_content_item_film_metadata const * c_online_file_transfer::get_film_metadata(void) const
{
#line 585
    assert_tag_debug_untracked_jul_11_2011(585, content_item_metadata_get_category(get_metadata_type()) == _content_item_category_films);

    s_content_item_film_metadata const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.film;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.film;
    }

    return metadata;
}

s_content_item_matchmaking_metadata const * c_online_file_transfer::get_matchmaking_metadata(void) const
{
#line 603
    assert_tag_debug_untracked_jul_11_2011(603, get_metadata_activity() == _gui_game_setup_mode_matchmaking);

    s_content_item_matchmaking_metadata const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.matchmaking;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.matchmaking;
    }

    return metadata;
}

s_content_item_forge_metadata const * c_online_file_transfer::get_forge_metadata(void) const
{
#line 621
    assert_tag_debug_untracked_jul_11_2011(621, get_metadata_activity() == _gui_game_setup_mode_mapeditor);

    s_content_item_forge_metadata const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.forge;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.forge;
    }

    return metadata;
}

s_content_item_campaign_metadata const * c_online_file_transfer::get_campaign_metadata(void) const
{
#line 639
    assert_tag_debug_untracked_jul_11_2011(639, get_metadata_game_mode() == _game_mode_campaign);

    s_content_item_campaign_metadata const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.campaign;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.campaign;
    }

    return metadata;
}

s_content_item_firefight_metadata const * c_online_file_transfer::get_firefight_metadata(void) const
{
#line 657
    assert_tag_debug_untracked_jul_11_2011(657, get_metadata_game_mode() == _game_mode_survival);

    s_content_item_firefight_metadata const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.firefight;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.firefight;
    }

    return metadata;
}

s_content_item_multiplayer_metadata const * c_online_file_transfer::get_multiplayer_metadata(void) const
{
#line 675
    assert_tag_debug_untracked_jul_11_2011(675, get_metadata_game_mode() == _game_mode_multiplayer);

    s_content_item_multiplayer_metadata const * metadata = NULL;
    if (is_upload())
    {
        metadata = &m_id.upload.metadata.multiplayer;
    }
    else if (is_download())
    {
        metadata = &m_id.download.metadata.multiplayer;
    }

    return metadata;
}

void c_online_file_transfer::get_record_file_reference(s_file_reference * out_file_reference) const
{
#line 694
    assert_tag_debug_untracked_jul_11_2011(694, out_file_reference);
    online_file_transfer_get_records_directory_reference(out_file_reference);
    add_file_reference_directories_and_name(out_file_reference);
}

void c_online_file_transfer::get_temp_file_reference(s_file_reference * out_file_reference) const
{
#line 703
    assert_tag_debug_untracked_jul_11_2011(703, out_file_reference);
    online_file_transfer_get_temp_directory_reference(out_file_reference);
    add_file_reference_directories_and_name(out_file_reference);
}

void c_online_file_transfer::initialize_state(void)
{
    m_priority = 0;
    m_progress = 0.0f;
    m_creation_time = system_seconds_since_1970();
    m_upload_file_id = 0;
    m_status = _status_pending;
    m_flags.clear();
}

void c_online_file_transfer::add_file_reference_directories_and_name(s_file_reference * in_out_file_reference) const
{
    if (m_id.owner == _owner_system)
    {
        file_reference_add_directory(in_out_file_reference, "system");
    }
    else if (m_id.owner == _owner_user)
    {
        s_static_string<256> user_directory;
        user_directory.print("%016I64X", m_id.user_xuid);
        file_reference_add_directory(in_out_file_reference, user_directory.get_string());
    }

    file_reference_add_directory(in_out_file_reference, m_id.type == _type_upload ? "up" : "down");

    if (m_id.type == _type_upload)
    {
        if (m_id.upload.source == _upload_source_file)
        {
            s_file_reference file_reference;
            s_static_string<256> name;

            file_reference_add_directory(in_out_file_reference, "file");
            file_reference_create_from_path(&file_reference, m_id.upload.filename.get_string(), false);
            file_reference_get_filename(&file_reference, name.get_buffer(), s_static_string<256>::k_element_count);
            file_reference_set_name(in_out_file_reference, name.get_string());
        }
        else if (m_id.upload.source == _upload_source_content_item)
        {
            file_reference_add_directory(in_out_file_reference, "content");
            add_file_reference_content_directory_and_name(in_out_file_reference, m_id.upload.container_name);
        }
    }
    else if (m_id.type == _type_download)
    {
        if (m_id.download.target == _download_target_file)
        {
            s_file_reference file_reference;
            s_static_string<256> name;

            file_reference_add_directory(in_out_file_reference, "file");
            file_reference_create_from_path(&file_reference, m_id.download.filename.get_string(), false);
            file_reference_get_filename(&file_reference, name.get_buffer(), s_static_string<256>::k_element_count);
            file_reference_set_name(in_out_file_reference, name.get_string());
        }
        else if (m_id.download.target == _download_target_content_item)
        {
            s_content_item_metadata metadata;
            s_content_item_mini_metadata mini_metadata;
            c_static_string<k_online_file_transfer_container_name_length> container_name;

            file_reference_add_directory(in_out_file_reference, "content");
            online_file_metadata_to_content_item_metadata(&m_id.download.metadata, &metadata);
#line 779
            assert_tag_debug_untracked_jul_11_2011(779, content_item_metadata_valid(&metadata));
            content_item_build_mini_metadata_from_metadata(&mini_metadata, &metadata);
            content_item_build_container_name_from_mini_metadata(&container_name, &mini_metadata);
            add_file_reference_content_directory_and_name(in_out_file_reference, container_name);
        }
    }
}

bool operator<(c_online_file_transfer const & lhs, c_online_file_transfer const & rhs)
{
    bool less_than = false;

    if (lhs.m_id.owner < rhs.m_id.owner)
    {
        less_than = true;
    }
    else if (lhs.m_id.owner == rhs.m_id.owner)
    {
        if (lhs.m_priority > rhs.m_priority)
        {
            less_than = true;
        }
        else if (lhs.m_priority == rhs.m_priority)
        {
            less_than = lhs.m_creation_time < rhs.m_creation_time;
        }
    }

    return less_than;
}

void online_file_transfer_get_root_directory_reference(s_file_reference * out_directory_reference)
{
#line 822
    assert_tag_debug_untracked_jul_11_2011(822, out_directory_reference);
    file_reference_create_from_path(out_directory_reference, "cache1:\\transfers", true);
}

void online_file_transfer_get_records_directory_reference(s_file_reference * out_directory_reference)
{
    online_file_transfer_get_root_directory_reference(out_directory_reference);
    file_reference_add_directory(out_directory_reference, "records");
}

void online_file_transfer_get_temp_directory_reference(s_file_reference * out_directory_reference)
{
    online_file_transfer_get_root_directory_reference(out_directory_reference);
    file_reference_add_directory(out_directory_reference, "temp");
}
