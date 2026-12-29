#ifndef __ONLINE_FILE_TRANSFER_H__
#define __ONLINE_FILE_TRANSFER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_options.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\files\online_file_metadata.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_transfer.h"

/* ---------- constants */

enum
{
    k_online_file_transfer_container_name_length = 43
};

/* ---------- definitions */

struct s_content_item_platform_handle;
struct s_file_reference;

struct s_online_file_transfer_types
{
    enum e_type
    {
        _type_none = -1,
        _type_upload = 0,
        _type_download = 1,
        k_type_count = 2
    };

    enum e_owner
    {
        _owner_none = -1,
        _owner_system = 0,
        _owner_user = 1,
        k_owner_count = 2
    };

    enum e_upload_source
    {
        _upload_source_file = 0,
        _upload_source_content_item = 1,
        k_upload_source_count = 2
    };

    enum e_upload_target
    {
        _upload_target_share = 0,
        _upload_target_recent_screenshots = 1,
        _upload_target_user_image = 2,
        k_upload_target_count = 3
    };

    enum e_download_target
    {
        _download_target_file = 0,
        _download_target_content_item = 1,
        k_download_target_count = 2
    };

    enum e_download_flag
    {
        _download_flag_from_auto_queue = 0,
        k_download_flag_count = 1
    };

    enum e_status
    {
        _status_none = -1,
        _status_pending = 0,
        _status_compressing = 1,
        _status_uploading = 2,
        _status_downloading = 3,
        _status_decompressing = 4,
        _status_complete = 5,
        _status_failed = 6,
        k_status_count = 7
    };

    enum e_flag
    {
        _flag_delete_upload_source_file = 0,
        k_flag_count = 1
    };
};

struct s_online_file_transfer_id :
    public s_online_file_transfer_types
{
    struct s_upload
    {
        c_enum_no_init<e_upload_source, char, 0, k_upload_source_count> source; // 0x0
        c_enum_no_init<e_upload_target, char, 0, k_upload_target_count> target; // 0x1
        unsigned char m_pad_2[6]; // 0x2
        union
        {
            s_static_string<256> filename;
            s_static_string<k_online_file_transfer_container_name_length> container_name;
        }; // 0x8
        s_content_item_metadata metadata; // 0x108
        unsigned __int64 share_id; // 0x3B8
    };

    struct s_download
    {
        unsigned __int64 share_id; // 0x0
        s_online_file_metadata metadata; // 0x8
        c_enum_no_init<e_download_target, char, 0, k_download_target_count> target; // 0x2A0
        c_flags_no_init<e_download_flag, unsigned char, k_download_flag_count> flags; // 0x2A1
        unsigned char m_pad_2A2[6]; // 0x2A2
        s_static_string<256> filename; // 0x2A8
    };

    c_enum_no_init<e_type, char, _type_none, k_type_count> type; // 0x0
    c_enum_no_init<e_owner, char, _owner_none, k_owner_count> owner; // 0x1
    unsigned __int64 user_xuid; // 0x8
    union
    {
        s_upload upload;
        s_download download;
    }; // 0x10
};

class c_online_file_transfer :
    public s_online_file_transfer_types
{
public:
    c_online_file_transfer(void);
    c_online_file_transfer(char const * upload_filename, s_content_item_metadata const * upload_metadata, unsigned __int64 upload_share_id);
    c_online_file_transfer(unsigned __int64 user_xuid, char const * upload_filename);
    c_online_file_transfer(unsigned __int64 user_xuid, char const * upload_filename, s_content_item_metadata const * upload_metadata, unsigned __int64 upload_share_id);
    c_online_file_transfer(unsigned __int64 user_xuid, s_content_item_platform_handle const * upload_content_item_platform_handle, s_content_item_metadata const * upload_metadata, unsigned __int64 upload_share_id);
    c_online_file_transfer(unsigned __int64 user_xuid, s_content_item_platform_handle const * upload_content_item_platform_handle, s_content_item_metadata const * upload_metadata);
    c_online_file_transfer(unsigned __int64 user_xuid, unsigned __int64 download_share_id, s_online_file_metadata const * download_metadata, char const * download_filename);
    c_online_file_transfer(unsigned __int64 user_xuid, unsigned __int64 download_share_id, s_online_file_metadata const * download_metadata);

    bool is_valid(void) const;
    s_online_file_transfer_id const & get_id(void) const
    {
        return m_id;
    }
    bool is_upload(void) const
    {
        return m_id.type == _type_upload;
    }
    bool is_download(void) const
    {
        return m_id.type == _type_download;
    }
    bool is_owner_system(void) const
    {
        return m_id.owner == _owner_system;
    }
    bool is_owner_user(void) const
    {
        return m_id.owner == _owner_user;
    }
    e_type get_type(void) const
    {
        return m_id.type;
    }
    e_status get_status(void) const
    {
        return m_status;
    }
    float get_progress(void) const
    {
        return m_progress;
    }
    unsigned __int64 get_user_xuid(void) const
    {
        return m_id.user_xuid;
    }
    long get_priority(void) const
    {
        return m_priority;
    }
    void set_priority(long priority)
    {
        m_priority = priority;
    }
    bool is_upload_source_file(void) const
    {
#line 337
        assert_tag_debug_untracked_jul_11_2011(337, is_upload());
        return m_id.upload.source == _upload_source_file;
    }
    bool is_upload_source_content_item(void) const
    {
#line 343
        assert_tag_debug_untracked_jul_11_2011(343, is_upload());
        return m_id.upload.source == _upload_source_content_item;
    }
    bool is_download_target_file(void) const
    {
#line 397
        assert_tag_debug_untracked_jul_11_2011(397, is_download());
        return m_id.download.target == _download_target_file;
    }
    unsigned __int64 get_download_file_id(void) const
    {
#line 385
        assert_tag_debug_untracked_jul_11_2011(385, is_download());
        return m_id.download.metadata.general.unique_id;
    }
    void set_status_pending(void)
    {
        assert_tag_debug_untracked_jul_11_2011(435, is_upload() || is_download());
        m_status = _status_pending;
    }
    void set_status_failed(void)
    {
#line 471
        assert_tag_debug_untracked_jul_11_2011(471, is_upload() || is_download());
        m_status = _status_failed;
    }
    e_owner get_owner(void) const
    {
        return m_id.owner;
    }
    bool is_status_uploading(void) const
    {
        return m_status == _status_uploading;
    }
    bool is_status_decompressing(void) const
    {
        return m_status == _status_decompressing;
    }
    bool is_status_complete(void) const
    {
        return m_status == _status_complete;
    }
    bool is_status_failed(void) const
    {
        return m_status == _status_failed;
    }
    bool is_upload_target_share(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(355, is_upload());
        return m_id.upload.target == _upload_target_share;
    }
    bool is_upload_target_recent_screenshots(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(361, is_upload());
        return m_id.upload.target == _upload_target_recent_screenshots;
    }
    bool is_upload_target_user_image(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(367, is_upload());
        return m_id.upload.target == _upload_target_user_image;
    }
    unsigned __int64 get_upload_share_id(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(373, is_upload() && is_upload_target_share());
        return m_id.upload.share_id;
    }
    unsigned __int64 get_download_share_id(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(379, is_download());
        return m_id.download.share_id;
    }
    bool is_download_from_auto_queue(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(409, is_download());
        return m_id.download.flags.test(_download_flag_from_auto_queue);
    }
    unsigned __int64 get_upload_file_id(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(422, is_upload());
        return m_upload_file_id;
    }
    void set_upload_file_id(unsigned __int64 upload_file_id)
    {
        assert_tag_debug_untracked_jul_11_2011(429, is_upload());
        m_upload_file_id = upload_file_id;
    }
    void set_status_compressing(void)
    {
        assert_tag_debug_untracked_jul_11_2011(441, is_upload());
        m_status = _status_compressing;
    }
    void set_status_uploading(void)
    {
        assert_tag_debug_untracked_jul_11_2011(447, is_upload());
        m_status = _status_uploading;
    }
    void set_status_downloading(void)
    {
        assert_tag_debug_untracked_jul_11_2011(453, is_download());
        m_status = _status_downloading;
    }
    void set_status_decompressing(void)
    {
        assert_tag_debug_untracked_jul_11_2011(459, is_download());
        m_status = _status_decompressing;
    }
    void set_status_complete(void)
    {
        assert_tag_debug_untracked_jul_11_2011(465, is_upload() || is_download());
        m_status = _status_complete;
    }
    void set_progress(float progress)
    {
        m_progress = progress;
    }
    bool get_delete_upload_source_file(void) const
    {
#line 485
        assert_tag_debug_untracked_jul_11_2011(485, is_upload());
        return m_flags.test(_flag_delete_upload_source_file);
    }
    void set_delete_upload_source_file(bool delete_source_file);

    void get_upload_source_filename(s_static_string<256> * out_filename) const;
    void get_upload_source_file_reference(s_file_reference * out_file_reference) const;
    void get_upload_source_content_item_container_name(s_static_string<k_online_file_transfer_container_name_length> * out_container_name) const;
    void get_upload_source_content_item_container_name(c_static_string<k_online_file_transfer_container_name_length> * out_container_name) const;
    void get_download_target_file_reference(s_file_reference * out_file_reference) const;
    void get_metadata(s_content_item_metadata * out_metadata) const;
    e_content_item_type get_metadata_type(void) const;
    unsigned long get_metadata_file_size(void) const;
    e_gui_game_mode get_metadata_activity(void) const;
    e_game_mode get_metadata_game_mode(void) const;
    e_game_engine_type get_metadata_game_engine_type(void) const;
    e_map_id get_metadata_map_id(void) const;
    s_content_item_history const * get_creation_history_metadata(void) const;
    s_content_item_history const * get_modification_history_metadata(void) const;
    s_content_item_display_metadata const * get_display_metadata(void) const;
    s_content_item_film_metadata const * get_film_metadata(void) const;
    s_content_item_matchmaking_metadata const * get_matchmaking_metadata(void) const;
    s_content_item_forge_metadata const * get_forge_metadata(void) const;
    s_content_item_campaign_metadata const * get_campaign_metadata(void) const;
    s_content_item_firefight_metadata const * get_firefight_metadata(void) const;
    s_content_item_multiplayer_metadata const * get_multiplayer_metadata(void) const;
    void get_record_file_reference(s_file_reference * out_file_reference) const;
    void get_temp_file_reference(s_file_reference * out_file_reference) const;

    friend bool operator<(c_online_file_transfer const & lhs, c_online_file_transfer const & rhs);

private:
    void initialize_state(void);
    void add_file_reference_directories_and_name(s_file_reference * in_out_file_reference) const;

    s_online_file_transfer_id m_id; // 0x0
    long m_priority; // 0x3D0
    float m_progress; // 0x3D4
    unsigned __int64 m_creation_time; // 0x3D8
    unsigned __int64 m_upload_file_id; // 0x3E0
    c_enum_no_init<e_status, char, _status_none, k_status_count> m_status; // 0x3E8
    c_flags_no_init<e_flag, unsigned char, k_flag_count> m_flags; // 0x3E9
};

/* ---------- prototypes */

extern bool operator==(s_online_file_transfer_id const & lhs, s_online_file_transfer_id const & rhs);
inline bool operator!=(s_online_file_transfer_id const & lhs, s_online_file_transfer_id const & rhs)
{
    return !(lhs == rhs);
}
extern bool operator<(c_online_file_transfer const & lhs, c_online_file_transfer const & rhs);
extern void online_file_transfer_get_root_directory_reference(s_file_reference * out_directory_reference);
extern void online_file_transfer_get_records_directory_reference(s_file_reference * out_directory_reference);
extern void online_file_transfer_get_temp_directory_reference(s_file_reference * out_directory_reference);

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ONLINE_FILE_TRANSFER_H__
