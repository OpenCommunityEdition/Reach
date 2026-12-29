/* ---------- headers */

#include <new>
#include <string.h>
#include "omaha\networking\logic\storage\network_storage_files.h"
#include "omaha\main\levels.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_lsp_xenon.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\tag_files\files.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\network_storage_files.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern unsigned long system_milliseconds(void);

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline unsigned long network_time_get(void)
{
    unsigned long result;
    if (network_time_globals.clock_paused)
    {
        result = network_time_globals.time;
    }
    else
    {
        result = network_time_get_exact();
    }
    return result;
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

void network_storage_files_initialize_user_files(void);
void network_storage_files_dispose_user_files(void);
void network_storage_files_initialize_user(e_controller_index controller_index);
void network_storage_files_reset_user(e_controller_index controller_index);
void network_storage_files_initialize_machine_files(void);
void network_storage_files_initialize_machine(void);
void network_storage_files_reset_machine(void);
void network_storage_files_initialize_title_files(void);
void network_storage_files_update_user_files(void);
void network_storage_files_register_online_user_notification(void);
void network_storage_files_unregister_online_user_notification(void);
void network_storage_files_update_machine_files(void);
void network_storage_files_update_machine(void);
void network_storage_files_update_title_files(void);
bool network_storage_files_can_start_map_manifest(void);

/* ---------- globals */

s_network_storage_file_globals g_network_storage_file_globals;

/* ---------- public code */

c_network_storage_file_base::c_network_storage_file_base(void)
{
    m_force_refresh_time_threshold_ms = 0;
    m_force_fail_staleness_time_threshold_ms = 0;
    m_update_permission = _network_storage_file_update_permission_always;
    m_type = _network_storage_file_none;
    m_description.set("UNKNOWN");
    m_can_start_func = 0;
    reset_internal();
}

void c_network_storage_file_base::initialize_title_file(
    char const * description,
    void (*build_url_func)(c_downloader_url *),
    e_network_storage_file_update_permission update_permission,
    unsigned long force_refresh_time_threshold_milliseconds,
    unsigned long force_fail_staleness_time_threshold_milliseconds,
    bool (*can_start_func)(void))
{
    assert_tag_debug_untracked_jul_11_2011(135, m_type == _network_storage_file_none);
    if (force_fail_staleness_time_threshold_milliseconds > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(139, force_refresh_time_threshold_milliseconds > 0);
    }
    m_description.set(description);
    m_update_permission = update_permission;
    m_type = _network_storage_file_title;
    m_build_title_url_func = build_url_func;
    m_can_start_func = can_start_func;
    set_force_refresh_time_threshold_ms(force_refresh_time_threshold_milliseconds);
    set_force_fail_staleness_time_threshold_ms(force_fail_staleness_time_threshold_milliseconds);
}

void c_network_storage_file_base::initialize_user_file(
    char const * description,
    void (*build_url_func)(c_downloader_url *, unsigned __int64),
    e_network_storage_file_update_permission update_permission,
    unsigned long force_refresh_time_threshold_milliseconds,
    unsigned long force_fail_staleness_time_threshold_milliseconds)
{
    assert_tag_debug_untracked_jul_11_2011(160, m_type == _network_storage_file_none);
    if (force_fail_staleness_time_threshold_milliseconds > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(164, force_refresh_time_threshold_milliseconds > 0);
    }
    m_description.set(description);
    m_update_permission = update_permission;
    m_type = _network_storage_file_user;
    m_build_user_or_machine_url_func = build_url_func;
    set_force_refresh_time_threshold_ms(force_refresh_time_threshold_milliseconds);
    set_force_fail_staleness_time_threshold_ms(force_fail_staleness_time_threshold_milliseconds);
}

void c_network_storage_file_base::initialize_machine_file(
    char const * description,
    void (*build_url_func)(c_downloader_url *, unsigned __int64),
    e_network_storage_file_update_permission update_permission,
    unsigned long force_refresh_time_threshold_milliseconds,
    unsigned long force_fail_staleness_time_threshold_milliseconds)
{
    assert_tag_debug_untracked_jul_11_2011(184, m_type == _network_storage_file_none);
    if (force_fail_staleness_time_threshold_milliseconds > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(188, force_refresh_time_threshold_milliseconds > 0);
    }
    m_description.set(description);
    m_update_permission = update_permission;
    m_type = _network_storage_file_machine;
    m_build_user_or_machine_url_func = build_url_func;
    set_force_refresh_time_threshold_ms(force_refresh_time_threshold_milliseconds);
    set_force_fail_staleness_time_threshold_ms(force_fail_staleness_time_threshold_milliseconds);
}

void c_network_storage_file_base::set_force_refresh_time_threshold_ms(unsigned long threshold_ms)
{
    m_force_refresh_time_threshold_ms = threshold_ms;
}

void c_network_storage_file_base::set_force_fail_staleness_time_threshold_ms(unsigned long threshold_ms)
{
    m_force_fail_staleness_time_threshold_ms = threshold_ms;
}

void c_network_storage_file_base::reset(void)
{
    reset_internal();
    reset_downloader();
}

void c_network_storage_file_base::set_forced_download_pending(bool pending)
{
    m_flags.set(_network_storage_file_flag_forced_download_pending, pending);
}

void c_network_storage_file_base::update(unsigned __int64 identifier, c_downloader_url const * url)
{
    set_url(url);
    update_downloader();
    if (m_last_attempt_index != get_attempt_index())
    {
        bool allowed_to_update = false;
        m_flags.set(_network_storage_file_flag_refresh_pending, false);
        if (m_update_permission == _network_storage_file_update_permission_always)
        {
            allowed_to_update = true;
        }
        else if (m_update_permission == _network_storage_file_update_permission_only_when_allowed)
        {
            if (network_life_cycle_can_change_network_files())
            {
                allowed_to_update = true;
            }
        }
        if (allowed_to_update)
        {
            e_download_status status = get_downloader_status();
            if (status == _http_download_status_pending)
            {
            }
            else
            {
                bool download_failed = false;
                if (url->download_status_is_success(status))
                {
                    bool data_available = (status == _http_download_status_succeeded);
                    generate_event(_event_message, "networking:network_storage_files: %s download completed, data available=%s", get_description(), data_available ? "YES" : "NO");
                    if (!data_make_valid(data_available))
                    {
                        generate_event(_event_warning, "networking:network_storage_files: %s failed to make data valid", get_description());
                        download_failed = true;
                    }
                    else
                    {
                        if (data_available)
                        {
                            m_state = _network_storage_file_state_ready_with_data;
                        }
                        else
                        {
                            m_state = _network_storage_file_state_ready_no_data;
                        }
                        if (!notify_download_complete(identifier, data_available))
                        {
                            generate_event(_event_warning, "networking:network_storage_files: %s download notification failed", get_description());
                            download_failed = true;
                        }
                        else
                        {
                            m_last_successful_download_time_milliseconds = network_time_get();
                        }
                    }
                }
                else
                {
                    if (m_state != _network_storage_file_state_failed)
                    {
                        generate_event(_event_message, "networking:network_storage_files: %s download failed", get_description());
                    }
                    download_failed = true;
                }
                if (download_failed && m_state != _network_storage_file_state_failed)
                {
                    notify_download_failed(identifier);
                    m_state = _network_storage_file_state_failed;
                }
                m_flags.set(_network_storage_file_flag_failed_due_to_staleness, false);
                m_last_attempt_index = get_attempt_index();
            }
        }
    }
    else if (ready_with_data() || ready_no_data())
    {
        if (!m_flags.test(_network_storage_file_flag_refresh_pending))
        {
            bool should_refresh = false;
            assert_tag_debug_untracked_jul_11_2011(351, !failed());
            if (m_force_refresh_time_threshold_ms != 0 && static_cast<unsigned long>(network_time_since(m_last_successful_download_time_milliseconds)) > m_force_refresh_time_threshold_ms)
            {
                generate_event(_event_message, "networking:network_storage_files: force REFRESHING %s due to time threshold [%d]", get_description(), m_force_refresh_time_threshold_ms);
                should_refresh = true;
            }
            else if (m_flags.test(_network_storage_file_flag_forced_download_pending))
            {
                generate_event(_event_message, "networking:network_storage_files: force REFRESHING %s by request", get_description());
                should_refresh = true;
            }
            if (should_refresh)
            {
                reset_downloader();
                m_flags.set(_network_storage_file_flag_forced_download_pending, false);
                m_flags.set(_network_storage_file_flag_refresh_pending, true);
            }
        }
    }
    if (m_force_fail_staleness_time_threshold_ms != 0 && (ready_with_data() || ready_no_data()))
    {
        bool allowed_to_fail = false;
        assert_tag_debug_untracked_jul_11_2011(385, !failed());
        assert_tag_debug_untracked_jul_11_2011(386, m_last_successful_download_time_milliseconds != 0);
        if (m_update_permission == _network_storage_file_update_permission_always)
        {
            allowed_to_fail = true;
        }
        else if (m_update_permission == _network_storage_file_update_permission_only_when_allowed)
        {
            if (network_life_cycle_can_change_network_files())
            {
                allowed_to_fail = true;
            }
        }
        if (allowed_to_fail && !m_flags.test(_network_storage_file_flag_failed_due_to_staleness))
        {
            if (static_cast<unsigned long>(network_time_since(m_last_successful_download_time_milliseconds)) > m_force_refresh_time_threshold_ms + m_force_fail_staleness_time_threshold_ms)
            {
                generate_event(_event_warning, "networking:network_storage_files: force FAILING %s due to time threshold [%d]", get_description(), m_force_fail_staleness_time_threshold_ms);
                notify_download_failed(identifier);
                m_state = _network_storage_file_state_failed;
                m_flags.set(_network_storage_file_flag_failed_due_to_staleness, true);
            }
        }
    }
}

char const * c_network_storage_file_base::get_description(void) const
{
    return m_description.get_string();
}

bool c_network_storage_file_base::can_start(void) const
{
    return m_can_start_func == 0 || m_can_start_func();
}

void c_network_storage_file_base::build_title_url(c_downloader_url * url) const
{
    assert_tag_debug_untracked_jul_11_2011(424, get_type() == _network_storage_file_title);
    m_build_title_url_func(url);
}

e_network_storage_file_type c_network_storage_file_base::get_type(void) const
{
    return m_type;
}

void c_network_storage_file_base::build_machine_url(unsigned __int64 machine_id, c_downloader_url * url) const
{
    assert_tag_debug_untracked_jul_11_2011(435, get_type() == _network_storage_file_machine);
    m_build_user_or_machine_url_func(url, machine_id);
}

void c_network_storage_file_base::build_user_url(unsigned __int64 user_xuid, c_downloader_url * url) const
{
    assert_tag_debug_untracked_jul_11_2011(446, get_type() == _network_storage_file_user);
    m_build_user_or_machine_url_func(url, user_xuid);
}

unsigned long c_network_storage_file_base::get_time_milliseconds_since_last_successful_download(void) const
{
    assert_tag_debug_untracked_jul_11_2011(456, !failed());
    return network_time_since(m_last_successful_download_time_milliseconds);
}

void c_network_storage_file_base::reset_internal(void)
{
    m_state = _network_storage_file_state_none;
    m_flags.clear();
    m_last_attempt_index = 0;
    m_last_successful_download_time_milliseconds = 0;
}

void c_network_storage_title_files::initialize(void)
{
    long file_index;
    c_network_storage_file_base * null_file = 0;
    m_file_interfaces.set_all(null_file);

    m_file_interfaces[_network_storage_title_file_map_manifest] = &map_manifest;
    m_file_interfaces[_network_storage_title_file_map_manifest]->initialize_title_file(
        "map manifest",
        online_url_make_network_map_signatures,
        _network_storage_file_update_permission_only_when_allowed,
        1000 * get_network_configuration().sub_1B98.m_u32_1B98,
        1000 * get_network_configuration().sub_1B98.m_u32_1B9C,
        network_storage_files_can_start_map_manifest);

    m_file_interfaces[_network_storage_title_file_network_configuration] = &network_configuration;
    m_file_interfaces[_network_storage_title_file_network_configuration]->initialize_title_file(
        "network configuration",
        online_url_make_network_configuration,
        _network_storage_file_update_permission_always,
        0,
        0,
        0);

    m_file_interfaces[_network_storage_title_file_online_file_manifest] = &online_file_manifest;
    m_file_interfaces[_network_storage_title_file_online_file_manifest]->initialize_title_file(
        "file manifest",
        online_url_make_network_manifest,
        _network_storage_file_update_permission_only_when_allowed,
        1000 * get_network_configuration().sub_1B98.m_u32_1BA0,
        1000 * get_network_configuration().sub_1B98.m_u32_1BA4,
        0);

    m_file_interfaces[_network_storage_title_file_dlc_map_manifest] = &dlc_map_manifest;
    m_file_interfaces[_network_storage_title_file_dlc_map_manifest]->initialize_title_file(
        "dlc map manifest",
        online_url_make_dlc_map_manifest,
        _network_storage_file_update_permission_only_when_allowed,
        0,
        0,
        0);

    m_file_interfaces[_network_storage_title_file_banhammer_messages] = &banhammer_messages;
    m_file_interfaces[_network_storage_title_file_banhammer_messages]->initialize_title_file(
        "banhammer messages",
        online_url_make_matchmaking_banhammer_message,
        _network_storage_file_update_permission_always,
        0,
        0,
        0);

    m_file_interfaces[_network_storage_title_file_hopper_configurations] = &hopper_configurations;
    m_file_interfaces[_network_storage_title_file_hopper_configurations]->initialize_title_file(
        "hopper configurations",
        online_url_make_matchmaking_hopper,
        _network_storage_file_update_permission_only_when_allowed,
        0,
        0,
        0);

    m_file_interfaces[_network_storage_title_file_hopper_descriptions] = &hopper_descriptions;
    m_file_interfaces[_network_storage_title_file_hopper_descriptions]->initialize_title_file(
        "hopper descriptions",
        online_url_make_matchmaking_descriptions,
        _network_storage_file_update_permission_only_when_allowed,
        0,
        0,
        0);

    m_file_interfaces[_network_storage_title_file_hopper_statistics] = &online_population_statistics;
    m_file_interfaces[_network_storage_title_file_hopper_statistics]->initialize_title_file(
        "hopper statistics",
        online_url_make_matchmaking_statistics,
        _network_storage_file_update_permission_always,
        1000 * get_network_configuration().sub_1B98.m_u32_1BB8,
        1000 * get_network_configuration().sub_1B98.m_u32_1BBC,
        0);

    for (file_index = 0; file_index < m_file_interfaces.get_count(); file_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(553, m_file_interfaces[file_index]);
    }
}

void c_network_storage_title_files::update(void)
{
    m_file_interfaces[_network_storage_title_file_map_manifest]->set_force_refresh_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1B98);
    m_file_interfaces[_network_storage_title_file_map_manifest]->set_force_fail_staleness_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1B9C);
    m_file_interfaces[_network_storage_title_file_online_file_manifest]->set_force_refresh_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BA0);
    m_file_interfaces[_network_storage_title_file_online_file_manifest]->set_force_fail_staleness_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BA4);
    m_file_interfaces[_network_storage_title_file_hopper_statistics]->set_force_refresh_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BB8);
    m_file_interfaces[_network_storage_title_file_hopper_statistics]->set_force_fail_staleness_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BBC);
}

void c_network_storage_machine_files::initialize(void)
{
    long file_index;
    c_network_storage_file_base * null_file = 0;
    m_file_interfaces.set_all(null_file);

    m_file_interfaces[_network_storage_machine_file_machine_file] = &machine_file;
    m_file_interfaces[_network_storage_machine_file_machine_file]->initialize_machine_file(
        "machine file",
        online_url_make_machine_file,
        _network_storage_file_update_permission_only_when_allowed,
        1000 * get_network_configuration().sub_1B98.m_u32_1BA8,
        1000 * get_network_configuration().sub_1B98.m_u32_1BAC);

    for (file_index = 0; file_index < m_file_interfaces.get_count(); file_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(597, m_file_interfaces[file_index]);
    }
}

void c_network_storage_machine_files::update(void)
{
    m_file_interfaces[_network_storage_machine_file_machine_file]->set_force_refresh_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BA8);
    m_file_interfaces[_network_storage_machine_file_machine_file]->set_force_fail_staleness_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BAC);
}

void c_network_storage_user_files::initialize(void)
{
    long file_index;
    c_network_storage_file_base * null_file = 0;
    m_file_interfaces.set_all(null_file);

    m_file_interfaces[_network_storage_user_file_recent_players] = &recent_players;
    m_file_interfaces[_network_storage_user_file_recent_players]->initialize_user_file(
        "recent players",
        online_url_make_matchmaking_user_recent_players,
        _network_storage_file_update_permission_only_when_allowed,
        0,
        0);

    m_file_interfaces[_network_storage_user_file_user_file] = &user_file;
    m_file_interfaces[_network_storage_user_file_user_file]->initialize_user_file(
        "user file",
        online_url_make_user_file,
        _network_storage_file_update_permission_only_when_allowed,
        1000 * get_network_configuration().sub_1B98.m_u32_1BB0,
        1000 * get_network_configuration().sub_1B98.m_u32_1BB4);

    for (file_index = 0; file_index < m_file_interfaces.get_count(); file_index++)
    {
        assert_tag_debug_untracked_jul_11_2011(639, m_file_interfaces[file_index]);
    }
}

void c_network_storage_user_files::update(void)
{
    m_file_interfaces[_network_storage_user_file_user_file]->set_force_refresh_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BB0);
    m_file_interfaces[_network_storage_user_file_user_file]->set_force_fail_staleness_time_threshold_ms(1000 * get_network_configuration().sub_1B98.m_u32_1BB4);
}

void network_storage_files_initialize(void)
{
    network_storage_files_initialize_user_files();
    network_storage_files_initialize_machine_files();
    network_storage_files_initialize_title_files();
}

void network_storage_files_dispose(void)
{
    network_storage_files_dispose_user_files();
}

void network_storage_files_update(void)
{
    if (online_lsp_service_available())
    {
        network_storage_files_update_user_files();
        network_storage_files_update_machine_files();
        network_storage_files_update_title_files();
    }
}

s_network_storage_title_files * network_storage_files_get_title_files(void)
{
    return &g_network_storage_file_globals.title_files;
}

s_network_storage_machine_files * network_storage_files_get_machine_files(void)
{
    return &g_network_storage_file_globals.machine_files;
}

s_network_storage_user_files * network_storage_files_get_user_files(unsigned __int64 user_xuid)
{
    s_network_storage_user_files * result = 0;
    for (c_enum<e_controller_index, short, k_no_controller, 255> controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        if (g_network_storage_file_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            if (g_network_storage_file_globals.controller_monitor.controller_get_xuid(controller_index) == user_xuid)
            {
                s_network_storage_user_files * user_files = &g_network_storage_file_globals.user_data[controller_index];
                result = user_files;
                break;
            }
        }
    }
    return result;
}

void network_storage_files_display_file_names(void)
{
    generate_event(_event_error, "networking:storage: TITLE FILES");
    for (long file_index = 0; file_index < g_network_storage_file_globals.title_files.m_file_interfaces.get_count(); file_index++)
    {
        generate_event(_event_error, "networking:storage: %s", g_network_storage_file_globals.title_files.m_file_interfaces[file_index]->get_description());
    }

    generate_event(_event_error, "networking:storage: MACHINE FILES");
    for (long file_index = 0; file_index < g_network_storage_file_globals.machine_files.m_file_interfaces.get_count(); file_index++)
    {
        generate_event(_event_error, "networking:storage: %s", g_network_storage_file_globals.machine_files.m_file_interfaces[file_index]->get_description());
    }

    generate_event(_event_error, "networking:storage: USER FILES");
    {
        s_network_storage_file_user_data const * user_data = &g_network_storage_file_globals.user_data[0];
        for (long file_index = 0; file_index < user_data->m_file_interfaces.get_count(); file_index++)
        {
            generate_event(_event_error, "networking:storage: %s", user_data->m_file_interfaces[file_index]->get_description());
        }
    }
}

void network_storage_files_force_download(char const * filename)
{
    for (long file_index = 0; file_index < g_network_storage_file_globals.title_files.m_file_interfaces.get_count(); file_index++)
    {
        c_network_storage_file_base * file = g_network_storage_file_globals.title_files.m_file_interfaces[file_index];
        if (strncmp(filename, file->get_description(), 32) == 0)
        {
            generate_event(_event_error, "networking:storage: marking TITLE file %s as requiring download", file->get_description());
            file->set_forced_download_pending(true);
        }
    }

    for (long file_index = 0; file_index < g_network_storage_file_globals.machine_files.m_file_interfaces.get_count(); file_index++)
    {
        c_network_storage_file_base * file = g_network_storage_file_globals.machine_files.m_file_interfaces[file_index];
        if (strncmp(filename, file->get_description(), 32) == 0)
        {
            generate_event(_event_error, "networking:storage: marking MACHINE file %s as requiring download", file->get_description());
            file->set_forced_download_pending(true);
        }
    }

    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        s_network_storage_file_user_data const & user_data = g_network_storage_file_globals.user_data[controller_index];
        if (g_network_storage_file_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            for (long file_index = 0; file_index < user_data.m_file_interfaces.get_count(); file_index++)
            {
                c_network_storage_file_base * file = user_data.m_file_interfaces[file_index];
                if (strncmp(filename, file->get_description(), 32) == 0)
                {
                    generate_event(_event_error, "networking:storage: marking controller %d file %s as requiring download", controller_index, file->get_description());
                    file->set_forced_download_pending(true);
                }
            }
        }
    }
}

void network_storage_files_notify_machine_file_requires_download(void)
{
    c_network_storage_file_base * machine_file = g_network_storage_file_globals.machine_files.m_file_interfaces[_network_storage_machine_file_machine_file];
    generate_event(_event_message, "networking:storage: we have been notified that the machine file requries a download");
    machine_file->set_forced_download_pending(true);
}

void network_storage_files_notify_user_file_requires_download(e_controller_index controller_index)
{
    if (!g_network_storage_file_globals.controller_monitor.controller_being_monitored(controller_index))
    {
        generate_event(_event_warning, "networking:storage: controller %d is not being monitored, not refreshing user file", controller_index);
    }
    else
    {
        s_network_storage_file_user_data const & user_data = g_network_storage_file_globals.user_data[controller_index];
        c_network_storage_file_base * user_file = user_data.m_file_interfaces[_network_storage_user_file_user_file];
        generate_event(_event_message, "networking:storage: we have been notified that controller %d user file requries a download", controller_index);
        user_file->set_forced_download_pending(true);
    }
}

bool create_configuration_file(char const * filename, void const * file_contents, long file_size)
{
    assert_tag_debug_untracked_jul_11_2011(855, file_size>0);
    assert_tag_debug_untracked_jul_11_2011(856, file_contents);
    s_file_reference file_reference;
    {
        bool success = false;
        file_reference_create_from_path(&file_reference, filename, false);
        file_create_parent_directories_if_not_present(&file_reference);
        if (file_create(&file_reference))
        {
            unsigned long error;
            if (file_open(&file_reference, 2, &error))
            {
                success = file_write(&file_reference, file_size, file_contents);
                if (!file_close(&file_reference))
                {
                    generate_event(_event_warning, "create_configuration_file: unable to close file: %s", filename);
                }
            }
            else
            {
                generate_event(_event_warning, "create_configuration_file: unable to open file: %s", filename);
            }
        }
        else
        {
            generate_event(_event_warning, "create_configuration_file: unable to create file: %s", filename);
        }
        return success;
    }
}

void network_storage_files_initialize_user_files(void)
{
    network_storage_files_register_online_user_notification();
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        network_storage_files_initialize_user(controller_index);
    }
}

void network_storage_files_dispose_user_files(void)
{
    network_storage_files_unregister_online_user_notification();
}

void network_storage_files_initialize_user(e_controller_index controller_index)
{
    s_network_storage_file_user_data * user_data = &g_network_storage_file_globals.user_data[controller_index];
    user_data->initialize();
    network_storage_files_reset_user(controller_index);
}

void network_storage_files_reset_user(e_controller_index controller_index)
{
    for (unsigned long file_index = 0; file_index < k_network_storage_user_file_count; file_index++)
    {
        g_network_storage_file_globals.user_data[controller_index].m_file_interfaces[static_cast<long>(file_index)]->reset();
    }
}

void network_storage_files_initialize_machine_files(void)
{
    network_storage_files_initialize_machine();
}

void network_storage_files_initialize_machine(void)
{
    g_network_storage_file_globals.machine_files.initialize();
    network_storage_files_reset_machine();
}

void network_storage_files_reset_machine(void)
{
    s_network_storage_file_machine_data * machine_data = &g_network_storage_file_globals.machine_data;
    machine_data->flags.clear();
    machine_data->machine_id = 0;
    for (unsigned long file_index = 0; file_index < k_network_storage_machine_file_count; file_index++)
    {
        g_network_storage_file_globals.machine_files.m_file_interfaces[static_cast<long>(file_index)]->reset();
    }
}

void network_storage_files_initialize_title_files(void)
{
    g_network_storage_file_globals.title_files.initialize();
}

void network_storage_files_update_user_files(void)
{
    for (e_controller_index controller_index = first_controller();
        controller_index != k_no_controller;
        controller_index = next_controller(controller_index))
    {
        s_network_storage_file_user_data & user_data = g_network_storage_file_globals.user_data[controller_index];
        user_data.update();
        if (g_network_storage_file_globals.controller_monitor.controller_being_monitored(controller_index))
        {
            for (long file_index = 0; file_index < user_data.m_file_interfaces.get_count(); file_index++)
            {
                c_network_storage_file_base * user_file = user_data.m_file_interfaces[file_index];
                assert_tag_debug_untracked_jul_11_2011(998, user_file->get_type() == _network_storage_file_user);
                {
                    c_downloader_url url;
                    unsigned __int64 user_xuid = g_network_storage_file_globals.controller_monitor.controller_get_xuid(controller_index);
                    user_file->build_user_url(user_xuid, &url);
                    user_file->update(user_xuid, &url);
                }
            }
        }
    }
}

bool c_network_storage_files_controller_monitor::controller_should_be_monitored(
    e_controller_index controller_index,
    c_flags<e_controller_monitor_flags, unsigned char, k_controller_monitor_flags_count> flags)
{
    bool should_monitor = false;
    should_monitor = flags.test(_controller_monitor_signed_in_to_live_bit) && !flags.test(_controller_monitor_guest_bit);
    return should_monitor;
}

void c_network_storage_files_controller_monitor::handle_controller_sign_in(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:storage: controller %d being tracked for user files", controller_index);
}

void c_network_storage_files_controller_monitor::handle_controller_sign_out(e_controller_index controller_index)
{
    generate_event(_event_message, "networking:storage: controller %d no longer being tracked for user files", controller_index);
    network_storage_files_reset_user(controller_index);
}

void network_storage_files_register_online_user_notification(void)
{
    new (&g_network_storage_file_globals.controller_monitor) c_network_storage_files_controller_monitor();
    controller_change_notification_register(&g_network_storage_file_globals.controller_monitor);
}

c_network_storage_files_controller_monitor::c_network_storage_files_controller_monitor(void) :
    c_controller_monitor()
{
}

void network_storage_files_unregister_online_user_notification(void)
{
    bool unregistration_success = controller_change_notification_unregister(&g_network_storage_file_globals.controller_monitor);
    assert_tag_debug_untracked_jul_11_2011(1065, unregistration_success);
}

void network_storage_files_update_machine_files(void)
{
    s_network_storage_file_machine_data * machine_data = &g_network_storage_file_globals.machine_data;
    network_storage_files_update_machine();
    if (machine_data->flags.test(_network_storage_file_machine_flag_valid))
    {
        g_network_storage_file_globals.machine_files.update();
        for (long file_index = 0; file_index < g_network_storage_file_globals.machine_files.m_file_interfaces.get_count(); file_index++)
        {
            c_network_storage_file_base * machine_file = g_network_storage_file_globals.machine_files.m_file_interfaces[file_index];
            assert_tag_debug_untracked_jul_11_2011(1085, machine_file->get_type() == _network_storage_file_machine);
            {
                c_downloader_url url;
                machine_file->build_machine_url(machine_data->machine_id, &url);
                machine_file->update(machine_data->machine_id, &url);
            }
        }
    }
}

void network_storage_files_update_machine(void)
{
    unsigned __int64 machine_id = 0;
    if (transport_secure_address_get_local_secure_machine_id(&machine_id))
    {
        s_network_storage_file_machine_data * machine_data = &g_network_storage_file_globals.machine_data;
        bool should_reset = false;
        {
            bool became_valid = false;
            if (machine_id != g_network_storage_file_globals.machine_data.machine_id)
            {
                should_reset = true;
                became_valid = true;
            }
            if (should_reset)
            {
                network_storage_files_reset_machine();
            }
            if (became_valid)
            {
                machine_data->machine_id = machine_id;
                machine_data->flags.set(_network_storage_file_machine_flag_valid, true);
                generate_event(_event_message, "networking:network_storage_files: machine %I64d is now valid", machine_data->machine_id);
            }
        }
    }
}

void network_storage_files_update_title_files(void)
{
    g_network_storage_file_globals.title_files.update();
    for (long file_index = 0; file_index < g_network_storage_file_globals.title_files.m_file_interfaces.get_count(); file_index++)
    {
        c_network_storage_file_base * title_file = g_network_storage_file_globals.title_files.m_file_interfaces[file_index];
        assert_tag_debug_untracked_jul_11_2011(1144, title_file->get_type() == _network_storage_file_title);
        c_downloader_url url;
        if (title_file->can_start())
        {
            title_file->build_title_url(&url);
            title_file->update(static_cast<unsigned __int64>(-1), &url);
        }
    }
}

bool network_storage_files_can_start_map_manifest(void)
{
    return levels_get_disk_language() != -1;
}

s_online_file_manifest_runtime const * c_network_storage_file_online_file_manifest::get(void) const
{
    assert_tag_debug_untracked_jul_11_2011(1170, ready_with_data());
    return &m_manifest;
}

bool c_network_storage_file_online_file_manifest::data_make_valid(bool data_available)
{
    bool result = false;
    if (data_available)
    {
        s_online_file_manifest const * manifest = 0;
        m_downloader.get_data(&manifest, 0);
        if (manifest != 0)
        {
            m_manifest.entry_count = manifest->entry_count;
            for (long entry_index = 0; entry_index < m_manifest.entry_count; entry_index++)
            {
                m_manifest.entries[entry_index].hash = manifest->entries[entry_index].hash;
                m_manifest.entries[entry_index].cache_key.set(
                    manifest->entries[entry_index].cache_key,
                    sizeof(manifest->entries[entry_index].cache_key));
            }
            result = true;
        }
    }
    else
    {
        result = true;
    }
    return result;
}

s_hopper_configuration_table::s_hopper_configuration_table(void)
{
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
