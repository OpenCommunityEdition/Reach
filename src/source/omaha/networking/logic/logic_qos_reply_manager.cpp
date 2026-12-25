#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\logic_qos_reply_manager.cpp"

/* ---------- headers */

#include "omaha\networking\logic\logic_qos_reply_manager.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\user_interface_networking.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\logic\network_life_cycle.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session.h"
#include "omaha\networking\session\network_session_membership.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\networking\transport\transport_qos.h"
#include "omaha\networking\transport\transport_security.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_logic_qos_reply_manager_globals g_logic_qos_reply_manager_globals;

/* ---------- public code */

void logic_qos_reply_manager_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(162, !g_logic_qos_reply_manager_globals.initialized);
    g_logic_qos_reply_manager_globals.live_service_qos_manager.initialize();
    g_logic_qos_reply_manager_globals.squad_qos_reply_manager.initialize();
    g_logic_qos_reply_manager_globals.posse_qos_reply_manager.initialize();
    g_logic_qos_reply_manager_globals.group_qos_reply_manager.initialize();
    g_logic_qos_reply_manager_globals.initialized = true;
}

void logic_qos_reply_manager_dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(177, g_logic_qos_reply_manager_globals.initialized);
    g_logic_qos_reply_manager_globals.live_service_qos_manager.dispose();
    g_logic_qos_reply_manager_globals.squad_qos_reply_manager.dispose();
    g_logic_qos_reply_manager_globals.posse_qos_reply_manager.dispose();
    g_logic_qos_reply_manager_globals.group_qos_reply_manager.dispose();
    g_logic_qos_reply_manager_globals.initialized = false;
}

void logic_qos_reply_manager_update(void)
{
    assert_tag_debug_untracked_jul_11_2011(192, g_logic_qos_reply_manager_globals.initialized);
    g_logic_qos_reply_manager_globals.live_service_qos_manager.update();
    g_logic_qos_reply_manager_globals.squad_qos_reply_manager.update();
    g_logic_qos_reply_manager_globals.posse_qos_reply_manager.update();
    g_logic_qos_reply_manager_globals.group_qos_reply_manager.update();
}

bool logic_qos_reply_manager_session_data_set_for_group(s_transport_secure_identifier const * session_id)
{
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(207, g_logic_qos_reply_manager_globals.initialized);
    result = g_logic_qos_reply_manager_globals.group_qos_reply_manager.qos_data_set_for_session(session_id);
    return result;
}

void logic_qos_reply_manager_get_status(c_static_string<256> * status)
{
    status->print("QOS - ");
    if (g_logic_qos_reply_manager_globals.initialized)
    {
        status->append("SQUAD - ");
        g_logic_qos_reply_manager_globals.squad_qos_reply_manager.get_status(status);
        status->append(" ");
        status->append("POSSE - ");
        g_logic_qos_reply_manager_globals.posse_qos_reply_manager.get_status(status);
        status->append(" ");
        status->append("GROUP - ");
        g_logic_qos_reply_manager_globals.group_qos_reply_manager.get_status(status);
    }
}

void c_live_service_qos_manager::initialize(void)
{
    m_flags.clear();
    m_live_service_qos_index = NONE;
    m_last_attempt_time = 0;
}

void c_live_service_qos_manager::dispose(void)
{
    if (m_flags.test(_live_service_qos_manager_qos_in_progress_bit))
    {
        transport_qos_delete(m_live_service_qos_index);
        m_live_service_qos_index = NONE;
        m_flags.set(_live_service_qos_manager_qos_in_progress_bit, false);
    }
}

void c_live_service_qos_manager::update(void)
{
    if (!m_flags.test(_live_service_qos_manager_qos_completed_bit)
        && !m_flags.test(_live_service_qos_manager_qos_in_progress_bit)
        && connected_to_live()
        && (m_last_attempt_time == 0 || network_time_since(m_last_attempt_time) >= 2000))
    {
        assert_tag_debug_untracked_jul_11_2011(272, m_live_service_qos_index == NONE);
        m_live_service_qos_index = transport_qos_service_new();
        m_last_attempt_time = network_time_get();
        if (m_live_service_qos_index == NONE)
        {
            generate_event(_event_warning, "networking:logic:qos:live: failed to initiate qos to live");
            m_flags.set(_live_service_qos_manager_qos_failed_bit, true);
        }
        else
        {
            m_flags.set(_live_service_qos_manager_qos_in_progress_bit, true);
        }
    }

    if (m_flags.test(_live_service_qos_manager_qos_in_progress_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(292, !m_flags.test(_live_service_qos_manager_qos_completed_bit));
        assert_tag_debug_untracked_jul_11_2011(293, m_live_service_qos_index != NONE);
        if (transport_qos_is_complete(m_live_service_qos_index))
        {
            if (transport_qos_get_result(m_live_service_qos_index, 0, &m_live_service_qos))
            {
                long test_upstream_bps = (m_live_service_qos.m_upstream_bandwidth_bps * get_network_configuration().sub_17A8.m_u32_17C0) / 100;
                if (get_network_configuration().sub_17A8.m_u8_17BC && test_upstream_bps > m_live_service_qos.m_downstream_bandwidth_bps)
                {
                    long capped_upstream = m_live_service_qos.m_downstream_bandwidth_bps / get_network_configuration().sub_17A8.m_u32_17C4;
                    generate_event(_event_warning, "networking:logic:qos:live: live service qos upstream looks bogus, capping [%d -> %d]", m_live_service_qos.m_upstream_bandwidth_bps, capped_upstream);
                    m_live_service_qos.m_upstream_bandwidth_bps = capped_upstream;
                }
                generate_event(_event_message, "networking:logic:qos:live: probes %d/%d ping min/med %d/%d bw dn/up %.1fkbits/s/%.1fkbits/s NAT type %d",
                    m_live_service_qos.probes_sent,
                    m_live_service_qos.probes_received,
                    m_live_service_qos.ping_msec_minimum,
                    m_live_service_qos.ping_msec_median,
                    static_cast<float>(m_live_service_qos.m_downstream_bandwidth_bps) / 1024.0f,
                    static_cast<float>(m_live_service_qos.m_upstream_bandwidth_bps) / 1024.0f,
                    online_get_nat_type());
                user_interface_network_update_live_service_qos(&m_live_service_qos);
                m_flags.set(_live_service_qos_manager_qos_completed_bit, true);
                m_flags.set(_live_service_qos_manager_qos_failed_bit, false);
            }
            else
            {
                m_flags.set(_live_service_qos_manager_qos_failed_bit, true);
            }
            transport_qos_delete(m_live_service_qos_index);
            m_live_service_qos_index = NONE;
            m_flags.set(_live_service_qos_manager_qos_in_progress_bit, false);
        }
    }
}

inline unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

inline unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

inline long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

inline long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

bool c_live_service_qos_manager::connected_to_live(void)
{
    return online_is_connected_to_live();
}

bool network_qos_original_qos_complete(void)
{
    return g_logic_qos_reply_manager_globals.live_service_qos_manager.original_qos_complete();
}

bool c_live_service_qos_manager::original_qos_complete(void) const
{
    return m_flags.test(_live_service_qos_manager_qos_completed_bit)
        || m_flags.test(_live_service_qos_manager_qos_failed_bit);
}

bool network_qos_get_live_service_qos(s_transport_qos_result * live_service_qos_out)
{
    return g_logic_qos_reply_manager_globals.live_service_qos_manager.get_live_service_qos(live_service_qos_out);
}

bool c_live_service_qos_manager::get_live_service_qos(s_transport_qos_result * live_service_qos_out) const
{
    bool success = false;
    if (m_flags.test(_live_service_qos_manager_qos_completed_bit))
    {
        *live_service_qos_out = m_live_service_qos;
        success = true;
    }
    return success;
}

void c_session_qos_reply_manager::initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(366, !m_initialized);
    m_initialized = true;
}

void c_session_qos_reply_manager::dispose(void)
{
    assert_tag_debug_untracked_jul_11_2011(376, m_initialized);
    m_initialized = false;
}

void c_session_qos_reply_manager::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(388, m_initialized);
    s_transport_secure_identifier session_id;
    if (get_session_id(&session_id))
    {
        if (m_qos_listener_update_timestamp == 0
            || network_time_since(static_cast<unsigned long>(m_qos_listener_update_timestamp)) >= get_network_configuration().sub_05A8.m_u32_05A8)
        {
            e_qos_reply_mode reply_mode = get_qos_reply_mode();
            if (reply_mode == _qos_reply_mode_enabled_with_data)
            {
                s_network_session_status_data qos_status;
                if (sizeof(qos_status) >= 64 || (sizeof(qos_status) % sizeof(unsigned long)) != 0)
                {
                    memset_big_crossplatform_internal(&qos_status, 0, sizeof(qos_status));
                }
                else if (!(pointer_is_aligned(&qos_status, 2) && (sizeof(qos_status) % sizeof(unsigned long)) == 0))
                {
                    memset_big_crossplatform_internal(&qos_status, 0, sizeof(qos_status));
                }
                else
                {
                    unsigned long byte_val;
                    unsigned long fill_word;
                    unsigned long word_count = sizeof(qos_status) / sizeof(unsigned long);
                    byte_val = 0;
                    fill_word = 0;
                    for (unsigned long word_index = 0; word_index < sizeof(qos_status) / sizeof(unsigned long); word_index++)
                    {
                        reinterpret_cast<unsigned long *>(&qos_status)[word_index] = 0;
                    }
                }
                if (!qos_data_available())
                {
                    generate_event(_event_message, "networking:logic:qos: qos data is desired but unavailable");
                }
                else if (!get_qos_data(&qos_status))
                {
                    generate_event(_event_error, "networking:logic:qos: failed to get qos data");
                    reply_mode = _qos_reply_mode_disabled;
                }
                else if (memcmp(&qos_status, &m_saved_qos_status, sizeof(m_saved_qos_status)) != 0)
                {
                    unsigned char reply_block[1020];
                    long reply_block_size_bytes = get_qos_reply_block(&qos_status, sizeof(reply_block), reply_block);
                    if (reply_block_size_bytes > 0)
                    {
                        transport_qos_listener_set_reply_block(&session_id, true, reply_block_size_bytes, reply_block);
                        transport_qos_listener_set_bandwidth_limit(&session_id, true, get_qos_reply_bandwidth_limit());
                        memcpy(&m_saved_qos_status, &qos_status, sizeof(m_saved_qos_status));
                    }
                    else
                    {
                        generate_event(_event_error, "networking:logic:qos: qos reply block in qos status is zero bytes?");
                        reply_mode = _qos_reply_mode_disabled;
                    }
                }
            }

            if (reply_mode == _qos_reply_mode_enabled_no_data)
            {
                transport_qos_listener_set_reply_block(&session_id, true, 0, NULL);
                transport_qos_listener_set_bandwidth_limit(&session_id, true, get_network_configuration().sub_05A8.m_u32_05AC);
                if (sizeof(m_saved_qos_status) >= 64 || (sizeof(m_saved_qos_status) % sizeof(unsigned long)) != 0)
                {
                    memset_big_crossplatform_internal(&m_saved_qos_status, 0, sizeof(m_saved_qos_status));
                }
                else if (!(pointer_is_aligned(&m_saved_qos_status, 2) && (sizeof(m_saved_qos_status) % sizeof(unsigned long)) == 0))
                {
                    memset_big_crossplatform_internal(&m_saved_qos_status, 0, sizeof(m_saved_qos_status));
                }
                else
                {
                    unsigned long byte_val;
                    unsigned long fill_word;
                    unsigned long word_count = sizeof(m_saved_qos_status) / sizeof(unsigned long);
                    byte_val = 0;
                    fill_word = 0;
                    for (unsigned long word_index = 0; word_index < sizeof(m_saved_qos_status) / sizeof(unsigned long); word_index++)
                    {
                        reinterpret_cast<unsigned long *>(&m_saved_qos_status)[word_index] = 0;
                    }
                }
            }
            else if (reply_mode == _qos_reply_mode_disabled)
            {
                transport_qos_listener_set_reply_block(&session_id, false, 0, NULL);
                transport_qos_listener_set_bandwidth_limit(&session_id, false, get_network_configuration().sub_05A8.m_u32_05AC);
                if (sizeof(m_saved_qos_status) >= 64 || (sizeof(m_saved_qos_status) % sizeof(unsigned long)) != 0)
                {
                    memset_big_crossplatform_internal(&m_saved_qos_status, 0, sizeof(m_saved_qos_status));
                }
                else if (!(pointer_is_aligned(&m_saved_qos_status, 2) && (sizeof(m_saved_qos_status) % sizeof(unsigned long)) == 0))
                {
                    memset_big_crossplatform_internal(&m_saved_qos_status, 0, sizeof(m_saved_qos_status));
                }
                else
                {
                    unsigned long byte_val;
                    unsigned long fill_word;
                    unsigned long word_count = sizeof(m_saved_qos_status) / sizeof(unsigned long);
                    byte_val = 0;
                    fill_word = 0;
                    for (unsigned long word_index = 0; word_index < sizeof(m_saved_qos_status) / sizeof(unsigned long); word_index++)
                    {
                        reinterpret_cast<unsigned long *>(&m_saved_qos_status)[word_index] = 0;
                    }
                }
            }
            m_qos_listener_update_timestamp = static_cast<long>(network_time_get());
        }
    }
}

void c_session_qos_reply_manager::get_status(c_static_string<256> * status)
{
    e_qos_reply_mode reply_mode = get_qos_reply_mode();
    switch (reply_mode)
    {
    case _qos_reply_mode_disabled:
        status->append_print("[DIS]");
        break;
    case _qos_reply_mode_enabled_with_data:
        status->append_print("[DATA]");
        break;
    case _qos_reply_mode_enabled_no_data:
        status->append_print("[NO DATA]");
        break;
    }
}

long c_session_qos_reply_manager::get_qos_reply_block(s_network_session_status_data const * qos_status, long max_block_size, unsigned char * block_data)
{
    long reply_block_size = 0;
    c_bitstream reply_bitstream(block_data, max_block_size);
    bool overflowed = false;
    reply_bitstream.begin_writing(1);
    squad_status_encode(&reply_bitstream, qos_status);
    if (reply_bitstream.potentially_overflowed())
    {
        static long warning_count = 0;
        if (warning_count++ < 1)
        {
            generate_event(_event_error, "networking:logic:qos: potential overflow occured encoding qos status : %d bits", reply_bitstream.get_potential_space_used_in_bits());
        }
    }
    overflowed = reply_bitstream.overflowed();
    reply_bitstream.finish_writing(NULL);
    if (!overflowed)
    {
        reply_block_size = (reply_bitstream.get_space_used_in_bits() + CHAR_BITS - 1) / CHAR_BITS;
        if (reply_block_size > 0 && reply_bitstream.begin_consistency_check())
        {
            s_network_session_status_data encoded_cleaned_qos_status = *qos_status;
            s_network_session_status_data decoded_qos_status;
            bool decode_success = false;
            squad_status_clear_for_comparison(&encoded_cleaned_qos_status);
            memset(&decoded_qos_status, 0, sizeof(decoded_qos_status));
            decode_success = squad_status_decode(&reply_bitstream, &decoded_qos_status);
            assert_tag_debug_untracked_jul_11_2011(524, decode_success);
            if (memcmp(&encoded_cleaned_qos_status, &decoded_qos_status, sizeof(encoded_cleaned_qos_status)) != 0)
            {
                for (long qos_byte_index = 0; qos_byte_index < sizeof(encoded_cleaned_qos_status); qos_byte_index++)
                {
                    if (reinterpret_cast<unsigned char const *>(&encoded_cleaned_qos_status)[qos_byte_index] != reinterpret_cast<unsigned char const *>(&decoded_qos_status)[qos_byte_index])
                    {
                        c_static_string<64> debug_string;
                        debug_string.print("qos reply block encoding mismatch [byte index %d]", qos_byte_index);
                        halt_tag_debug_untracked_jul_11_2011(537, debug_string.get_string());
                    }
                }
            }
        }
    }
    else
    {
        generate_event(_event_error, "networking:logic:qos: overflow occured encoding qos status : %d bits", reply_bitstream.get_space_used_in_bits());
    }
    return reply_block_size;
}

bool c_squad_session_qos_reply_manager::get_session_id(s_transport_secure_identifier * session_id_out)
{
    c_network_session * squad_session = NULL;
    bool valid = false;
    if (network_life_cycle_in_squad_session(&squad_session) && squad_session->session_class() != _network_session_class_system_link)
    {
        s_transport_session_description session_description;
        valid = managed_session_get_security_information(squad_session->managed_session_index(), true, &session_description, NULL);
        if (valid)
        {
            memcpy(session_id_out, &session_description.id, sizeof(*session_id_out));
        }
    }
    return valid;
}

e_qos_reply_mode c_squad_session_qos_reply_manager::get_qos_reply_mode(void)
{
    c_network_session * squad_session = NULL;
    e_qos_reply_mode reply_mode = _qos_reply_mode_disabled;
    if (network_life_cycle_in_squad_session(&squad_session) && squad_session->established())
    {
        if (squad_session->is_host())
        {
            reply_mode = _qos_reply_mode_enabled_with_data;
        }
        else
        {
            reply_mode = _qos_reply_mode_enabled_no_data;
        }
    }
    return reply_mode;
}

bool c_squad_session_qos_reply_manager::qos_data_available(void)
{
    c_network_session * squad_session = NULL;
    bool available = false;
    assert_tag_debug_untracked_jul_11_2011(608, get_qos_reply_mode() == _qos_reply_mode_enabled_with_data);
    if (network_life_cycle_in_squad_session(&squad_session)
        && squad_session->established()
        && squad_session->is_host()
        && squad_session->get_session_membership()->all_peers_established())
    {
        available = true;
    }
    return available;
}

long c_squad_session_qos_reply_manager::get_qos_reply_bandwidth_limit(void)
{
    long bandwidth_limit = 0;
    e_life_cycle_state life_cycle_state = network_life_cycle_get_state();
    if (life_cycle_state == _life_cycle_state_in_game)
    {
        bandwidth_limit = get_network_configuration().sub_05B4.m_u32_05B8;
    }
    else
    {
        bandwidth_limit = get_network_configuration().sub_05B4.m_u32_05B4;
    }
    return bandwidth_limit;
}

bool c_squad_session_qos_reply_manager::get_qos_data(s_network_session_status_data * qos_data_out)
{
    bool success = false;
    network_session_qos_status_initialize(qos_data_out);
    success = squad_status_build(qos_data_out, true);
    return success;
}

bool c_posse_session_qos_reply_manager::get_session_id(s_transport_secure_identifier * session_id_out)
{
    c_network_session * posse_session = NULL;
    bool valid = false;
    if (network_life_cycle_in_posse_session(&posse_session) && posse_session->session_class() != _network_session_class_system_link)
    {
        s_transport_session_description session_description;
        valid = managed_session_get_security_information(posse_session->managed_session_index(), true, &session_description, NULL);
        if (valid)
        {
            memcpy(session_id_out, &session_description.id, sizeof(*session_id_out));
        }
    }
    return valid;
}

e_qos_reply_mode c_posse_session_qos_reply_manager::get_qos_reply_mode(void)
{
    c_network_session * posse_session = NULL;
    e_qos_reply_mode reply_mode = _qos_reply_mode_disabled;
    if (network_life_cycle_in_posse_session(&posse_session) && posse_session->established())
    {
        reply_mode = _qos_reply_mode_enabled_no_data;
    }
    return reply_mode;
}

bool c_posse_session_qos_reply_manager::qos_data_available(void)
{
    halt_tag_debug_untracked_jul_11_2011(698, "posse sessions never set qos data");
    return false;
}

long c_posse_session_qos_reply_manager::get_qos_reply_bandwidth_limit(void)
{
    long bandwidth_limit = 0;
    bandwidth_limit = get_network_configuration().sub_05B4.m_u32_05B4;
    return bandwidth_limit;
}

bool c_posse_session_qos_reply_manager::get_qos_data(s_network_session_status_data * qos_data_out)
{
    halt_tag_debug_untracked_jul_11_2011(716, "posse sessions never set qos data");
    return false;
}

bool c_group_session_qos_reply_manager::qos_data_set_for_session(s_transport_secure_identifier const * session_id)
{
    s_transport_secure_identifier current_session_id;
    bool result = false;
    if (get_session_id(&current_session_id)
        && transport_secure_identifier_compare(&current_session_id, session_id)
        && get_qos_reply_mode() == _qos_reply_mode_enabled_with_data)
    {
        s_network_session_status_data qos_status;
        memset(&qos_status, 0, sizeof(qos_status));
        if (qos_data_available()
            && get_qos_data(&qos_status)
            && memcmp(&qos_status, &m_saved_qos_status, sizeof(m_saved_qos_status)) == 0)
        {
            result = true;
        }
    }
    return result;
}

bool c_group_session_qos_reply_manager::get_session_id(s_transport_secure_identifier * session_id_out)
{
    c_network_session * group_session = NULL;
    bool valid = false;
    if (network_life_cycle_in_group_session(&group_session) && group_session->session_class() != _network_session_class_system_link)
    {
        s_transport_session_description session_description;
        valid = managed_session_get_security_information(group_session->managed_session_index(), true, &session_description, NULL);
        if (valid)
        {
            memcpy(session_id_out, &session_description.id, sizeof(*session_id_out));
        }
    }
    return valid;
}

e_qos_reply_mode c_group_session_qos_reply_manager::get_qos_reply_mode(void)
{
    c_network_session * group_session = NULL;
    e_qos_reply_mode reply_mode = _qos_reply_mode_disabled;
    if (network_life_cycle_in_group_session(&group_session) && group_session->established())
    {
        if (group_session->is_host())
        {
            if (network_life_cycle_desires_qos_reply_block_for_group())
            {
                reply_mode = _qos_reply_mode_enabled_with_data;
            }
            else
            {
                reply_mode = _qos_reply_mode_enabled_no_data;
            }
        }
        else
        {
            reply_mode = _qos_reply_mode_enabled_no_data;
        }
    }
    return reply_mode;
}

bool c_group_session_qos_reply_manager::qos_data_available(void)
{
    c_network_session * group_session = NULL;
    bool available = false;
    assert_tag_debug_untracked_jul_11_2011(809, get_qos_reply_mode() == _qos_reply_mode_enabled_with_data);
    if (network_life_cycle_in_group_session(&group_session)
        && group_session->established()
        && group_session->is_host()
        && group_session->get_session_membership()->all_peers_established())
    {
        available = true;
    }
    return available;
}

long c_group_session_qos_reply_manager::get_qos_reply_bandwidth_limit(void)
{
    return get_network_configuration().sub_05BC.m_u32_05BC;
}

bool c_group_session_qos_reply_manager::get_qos_data(s_network_session_status_data * qos_data_out)
{
    bool success = false;
    c_network_session * group_session = NULL;
    network_session_qos_status_initialize(qos_data_out);
    qos_data_out->session_mode = _network_session_qos_status_data_matchmaking;
    if (!network_life_cycle_in_group_session(&group_session))
    {
        generate_event(_event_error, "networking:logic:qos: failed to get group session to build qos status");
    }
    else if (!network_life_cycle_get_matchmaking_gather_party_properties(&qos_data_out->gather_party_properties))
    {
        generate_event(_event_warning, "networking:logic:qos: can't get gather party properties from lifecycle, can't get qos status");
    }
    else
    {
        success = true;
    }
    return success;
}

/* ---------- private code */
