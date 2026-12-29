#ifndef __NETWORK_STORAGE_FILES_H__
#define __NETWORK_STORAGE_FILES_H__
#pragma once

/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cache\security_functions.h"
#include "omaha\game\challenges\challenge_lsp.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\network_banhammer.h"
#include "omaha\networking\logic\network_lsp_dlc.h"
#include "omaha\networking\logic\network_user_messaging.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\logic\storage\network_storage_cache.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_url.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\network_storage_files.h"

/* ---------- constants */

enum e_network_storage_file_state
{
    _network_storage_file_state_none = 0,
    _network_storage_file_state_ready_with_data = 1,
    _network_storage_file_state_ready_no_data = 2,
    _network_storage_file_state_failed = 3,
};

enum e_network_storage_file_type
{
    _network_storage_file_none = 0,
    _network_storage_file_title = 1,
    _network_storage_file_machine = 2,
    _network_storage_file_user = 3,
    k_network_storage_file_type_count = 4,
};

enum e_network_storage_file_update_permission
{
    _network_storage_file_update_permission_always = 0,
    _network_storage_file_update_permission_only_when_allowed = 1,
    k_network_storage_file_update_permission_count = 2,
};

enum e_network_storage_file_flags
{
    _network_storage_file_flag_refresh_pending = 0,
    _network_storage_file_flag_forced_download_pending = 1,
    _network_storage_file_flag_failed_due_to_staleness = 2,
    k_network_storage_file_flags_count = 3,
};

enum e_network_storage_file_machine_flags
{
    _network_storage_file_machine_flag_valid = 0,
    k_network_storage_file_machine_flags_count = 1,
};

enum e_network_storage_title_file
{
    _network_storage_title_file_map_manifest = 0,
    _network_storage_title_file_network_configuration = 1,
    _network_storage_title_file_online_file_manifest = 2,
    _network_storage_title_file_dlc_map_manifest = 3,
    _network_storage_title_file_banhammer_messages = 4,
    _network_storage_title_file_hopper_configurations = 5,
    _network_storage_title_file_hopper_descriptions = 6,
    _network_storage_title_file_hopper_statistics = 7,
    k_network_storage_title_file_count = 8,
};

enum e_network_storage_machine_file
{
    _network_storage_machine_file_machine_file = 0,
    k_network_storage_machine_file_count = 1,
};

enum e_network_storage_user_file
{
    _network_storage_user_file_recent_players = 0,
    _network_storage_user_file_user_file = 1,
    k_network_storage_user_file_count = 2,
};

enum
{
    k_maximum_network_machine_file_size = 9001,
    k_maximum_network_user_file_size = 11029,
};

/* ---------- definitions */

struct s_map_file_manifest_entry
{
    enum
    {
        k_signature_length = 256,
    };
    char signature[k_signature_length];
};

struct s_map_file_manifest
{
    enum
    {
        k_chunk_type = 'mapm',
        k_chunk_major_version = 1,
        k_maximum_number_of_hashed_maps = 128,
    };
    long entry_count;
    s_map_file_manifest_entry entries[k_maximum_number_of_hashed_maps];
};

struct s_online_file_manifest_blf_entry
{
    char cache_key[80]; // 0x00
    s_network_http_request_hash hash; // 0x50
};

struct s_online_file_manifest
{
    enum
    {
        k_chunk_type = 'onfm',
        k_chunk_major_version = 1,
        k_maximum_number_of_hashed_files = 128,
    };
    long entry_count;
    s_online_file_manifest_blf_entry entries[k_maximum_number_of_hashed_files];
};

struct s_online_file_manifest_entry
{
    s_network_storage_cache_key cache_key; // 0x00
    s_network_http_request_hash hash; // 0x54
};

struct s_online_file_manifest_runtime
{
    long entry_count; // 0x00
    s_online_file_manifest_entry entries[128]; // 0x04
};

struct s_network_lsp_dlc_map_manifest
{
    enum
    {
        k_chunk_type = 'dlcd',
        k_chunk_major_version = 1,
        k_maximum_map_count = 16,
    };
    long map_count;
    s_static_array<s_network_lsp_dlc_map, k_maximum_map_count> maps;
};

struct s_files_user_banhammer_single_message
{
    enum
    {
        k_maximum_message_byte_count = 256,
    };
    char message_text[k_maximum_message_byte_count];
};

struct s_files_user_banhammer_messages
{
    enum
    {
        k_chunk_type = 'bhms',
        k_chunk_major_version = 1,
        k_maximum_message_count = 32,
    };
    long message_count;
    s_files_user_banhammer_single_message message_text[k_maximum_message_count];
};

struct s_files_user_recent_players_entry
{
    unsigned short hopper_identifier;
    unsigned char xuid[8];
};

struct s_files_user_recent_players
{
    enum
    {
        k_chunk_type = 'furp',
        k_chunk_major_version = 2,
        k_maximum_recent_players_count = 384,
    };
    long player_count;
    s_files_user_recent_players_entry player_entries[k_maximum_recent_players_count];
};

#pragma pack(push, 2)
struct s_online_population_statistic
{
    unsigned char type;
    unsigned char m_pad_01;
    short identifier;
    long population;
};

struct s_online_population_statistics_blf_chunk
{
    enum
    {
        k_chunk_type = 'mmhs',
        k_chunk_major_version = 4,
    };
    long total_population;
    unsigned char m_pad_04[8];
    short statistic_count;
    s_static_array<s_online_population_statistic, 256> statistics;
};
#pragma pack(pop)

class c_network_storage_file_base
{
public:
    c_network_storage_file_base(void);

    void initialize_title_file(
        char const * description,
        void (*build_url_func)(c_downloader_url *),
        e_network_storage_file_update_permission update_permission,
        unsigned long force_refresh_time_threshold_ms,
        unsigned long force_fail_staleness_time_threshold_ms,
        bool (*can_start_func)(void));

    void initialize_user_file(
        char const * description,
        void (*build_url_func)(c_downloader_url *, unsigned __int64),
        e_network_storage_file_update_permission update_permission,
        unsigned long force_refresh_time_threshold_ms,
        unsigned long force_fail_staleness_time_threshold_ms);

    void initialize_machine_file(
        char const * description,
        void (*build_url_func)(c_downloader_url *, unsigned __int64),
        e_network_storage_file_update_permission update_permission,
        unsigned long force_refresh_time_threshold_ms,
        unsigned long force_fail_staleness_time_threshold_ms);

    void set_force_refresh_time_threshold_ms(unsigned long threshold_ms);
    void set_force_fail_staleness_time_threshold_ms(unsigned long threshold_ms);
    void reset(void);
    void set_forced_download_pending(bool pending);
    void update(unsigned __int64 identifier, c_downloader_url const * url);
    char const * get_description(void) const;
    bool can_start(void) const;
    void build_title_url(c_downloader_url * url) const;
    e_network_storage_file_type get_type(void) const;
    void build_machine_url(unsigned __int64 machine_id, c_downloader_url * url) const;
    void build_user_url(unsigned __int64 user_xuid, c_downloader_url * url) const;
    unsigned long get_time_milliseconds_since_last_successful_download(void) const;

    bool failed(void) const
    {
        return m_state == _network_storage_file_state_failed;
    }

    bool ready_with_data(void) const
    {
        return m_state == _network_storage_file_state_ready_with_data;
    }

    bool ready_no_data(void) const
    {
        return m_state == _network_storage_file_state_ready_no_data;
    }

protected:
    virtual void update_downloader(void) = 0;
    virtual bool data_make_valid(bool data_available) = 0;
    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available) = 0;
    virtual void notify_download_failed(unsigned __int64 identifier) = 0;
    virtual e_download_status get_downloader_status(void) = 0;
    virtual long get_attempt_index(void) const = 0;
    virtual bool set_url(c_downloader_url const * url) = 0;
    virtual void reset_downloader(void) = 0;

private:
    void reset_internal(void);

protected:
    union
    {
        void (*m_build_title_url_func)(c_downloader_url *);
        void (*m_build_user_or_machine_url_func)(c_downloader_url *, unsigned __int64);
    }; // 0x04
    bool (*m_can_start_func)(void); // 0x08
    c_static_string<32> m_description; // 0x0C
    e_network_storage_file_update_permission m_update_permission; // 0x2C
    e_network_storage_file_type m_type; // 0x30
    long m_state; // 0x34
    c_flags<e_network_storage_file_flags, unsigned char, k_network_storage_file_flags_count> m_flags; // 0x38
    long m_last_attempt_index; // 0x3C
    unsigned long m_last_successful_download_time_milliseconds; // 0x40
    unsigned long m_force_refresh_time_threshold_ms; // 0x44
    unsigned long m_force_fail_staleness_time_threshold_ms; // 0x48
};

template<typename t_type>
class c_blf_simple_network_storage_file_without_storage :
    public c_network_storage_file_base
{
protected:
    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available)
    {
        return true;
    }

    virtual void notify_download_failed(unsigned __int64 identifier)
    {
    }

    c_http_blf_simple_downloader<t_type> m_downloader; // 0x4C

private:
    virtual void update_downloader(void)
    {
        m_downloader.update();
    }

    virtual e_download_status get_downloader_status(void)
    {
        return m_downloader.get_data(0, 0);
    }

    virtual bool set_url(c_downloader_url const * url)
    {
        return m_downloader.set_url(url);
    }

    virtual void reset_downloader(void)
    {
        m_downloader.reset();
    }

    virtual long get_attempt_index(void) const
    {
        return m_downloader.get_attempt_index();
    }
};

template<typename t_type>
class c_blf_simple_network_storage_file :
    public c_blf_simple_network_storage_file_without_storage<t_type>
{
public:
    t_type const * get(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(259, ready_with_data());
        return &m_data;
    }

protected:
    virtual bool data_make_valid(bool data_available)
    {
        bool result = false;
        if (data_available)
        {
            t_type const * data = 0;
            this->m_downloader.get_data(&data, 0);
            if (data != 0)
            {
                m_data = *data;
                result = true;
            }
            else
            {
                generate_event(_event_error, "networking:network_storage: c_blf_simple_network_storage_file::data_make_valid failed to get data");
            }
        }
        else
        {
            result = true;
        }
        return result;
    }

    t_type m_data;
};

class c_network_storage_file_online_file_manifest :
    public c_blf_simple_network_storage_file_without_storage<s_online_file_manifest>
{
public:
    s_online_file_manifest_runtime const * get(void) const;

protected:
    virtual bool data_make_valid(bool data_available);

private:
    s_online_file_manifest_runtime m_manifest;
};

template<typename t_type>
class c_network_storage_file_network_configuration :
    public c_blf_simple_network_storage_file<t_type>
{
private:
    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available)
    {
        bool result = false;
        assert_tag_debug_untracked_jul_11_2011(442, data_available);
        result = network_configuration_notify_changed();
        return result;
    }
};

template<typename t_type>
class c_network_storage_dlc_manifest :
    public c_blf_simple_network_storage_file<t_type>
{
private:
    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available)
    {
        bool result = false;
        result = network_lsp_dlc_notify_changed();
        return result;
    }
};

template<typename t_type>
class c_network_storage_file_matchmaking_hopper_configurations :
    public c_blf_simple_network_storage_file<t_type>
{
private:
    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available)
    {
        bool result = false;
        result = multiplayer_game_hopper_notify_hopper_configurations_updated(data_available);
        return result;
    }

    virtual bool data_make_valid(bool data_available)
    {
        bool result = false;
        {
            long raw_size = 0;
            {
                t_type const * raw_data = 0;
                assert_tag_debug_untracked_jul_11_2011(628, data_available);
                this->m_downloader.get_data(&raw_data, &raw_size);
                if (raw_data != 0)
                {
                    c_bitstream bitstream(reinterpret_cast<unsigned char *>(const_cast<t_type *>(raw_data)), raw_size);
                    bitstream.begin_reading();
                    result = multiplayer_game_hopper_decode(&bitstream, &this->m_data);
                    bitstream.finish_reading();
                }
            }
        }
        return result;
    }
};

template<typename t_type>
class c_network_storage_file_matchmaking_hopper_descriptions :
    public c_blf_simple_network_storage_file<t_type>
{
private:
    virtual bool data_make_valid(bool data_available)
    {
        bool result = false;
        {
            long raw_size = 0;
            {
                t_type const * raw_data = 0;
                assert_tag_debug_untracked_jul_11_2011(660, data_available);
                this->m_downloader.get_data(&raw_data, &raw_size);
                if (raw_data != 0)
                {
                    c_bitstream bitstream(reinterpret_cast<unsigned char *>(const_cast<t_type *>(raw_data)), raw_size);
                    bitstream.begin_reading();
                    result = multiplayer_game_hopper_description_decode(&bitstream, &this->m_data);
                    bitstream.finish_reading();
                }
            }
        }
        return result;
    }
};

template<long k_buffer_size>
class c_stored_buffer_network_storage_file :
    public c_network_storage_file_base
{
public:
    c_stored_buffer_network_storage_file(void) :
        c_network_storage_file_base(),
        m_downloader()
    {
        memset(m_data, 0, sizeof(m_data));
        m_buffer_length = 0;
    }

    unsigned char const * get(long * out_buffer_length) const
    {
        assert_tag_debug_untracked_jul_11_2011(418, ready_with_data());
        *out_buffer_length = m_buffer_length;
        return m_data;
    }

protected:
    virtual bool data_make_valid(bool data_available)
    {
        bool result = false;
        if (data_available)
        {
            char const * data = 0;
            long size = 0;
            m_downloader.get_data(&data, &size);
            if (data != 0)
            {
                assert_tag_debug_untracked_jul_11_2011(380, size <= sizeof(m_data));
                memcpy(m_data, data, size);
                m_buffer_length = size;
                result = true;
            }
            else
            {
                generate_event(_event_error, "networking:network_storage: c_stored_buffer_network_storage_file::data_make_valid() failed to get data");
            }
        }
        else
        {
            result = true;
        }
        return result;
    }

    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available)
    {
        return true;
    }

    virtual void notify_download_failed(unsigned __int64 identifier)
    {
    }

    virtual e_download_status get_downloader_status(void)
    {
        return m_downloader.get_data(0, 0);
    }

    unsigned char m_data[k_buffer_size]; // 0x4C
    long m_buffer_length;
    c_http_stored_buffer_downloader<k_buffer_size> m_downloader;

private:
    virtual void update_downloader(void)
    {
        m_downloader.update();
    }

    virtual bool set_url(c_downloader_url const * url)
    {
        return m_downloader.set_url(url);
    }

    virtual void reset_downloader(void)
    {
        m_downloader.reset();
    }

    virtual long get_attempt_index(void) const
    {
        return m_downloader.get_attempt_index();
    }
};

template<long k_buffer_size>
class c_network_storage_file_machine :
    public c_stored_buffer_network_storage_file<k_buffer_size>
{
private:
    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available)
    {
        bool result = false;
        result = network_banhammer_notify_machine_file_updated(data_available);
        return result;
    }

    virtual void notify_download_failed(unsigned __int64 identifier)
    {
        network_banhammer_notify_machine_file_failed(this->get_downloader_status());
    }
};

template<long k_buffer_size>
class c_network_storage_file_user :
    public c_stored_buffer_network_storage_file<k_buffer_size>
{
private:
    virtual bool notify_download_complete(unsigned __int64 identifier, bool data_available)
    {
        bool result = true;
        result = result && network_banhammer_notify_user_file_updated(identifier, data_available);
        result = result && challenges_notify_user_user_file_updated(identifier, data_available);
        result = result && network_user_messaging_notify_user_file_updated(identifier, data_available);
        return result;
    }

    virtual void notify_download_failed(unsigned __int64 identifier)
    {
        network_banhammer_notify_user_file_failed(identifier);
    }
};

template<typename t_type>
class c_network_storage_file_recent_players :
    public c_blf_simple_network_storage_file<t_type>
{
private:
    virtual bool data_make_valid(bool data_available)
    {
        bool result = false;
        result = c_blf_simple_network_storage_file<t_type>::data_make_valid(data_available);
        if (result && data_available)
        {
            if (this->m_data.player_count < 0 || static_cast<unsigned long>(this->m_data.player_count) > t_type::k_maximum_recent_players_count)
            {
                this->m_data.player_count = 0;
            }
        }
        return result;
    }
};

struct s_network_storage_title_files
{
    c_blf_simple_network_storage_file<s_map_file_manifest> map_manifest; // 0x00000
    c_network_storage_file_network_configuration<s_network_configuration> network_configuration; // 0x10F84
    c_network_storage_file_online_file_manifest online_file_manifest; // 0x163A8
    c_network_storage_dlc_manifest<s_network_lsp_dlc_map_manifest> dlc_map_manifest; // 0x1D92C
    c_blf_simple_network_storage_file<s_files_user_banhammer_messages> banhammer_messages; // 0x3D2B0
    c_network_storage_file_matchmaking_hopper_configurations<s_hopper_configuration_table> hopper_configurations; // 0x42238
    c_network_storage_file_matchmaking_hopper_descriptions<s_game_hopper_description_table> hopper_descriptions; // 0x55048
    c_blf_simple_network_storage_file<s_online_population_statistics_blf_chunk> online_population_statistics; // 0x5E3CC
};

struct s_network_storage_machine_files
{
    c_network_storage_file_machine<k_maximum_network_machine_file_size> machine_file;
};

struct s_network_storage_user_files
{
    c_network_storage_file_user<k_maximum_network_user_file_size> user_file; // 0x0000
    c_network_storage_file_recent_players<s_files_user_recent_players> recent_players; // 0x5D10
};

class c_network_storage_title_files :
    public s_network_storage_title_files
{
public:
    void initialize(void);
    void update(void);

    s_static_array<c_network_storage_file_base *, k_network_storage_title_file_count> m_file_interfaces;
};

class c_network_storage_machine_files :
    public s_network_storage_machine_files
{
public:
    void initialize(void);
    void update(void);

    s_static_array<c_network_storage_file_base *, k_network_storage_machine_file_count> m_file_interfaces;
};

class c_network_storage_user_files :
    public s_network_storage_user_files
{
public:
    void initialize(void);
    void update(void);

    s_static_array<c_network_storage_file_base *, k_network_storage_user_file_count> m_file_interfaces;
};

struct s_network_storage_file_user_data :
    public c_network_storage_user_files
{
};

struct s_network_storage_file_machine_data
{
    unsigned __int64 machine_id;
    c_flags<e_network_storage_file_machine_flags, unsigned char, k_network_storage_file_machine_flags_count> flags;
};

class c_network_storage_files_controller_monitor :
    public c_controller_monitor
{
public:
    c_network_storage_files_controller_monitor(void);

    virtual bool controller_should_be_monitored(e_controller_index controller_index, c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags);
    virtual void handle_controller_sign_in(e_controller_index controller_index);
    virtual void handle_controller_sign_out(e_controller_index controller_index);
};

struct s_network_storage_file_globals
{
    c_network_storage_files_controller_monitor controller_monitor;
    s_static_array<s_network_storage_file_user_data, k_number_of_controllers> user_data;
    s_network_storage_file_machine_data machine_data;
    c_network_storage_title_files title_files;
    c_network_storage_machine_files machine_files;
};

/* ---------- prototypes */

extern s_network_storage_title_files * network_storage_files_get_title_files(void);
extern s_network_storage_machine_files * network_storage_files_get_machine_files(void);
extern s_network_storage_user_files * network_storage_files_get_user_files(unsigned __int64 user_xuid);
extern bool create_configuration_file(char const * filename, void const * buffer, long size);

extern void network_storage_files_initialize(void);
extern void network_storage_files_dispose(void);
extern void network_storage_files_update(void);
extern void network_storage_files_display_file_names(void);
extern void network_storage_files_force_download(char const * filename);
extern void network_storage_files_notify_machine_file_requires_download(void);
extern void network_storage_files_notify_user_file_requires_download(e_controller_index controller_index);

extern bool multiplayer_game_hopper_notify_hopper_configurations_updated(bool data_available);

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __NETWORK_STORAGE_FILES_H__
