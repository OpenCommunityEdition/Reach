/* ---------- headers */

#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\messages\network_messages_connect.h"
#include "omaha\networking\transport\transport_qos.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\networking\delivery\network_link.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\delivery\network_channel.h"
#include "omaha\networking\messages\network_message_gateway.h"
#include "omaha\networking\transport\transport_address.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\transport\transport_security.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#include <string.h>
#include "omaha\networking\network_time.h"
#include "omaha\networking\messages\network_message_type_collection.h"
#include "omaha\networking\messages\network_message_queue.h"

/* ---------- constants */

enum
{
    _network_channel_transmit_only_bit = 0,
    _network_channel_receive_only_bit = 1,
    _network_channel_voice_only_bit = 2,
    _network_channel_simulation_bit = 3,
};

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\delivery\\network_channel_manager.cpp"

/* ---------- external declarations */

extern unsigned long system_milliseconds(void);
extern void transport_secure_identifier_invalidate(s_transport_secure_identifier * secure_identifier);
extern bool transport_secure_identifier_valid(s_transport_secure_identifier const * secure_identifier);
extern char const * transport_secure_identifier_get_string(s_transport_secure_identifier const * secure_identifier);
extern char const * transport_address_get_string(transport_address const * address);
extern bool transport_address_equivalent(transport_address const * a, transport_address const * b, bool compare_ports);
extern void transport_secure_connection_terminate(transport_address const * address);
extern bool transport_secure_connection_initiate(transport_address const * address);
extern void voice_set_outgoing_channel_count(long a1, long a2);
extern char const * g_owner_type_strings[];
extern char const * g_managed_channel_state_strings[];
extern void * memset_big_crossplatform_internal(void * destination, int c, unsigned int size);
extern void * memcpy_big_crossplatform_internal(void * destination, void const * source, unsigned int size);
extern bool stream_get_status(long channel_index, s_network_managed_channel_status * status);
extern bool transport_secure_address_compare(s_transport_secure_address const * a, s_transport_secure_address const * b);
extern char * transport_secure_address_get_string(s_transport_secure_address const * address);
enum e_transport_secure_connection;
extern e_transport_secure_connection transport_secure_connection_status(transport_address const * address);
extern bool managed_session_is_live(long managed_session_index);
extern bool managed_session_is_master_session(long managed_session_index);
extern void transport_qos_delete(long qos_attempt_index);
extern long abs(long val);
extern void stream_notify_packet_received(long channel_index, long bytes_received);
extern bool stream_is_simulation(long channel_index);
extern bool stream_is_simulation_authority(long channel_index);
extern bool network_configuration_disable_bad_connectivity_anticheating(void);
extern void stream_report_badness(long channel_index, bool a2, char const * reason);
extern void stream_initialize(long channel_index, bool a2, bool a3, bool a4, bool a5, bool a6);
extern bool stream_update_load_bearing_status(long channel_index, bool load_bearing);
extern bool stream_update_synchronous_status(long channel_index, bool synchronous);
extern void stream_update_badness_game_type(long channel_index, bool a2, long a3, long a4);
extern unsigned long network_time_get(void);
extern unsigned long network_time_get_exact(void);
extern long network_time_difference_msec(unsigned long start_time, unsigned long end_time);
extern long stream_manager_get_packet_minimum_game_data_bytes(void);
extern void stream_manager_update_voice_repeater_use(void);
extern void stream_manager_reset_congestion_bandwidth(void);
extern bool stream_manager_is_bandwidth_stable(void);
extern void stream_manager_force_immediate_stream_rebalancing(void);
extern void stream_manager_load_from_core(char const * filename);
extern void stream_manager_set_core_save_period(long period);
extern void stream_manager_save_core_blocking(char const * filename);
extern void stream_manager_prioritize_upload_bandwidth(bool prioritize);
extern bool stream_manager_get_status(s_network_channel_manager_global_status * status);
extern bool stream_manager_get_host_bandwidth_results(s_bandwidth_host_measurement * measurement, e_network_quality_context * context);
extern bool stream_manager_get_client_bandwidth_results(s_bandwidth_client_measurement * measurement, e_network_quality_context * context);
extern void stream_manager_set_estimated_bandwidth(long upstream_bps, float reliability, float congestion_variance, bool a4);
extern void stream_manager_set_online_network_environment(bool online);
extern void stream_manager_set_stream_properties_from_peer(e_network_channel_manager_owner owner, long channel_index, bool a3, long a4, bool a5);
extern void stream_manager_get_upstream_status(long * a1, long * a2, long * a3, long * a4, long * a5, long * a6);
extern void stream_manager_reset_bandwidth(void);
extern bool stream_is_active(long channel_index);
extern void stream_dispose(long channel_index);
extern void stream_manager_quality_statistics_get_reported_badness(bool * a1, bool * a2, bool * a3, bool * a4, e_network_quality_context * context);
enum e_badness_type;
extern void network_bandwidth_record_badness(e_badness_type type, bool a2, long a3, e_network_quality_context context, char const * reason);
extern void stream_manager_update(bool a1);
extern void stream_manager_destroy(void);
extern bool stream_should_send_packet(long channel_index, bool a2, bool a3, bool a4, bool * a5, bool * a6, long * a7, long * a8, long a9, void * a10);
extern void stream_log_status_structure(long channel_index, s_network_managed_channel_status const * status);
extern void stream_notify_packet_sent(long channel_index, long a2, bool a3, long a4, long a5, long a6);
extern void transport_secure_address_extract_identifier(s_transport_secure_address const * secure_address, s_transport_unique_identifier * unique_identifier);
extern char * transport_secure_address_to_string(s_transport_secure_address const * address, char * string, long maximum_count, bool include_online_id, bool include_port);

/* ---------- globals */

long g_network_pretend_latency_msec = 0;
long g_net_debug_channel_to_graph = 0;
static c_network_channel_manager_internal g_channel_manager;

typedef unsigned char byte;

/* ---------- public code */

c_network_window_statistics::c_network_window_statistics(void) :
    m_window_size(0)
{
}

c_network_window_statistics::~c_network_window_statistics(void)
{
}

c_network_channel_manager_internal::c_network_channel_manager_internal(void)
{
    m_link = NULL;
    m_message_types = NULL;
    for (long owner_index = 0; owner_index < 5u; owner_index++)
    {
        m_owners[owner_index].owner = NULL;
        m_owners[owner_index].managed_session_index = NONE;
    }
}

s_managed_channel * c_network_channel_manager_internal::get_managed_channel(e_network_channel_manager_owner owner_type, long channel_index)
{
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(434, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(435, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(438, managed_channel->state>_managed_channel_state_none && managed_channel->state<k_managed_channel_state_count);
    assert_tag_debug_untracked_jul_11_2011(439, managed_channel->owner_flags.test(owner_type));
    return managed_channel;
}

s_managed_channel const * c_network_channel_manager_internal::get_managed_channel(e_network_channel_manager_owner owner_type, long channel_index) const
{
    s_managed_channel const * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(451, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(452, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(455, managed_channel->state>_managed_channel_state_none && managed_channel->state<k_managed_channel_state_count);
    assert_tag_debug_untracked_jul_11_2011(456, managed_channel->owner_flags.test(owner_type));
    return managed_channel;
}

s_managed_channel * c_network_channel_manager_internal::find_managed_channel_by_channel(c_network_channel const * channel) const
{
    s_managed_channel const * managed_channel = reinterpret_cast<s_managed_channel const *>(channel);
    assert_tag_debug_untracked_jul_11_2011(475, managed_channel >= &m_managed_channels[0] && managed_channel <= &m_managed_channels[k_network_maximum_managed_channels-1]);
    assert_tag_debug_untracked_jul_11_2011(478, ((byte *)managed_channel - (byte *)&m_managed_channels[0]) % sizeof(s_managed_channel) == 0);
    return const_cast<s_managed_channel *>(managed_channel);
}

long c_network_channel_manager_internal::find_channel_index_by_managed_channel(s_managed_channel const * managed_channel) const
{
    return static_cast<long>(managed_channel - &m_managed_channels[0]);
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

void voice_set_outgoing_channel_count(long a1, long a2)
{
}

c_secure_connection_owner::c_secure_connection_owner(void)
{
    clear();
}

void c_secure_connection_owner::promote_from_securing_to_secured(void)
{
    assert_tag_debug_untracked_jul_11_2011(4864, is_valid());
    assert_tag_debug_untracked_jul_11_2011(4865, is_securing());
    m_state = _secure_connection_owner_state_secured;
}

void c_secure_connection_owner::clear(void)
{
    m_flags.clear();
    m_state = _secure_connection_owner_state_none;
    memset(&m_address, 0, sizeof(m_address));
    transport_secure_identifier_invalidate(&m_secure_identifier);
}

bool c_secure_connection_owner::is_valid(void) const
{
    return m_flags.test(_secure_connection_owner_valid_bit);
}

bool c_secure_connection_owner::is_secured(void) const
{
    assert_tag_debug_untracked_jul_11_2011(4892, is_valid());
    return m_state == _secure_connection_owner_state_secured;
}

bool c_secure_connection_owner::is_securing(void) const
{
    assert_tag_debug_untracked_jul_11_2011(4900, is_valid());
    return m_state == _secure_connection_owner_state_securing;
}

bool c_secure_connection_owner::is_secured_lost(void) const
{
    assert_tag_debug_untracked_jul_11_2011(4908, is_valid());
    return m_state == _secure_connection_owner_state_lost;
}

void c_secure_connection_owner::get_address(transport_address * address_out) const
{
    assert_tag_debug_untracked_jul_11_2011(4916, is_valid());
    assert_tag_debug_untracked_jul_11_2011(4917, address_out);
    *address_out = m_address;
}

void c_secure_connection_owner::get_secure_identifier(s_transport_secure_identifier * secure_identifier_out) const
{
    assert_tag_debug_untracked_jul_11_2011(4927, is_valid());
    assert_tag_debug_untracked_jul_11_2011(4928, secure_identifier_out);
    assert_tag_debug_untracked_jul_11_2011(4931, transport_secure_identifier_valid(&m_secure_identifier));
    *secure_identifier_out = m_secure_identifier;
}

char const * c_secure_connection_owner::get_address_string(void) const
{
    assert_tag_debug_untracked_jul_11_2011(4941, is_valid());
    return transport_address_get_string(&m_address);
}

c_secure_connection_owner_manager::c_secure_connection_owner_manager(void)
{
    clear();
}

void c_secure_connection_owner_manager::initialize(c_network_message_gateway * gateway)
{
    clear();
    m_message_gateway = gateway;
}

void c_secure_connection_owner_manager::clear(void)
{
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        m_secure_connection_owners[owner_index].clear();
    }
    m_message_gateway = NULL;
}

void c_secure_connection_owner_manager::remove_all_owners(void)
{
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        if (m_secure_connection_owners[owner_index].is_valid())
        {
            remove_owner("removing all owners", static_cast<e_network_channel_manager_owner>(owner_index));
        }
    }
}

bool c_secure_connection_owner_manager::any_owner_exists(void) const
{
    bool result = false;
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        if (m_secure_connection_owners[owner_index].is_valid())
        {
            result = true;
            break;
        }
    }
    return result;
}

bool c_secure_connection_owner_manager::any_owner_secured(void) const
{
    bool result = false;
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        if (m_secure_connection_owners[owner_index].is_valid() && m_secure_connection_owners[owner_index].is_secured())
        {
            result = true;
            break;
        }
    }
    return result;
}

bool c_secure_connection_owner_manager::any_secured_owner_using_address(transport_address const * address) const
{
    bool result = false;
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        if (m_secure_connection_owners[owner_index].is_valid() && m_secure_connection_owners[owner_index].is_secured())
        {
            transport_address owner_address;
            m_secure_connection_owners[owner_index].get_address(&owner_address);
            if (transport_address_equivalent(address, &owner_address, false))
            {
                result = true;
                break;
            }
        }
    }
    return result;
}

bool c_secure_connection_owner_manager::any_owner_securing(void) const
{
    bool result = false;
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        if (m_secure_connection_owners[owner_index].is_valid() && m_secure_connection_owners[owner_index].is_securing())
        {
            result = true;
            break;
        }
    }
    return result;
}

bool c_secure_connection_owner_manager::owner_exists(e_network_channel_manager_owner owner) const
{
    return m_secure_connection_owners[owner].is_valid();
}

c_secure_connection_owner const * c_secure_connection_owner_manager::get_owner(e_network_channel_manager_owner owner) const
{
    assert_tag_debug_untracked_jul_11_2011(5212, m_secure_connection_owners[owner].is_valid());
    return &m_secure_connection_owners[owner];
}

void c_secure_connection_owner_manager::remove_owner(char const * reason, e_network_channel_manager_owner owner)
{
    assert_tag_debug_untracked_jul_11_2011(5083, m_secure_connection_owners[owner].is_valid());
    transport_address address;
    m_secure_connection_owners[owner].get_address(&address);
    s_transport_secure_identifier secure_identifier;
    m_secure_connection_owners[owner].get_secure_identifier(&secure_identifier);
    m_message_gateway->send_pending_messages_to_address(&address);
    transport_secure_connection_terminate(&address);
    m_secure_connection_owners[owner].clear();
    generate_event(
        _event_message,
        "networking:channel_manager:secure_connection_owner_manager: removing owner %d / address %s / id %s [reason %s]",
        owner,
        transport_address_get_string(&address),
        transport_secure_identifier_get_string(&secure_identifier),
        reason);
}

void c_secure_connection_owner::set_valid_and_secured(transport_address const * address, s_transport_secure_identifier const * secure_identifier)
{
    assert_tag_debug_untracked_jul_11_2011(4834, !is_valid());
    set_valid_and_securing(address, secure_identifier);
    transport_secure_connection_initiate(address);
    m_state = _secure_connection_owner_state_secured;
}

void c_secure_connection_owner::set_valid_and_securing(transport_address const * address, s_transport_secure_identifier const * secure_identifier)
{
    assert_tag_debug_untracked_jul_11_2011(4851, !is_valid());
    m_state = _secure_connection_owner_state_securing;
    m_flags.set(_secure_connection_owner_valid_bit, true);
    m_address = *address;
    m_secure_identifier = *secure_identifier;
}

c_network_channel_manager_internal const * get_global_channel_manager_const(void)
{
    return &g_channel_manager;
}

c_network_channel_manager_internal * get_global_channel_manager(void)
{
    return &g_channel_manager;
}

long c_network_channel_manager::get_packet_minimum_game_data_bytes(void)
{
    return stream_manager_get_packet_minimum_game_data_bytes();
}

void c_network_channel_manager_internal::update_voice_repeater_use(void)
{
    stream_manager_update_voice_repeater_use();
}

void c_network_channel_manager::reset_congestion_bandwidth(void)
{
    stream_manager_reset_congestion_bandwidth();
}

bool c_network_channel_manager::is_bandwidth_stable(void) const
{
    return stream_manager_is_bandwidth_stable();
}

void c_network_channel_manager::force_immediate_stream_rebalancing(void)
{
    stream_manager_force_immediate_stream_rebalancing();
}

void stream_manager_load_core(char const * filename)
{
    stream_manager_load_from_core(filename);
}

void stream_manager_save_cores(long period)
{
    stream_manager_set_core_save_period(period);
}

void stream_manager_save_core(char const * filename)
{
    stream_manager_save_core_blocking(filename);
}

void c_network_channel_manager::prioritize_upload_bandwidth(bool prioritize)
{
    stream_manager_prioritize_upload_bandwidth(prioritize);
}

long network_time_since(unsigned long time)
{
    return network_time_difference_msec(time, network_time_get());
}

bool c_network_channel_manager::get_global_status(s_network_channel_manager_global_status * status)
{
    stream_manager_get_status(status);
    return true;
}

bool network_channel_manager_channel_desires_heartbeat(long channel_index)
{
    c_network_channel_manager_internal const * channel_manager = get_global_channel_manager_const();
    return channel_manager->channel_desires_heartbeat(channel_index);
}

bool c_network_channel_manager::get_host_bandwidth_results(s_bandwidth_host_measurement * measurement, e_network_quality_context * context) const
{
    return stream_manager_get_host_bandwidth_results(measurement, context);
}

bool c_network_channel_manager::get_client_bandwidth_results(s_bandwidth_client_measurement * measurement, e_network_quality_context * context) const
{
    return stream_manager_get_client_bandwidth_results(measurement, context);
}

char const * network_channel_manager_get_managed_channel_name(long channel_index)
{
    c_network_channel_manager_internal const * channel_manager = get_global_channel_manager_const();
    return channel_manager->get_managed_channel_name(channel_index);
}

char const * c_network_channel_manager::get_managed_channel_name(long channel_index) const
{
    c_network_channel_manager_internal const * channel_manager = get_global_channel_manager_const();
    return channel_manager->get_managed_channel_name(channel_index);
}

bool network_channel_manager_adjust_packet_size(long a1, long * a2)
{
    get_global_channel_manager();
    return c_network_link::adjust_packet_size(false, a1, a2);
}

void c_network_channel_manager::output_channel_state(c_network_channel const * channel)
{
    long channel_index = find_channel_index_by_channel(channel);
    log_channel_status(channel_index);
}

bool network_channel_manager_get_channel_is_connected(long channel_index)
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    return managed_channel->channel.connected();
}

long network_channel_manager_get_last_packet_slot_timestamp(long channel_index)
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    return managed_channel->last_packet_slot_timestamp;
}

void c_network_channel_manager::set_estimated_bandwidth(long upstream_bps, float reliability, float congestion_variance, bool a4)
{
    stream_manager_set_estimated_bandwidth(upstream_bps, reliability, congestion_variance, a4);
}

long c_network_channel_manager::find_channel_index_by_channel(c_network_channel const * channel) const
{
    c_network_channel_manager_internal const * channel_manager = get_global_channel_manager_const();
    return channel_manager->find_channel_index_by_managed_channel(channel_manager->find_managed_channel_by_channel(channel));
}

void network_channel_manager_set_last_packet_received_timestamp_to_present(long channel_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    managed_channel->last_packet_received_timestamp = network_time_get();
}

void c_network_channel_manager::set_online_network_environment(bool online)
{
    c_network_channel_manager_internal * channel_manager = get_global_channel_manager();
    channel_manager->m_online_network_environment = online;
    stream_manager_set_online_network_environment(online);
}

void c_network_channel_manager::channel_set_properties_from_peer(e_network_channel_manager_owner owner, long channel_index, bool a3, long a4, bool a5)
{
    stream_manager_set_stream_properties_from_peer(owner, channel_index, a3, a4, a5);
}

char const * c_network_channel_manager::get_owner_type_string(e_network_channel_manager_owner owner)
{
    char const * result = "<unknown>";
    if (owner >= 0 && owner < k_network_channel_manager_owner_count)
    {
        result = g_owner_type_strings[owner];
    }
    return result;
}

bool c_network_channel_manager::channel_secure_connection_established(e_network_channel_manager_owner owner, long channel_index) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    return managed_channel->secure_connection_owner_manager.any_owner_secured();
}

void c_network_channel_manager::get_upstream_status(long * a1, long * a2, long * a3, long * a4, long * a5, long * a6) const
{
    stream_manager_get_upstream_status(a1, a2, a3, a4, a5, a6);
}

bool c_network_channel_manager::channel_connected(e_network_channel_manager_owner owner, long channel_index) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    return managed_channel->state == _managed_channel_state_connected;
}

bool c_network_channel_manager::channel_dead(e_network_channel_manager_owner owner, long channel_index) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    return managed_channel->state == _managed_channel_state_dead;
}

void c_network_channel_manager::update_channel_connection_states(void)
{
    c_network_channel_manager_internal * channel_manager = get_global_channel_manager();
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        channel_manager->update_channel_connection_state(channel_index);
    }
}

bool c_network_channel_manager::log_channel_status(long channel_index)
{
    bool status_logged = false;
    s_network_managed_channel_status status;
    if (get_channel_status(channel_index, &status))
    {
        log_channel_status_structure(channel_index, &status);
        status_logged = true;
    }
    return status_logged;
}

void c_network_channel_manager::clear_security_flags(void)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    long channel_index;
    for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        global_channel_manager->m_managed_channels[channel_index].flags.set(_managed_channel_flag_5, false);
    }
}

bool c_network_channel_manager::channel_ever_connected(e_network_channel_manager_owner owner, long channel_index) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    bool has_connected = false;
    switch (managed_channel->state)
    {
    case 7:
    case 8:
    case 9:
        has_connected = true;
        break;
    }
    return has_connected;
}

long c_network_channel_manager::channel_acquire(e_network_channel_manager_owner owner_type, s_transport_secure_address const * address)
{
    c_network_channel_manager_internal * channel_manager = get_global_channel_manager();
    assert_tag_debug_untracked_jul_11_2011(3347, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    return channel_manager->allocate_channel(owner_type, address);
}

c_network_channel * c_network_channel_manager::channel_get_network_channel(e_network_channel_manager_owner owner, long channel_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    assert_tag_debug_untracked_jul_11_2011(3727, managed_channel->channel.allocated());
    return &managed_channel->channel;
}

void c_network_channel_manager::reset_bandwidth(void)
{
    c_network_channel_manager_internal * channel_manager = get_global_channel_manager();
    stream_manager_reset_bandwidth();
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel * managed_channel = &channel_manager->m_managed_channels[channel_index];
        if (managed_channel->state != _managed_channel_state_none && stream_is_active(channel_index))
        {
            stream_dispose(channel_index);
        }
    }
}

void c_network_channel_manager::record_host_badness_at_end_of_bandwidth_tracking(void)
{
    bool host_reported = false;
    bool reported_client = false;
    bool host_bad = false;
    bool client_has_badness = false;
    e_network_quality_context ctx = static_cast<e_network_quality_context>(NONE);
    stream_manager_quality_statistics_get_reported_badness(&host_reported, &reported_client, &host_bad, &client_has_badness, &ctx);
    if (!host_reported && host_bad)
    {
        network_bandwidth_record_badness(static_cast<e_badness_type>(0), false, 1, ctx, "end_of_bandwidth_tracking");
    }
}

void c_network_channel_manager::record_client_badness_at_end_of_bandwidth_tracking(void)
{
    bool host_reported = false;
    bool reported_client = false;
    bool host_bad = false;
    bool client_has_badness = false;
    e_network_quality_context ctx = static_cast<e_network_quality_context>(NONE);
    stream_manager_quality_statistics_get_reported_badness(&host_reported, &reported_client, &host_bad, &client_has_badness, &ctx);
    if (!reported_client && client_has_badness)
    {
        network_bandwidth_record_badness(static_cast<e_badness_type>(1), false, 1, ctx, "end_of_bandwidth_tracking");
    }
}

void c_network_channel_manager::update(void)
{
    c_network_channel_manager_internal * channel_manager = get_global_channel_manager();
    long channel_index;
    for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        if (channel_manager->update_channel_existence(channel_index))
        {
            channel_manager->update_channel_secure_state(channel_index);
            channel_manager->update_channel_connection_state(channel_index);
            channel_manager->update_channel_connection_initiation(channel_index);
            channel_manager->update_channel_timeout(channel_index);
            channel_manager->update_channel_qos(channel_index);
        }
    }
    bool streams_changed = channel_manager->check_stream_channel_connections();
    stream_manager_update(streams_changed);
    channel_manager->update_voice_repeater_use();
    channel_manager->m_time_statistics.add_event(1);
}

void c_network_channel_manager::destroy(void)
{
    c_network_channel_manager_internal * channel_manager = get_global_channel_manager();
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        if (channel_manager->m_managed_channels[channel_index].state != _managed_channel_state_none)
        {
            channel_manager->release_channel(channel_index);
        }
    }
    for (long owner_index = 0; owner_index < 5u; owner_index++)
    {
        channel_manager->m_owners[owner_index].owner = NULL;
        channel_manager->m_owners[owner_index].managed_session_index = NONE;
    }
    channel_manager->m_configuration = NULL;
    channel_manager->m_message_types = NULL;
    channel_manager->m_link = NULL;
    stream_manager_destroy();
}

void c_network_channel_manager::register_owner(e_network_channel_manager_owner owner_type, c_network_channel_owner * owner)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    assert_tag_debug_untracked_jul_11_2011(2588, owner);
    assert_tag_debug_untracked_jul_11_2011(2589, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(2592, global_channel_manager->m_owners[owner_type].owner==NULL);
    global_channel_manager->m_owners[owner_type].owner = owner;
    global_channel_manager->m_owners[owner_type].managed_session_index = NONE;
}

long c_network_channel_manager::channel_find_by_network_channel(e_network_channel_manager_owner owner_type, c_network_channel const * channel) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    long channel_result = NONE;
    assert_tag_debug_untracked_jul_11_2011(3494, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(3495, channel!=NULL);
    s_managed_channel const * managed_channel = global_channel_manager->find_managed_channel_by_channel(channel);
    assert_tag_debug_untracked_jul_11_2011(3498, managed_channel!=NULL);
    if (managed_channel->state != _managed_channel_state_none && managed_channel->owner_flags.test(owner_type))
    {
        channel_result = static_cast<long>(managed_channel - &global_channel_manager->m_managed_channels[0]);
    }
    return channel_result;
}

long c_network_channel_manager::channel_find_by_machine_identifier(e_network_channel_manager_owner owner_type, s_transport_unique_identifier const * remote_identifier) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    long matching_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(3518, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(3519, remote_identifier);
    long channel_index;
    for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel const * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
        if (managed_channel->state != _managed_channel_state_none && managed_channel->owner_flags.test(owner_type))
        {
            s_transport_unique_identifier identifier;
            transport_secure_address_extract_identifier(&managed_channel->secure_address, &identifier);
            if (memcmp(remote_identifier, &identifier, sizeof(identifier)) == 0)
            {
                matching_index = channel_index;
                break;
            }
        }
    }
    return matching_index;
}

void network_channel_manager_get_connection_safe_sequence_range_properties(long channel_index, long * out_range, long * out_remaining)
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    *out_range = managed_channel->channel.get_connection_safe_sequence_range();
    *out_remaining = managed_channel->channel.get_connection_safe_sequence_range_remaining();
}

void c_network_channel_manager::channel_log_message_queue_state(long channel_index, bool enabled)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    c_network_channel * channel = &managed_channel->channel;
    if (channel->allocated())
    {
        channel->set_message_send_logging_enabled(_network_channel_message_queue_reliable, enabled);
    }
}

bool c_network_channel_manager::channel_should_send_packet(c_network_channel const * channel, bool a2, bool a3, bool a4, bool * a5, bool * a6, long * a7, long * a8, long a9, void * a10)
{
    long channel_index = find_channel_index_by_channel(channel);
    return stream_should_send_packet(channel_index, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

void c_network_channel_manager::log_channel_status_structure(long channel_index, s_network_managed_channel_status const * status)
{
    assert_tag_debug_untracked_jul_11_2011(4655, status);
    stream_log_status_structure(channel_index, status);
}

void network_channel_manager_get_managed_channel_rtt(long channel_index, s_channel_rtt_information * out_rtt)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    out_rtt->average_rtt = managed_channel->rtt_average;
    out_rtt->rtt_deviation = managed_channel->rtt_deviation;
    out_rtt->rtt_field_0C = &managed_channel->rtt_field_1EDC;
    out_rtt->rtt_field_10 = &managed_channel->rtt_field_1EE0;
    out_rtt->rtt_field_08 = managed_channel->rtt_field_1EE4;
}

void network_channel_manager_get_managed_channel_statistics(long channel_index, s_channel_statistics * out_stats)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    out_stats->stats_3 = &managed_channel->stats_3;
    out_stats->stats_4 = &managed_channel->stats_4;
    out_stats->stats_5 = &managed_channel->stats_5;
    out_stats->stats_0 = &managed_channel->stats_0;
    out_stats->stats_2 = &managed_channel->stats_2;
}

void network_channel_manager_set_last_packet_slot_timestamp(long channel_index, long timestamp)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(2396, managed_channel->state!=_managed_channel_state_none);
    managed_channel->last_packet_slot_timestamp = timestamp;
}

void network_channel_manager_set_channel_message_queue_send_count(long channel_index, long count)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(2417, managed_channel->state!=_managed_channel_state_none);
    managed_channel->channel.set_message_queue_fragment_send_count(count);
}

c_network_channel const * c_network_channel_manager::channel_get_network_channel_const(e_network_channel_manager_owner owner, long channel_index) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    assert_tag_debug_untracked_jul_11_2011(3738, managed_channel->channel.allocated());
    return &managed_channel->channel;
}

bool c_network_channel_manager::are_all_channels_empty(void) const
{
    long channel_index;
    bool result;
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    result = true;
    for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel const * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
        if (managed_channel->state != _managed_channel_state_none && !managed_channel->channel.is_empty())
        {
            result = false;
            break;
        }
    }
    return result;
}

bool network_channel_manager_channel_message_queue_has_delayed_fragments(long channel_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(2431, managed_channel->state!=_managed_channel_state_none);
    result = managed_channel->channel.message_queues_have_delayed_fragments();
    return result;
}

void c_network_channel_manager::channel_get_secure_address(e_network_channel_manager_owner owner, long channel_index, s_transport_secure_address * secure_address) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    assert_tag_debug_untracked_jul_11_2011(3713, secure_address);
    *secure_address = managed_channel->secure_address;
}

void c_network_channel_manager::channel_initiate_connection(e_network_channel_manager_owner owner, long channel_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    if (managed_channel->state == _managed_channel_state_dead)
    {
        global_channel_manager->change_managed_channel_state(channel_index, _managed_channel_state_connecting);
        managed_channel->attempt_index = 0;
    }
    managed_channel->flags.set(_managed_channel_flag_0, true);
    global_channel_manager->update_channel_secure_state(channel_index);
    global_channel_manager->update_channel_connection_state(channel_index);
    global_channel_manager->update_channel_connection_initiation(channel_index);
}

void c_network_channel_manager::channel_set_remote_host_name(e_network_channel_manager_owner owner, long channel_index, char const * name)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    c_network_channel * channel = &managed_channel->channel;
    assert_tag_debug_untracked_jul_11_2011(3975, channel->allocated());
    channel->set_remote_host_name(name);
}

void c_network_channel_manager::destroy_channels(void)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    long index;
    for (index = 0; index < k_network_maximum_managed_channels; index++)
    {
        s_managed_channel * entry = &global_channel_manager->m_managed_channels[index];
        if (entry->state != _managed_channel_state_none)
        {
            c_network_channel * channel = &entry->channel;
            if (!channel->closed())
            {
                channel->close(static_cast<e_network_channel_closure_reason>(3));
                global_channel_manager->update_channel_connection_state(index);
            }
            channel->deallocate();
        }
    }
}

long c_network_channel_manager::get_latency_to_simulation_authority(void) const
{
    c_network_channel_manager_internal const * manager = get_global_channel_manager_const();
    long latency = NONE;
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel const * managed_channel = &manager->m_managed_channels[channel_index];
        if (managed_channel->state != _managed_channel_state_none &&
            managed_channel->channel.simulation_attached() &&
            !managed_channel->channel.simulation_is_authority())
        {
            latency = static_cast<long>(managed_channel->rtt_average);
            break;
        }
    }
    return latency;
}

void c_network_channel_manager::verify_no_channels_are_allocated(void)
{
    c_network_channel_manager_internal * channel_manager = get_global_channel_manager();
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel * managed_channel = &channel_manager->m_managed_channels[channel_index];
        if (managed_channel->state != _managed_channel_state_none)
        {
            assert_tag_debug_untracked_jul_11_2011(3393, !managed_channel->channel.allocated());
        }
    }
}

long c_network_channel_manager::owner_channel_iterate(e_network_channel_manager_owner owner, long channel_index) const
{
    long channel_result;
    long index;
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    channel_result = NONE;
    index = (channel_index < 0) ? 0 : (channel_index + 1);
    while (index < k_network_maximum_managed_channels)
    {
        if (global_channel_manager->m_managed_channels[index].state != _managed_channel_state_none &&
            global_channel_manager->m_managed_channels[index].owner_flags.test(owner))
        {
            channel_result = index;
            break;
        }
        index++;
    }
    return channel_result;
}

void c_network_channel_manager::notify_channel_packet_sent(c_network_channel const * channel, long a2, long bytes_sent, bool a4, long a5, long a6, long a7)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    assert_tag_debug_untracked_jul_11_2011(4417, channel);
    s_managed_channel * managed_channel = global_channel_manager->find_managed_channel_by_channel(channel);
    managed_channel->stats_2.add_event(bytes_sent);
    stream_notify_packet_sent(find_channel_index_by_channel(channel), bytes_sent, a4, a5, a6, a7);
}

bool c_network_channel_manager::channel_get_last_receive_activity(e_network_channel_manager_owner owner, long channel_index, unsigned long * activity_time) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    c_network_channel const * channel = &managed_channel->channel;
    bool has_activity = false;
    assert_tag_debug_untracked_jul_11_2011(3689, channel->allocated());
    if (!channel->closed())
    {
        if (activity_time != NULL)
        {
            *activity_time = channel->last_activity_time(static_cast<e_network_channel_activity>(3));
        }
        has_activity = true;
    }
    return has_activity;
}

void c_network_channel_manager_internal::clear_undesired_connection_timers(long channel_index)
{
    assert_tag_debug_untracked_jul_11_2011(1595, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(1598, managed_channel->state!=_managed_channel_state_none);
    managed_channel->undesired_connection_timer_0 = 0;
    managed_channel->undesired_connection_timer_1 = 0;
}

void c_network_channel_manager::recreate_channels(void)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    long index;
    for (index = 0; index < k_network_maximum_managed_channels; index++)
    {
        s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[index];
        if (managed_channel->state != _managed_channel_state_none)
        {
            unsigned long const channel_flags = FLAG(_network_channel_flag_simulation_bit);
            char name[256];
            transport_secure_address_to_string(&managed_channel->secure_address, name, sizeof(name), false, false);
            managed_channel->channel.allocate(
                channel_flags,
                name,
                global_channel_manager->m_link,
                this,
                global_channel_manager->m_message_gateway,
                global_channel_manager->m_message_handler,
                global_channel_manager->m_message_types,
                reinterpret_cast<s_channel_configuration const *>(&get_network_configuration().sub_1750_group.sub_1750));
            global_channel_manager->update_channel_secure_state(index);
            global_channel_manager->update_channel_connection_state(index);
            global_channel_manager->update_channel_connection_initiation(index);
        }
    }
}

void c_secure_connection_owner_manager::update(s_transport_secure_address const * secure_address)
{
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        if (m_secure_connection_owners[owner_index].is_valid())
        {
            m_secure_connection_owners[owner_index].update(secure_address);
            if (network_globals.m_channel_manager_tear_down_secure_connection_early &&
                !m_secure_connection_owners[owner_index].is_secured() &&
                !m_secure_connection_owners[owner_index].is_securing())
            {
                remove_owner("not secured or securing", static_cast<e_network_channel_manager_owner>(owner_index));
            }
        }
    }
}

bool c_network_channel_manager::channel_get_qos_result(e_network_channel_manager_owner owner, long channel_index, bool * out_has_result, s_transport_qos_result * out_result) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner, channel_index);
    bool qos_complete = false;
    bool qos_result_valid = false;
    if (managed_channel->flags.test(_managed_channel_flag_3))
    {
        qos_complete = true;
        if (managed_channel->flags.test(_managed_channel_flag_4))
        {
            *out_result = managed_channel->qos_result;
            qos_result_valid = true;
        }
    }
    *out_has_result = qos_result_valid;
    return qos_complete;
}

void net_disconnect_and_reconnect_all_channels(void)
{
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel * managed_channel = &get_global_channel_manager()->m_managed_channels[channel_index];
        c_network_channel * channel = &managed_channel->channel;
        switch (managed_channel->state)
        {
        case _managed_channel_state_connected:
            generate_event(
                _event_message,
                "networking:channel_manager:connect: closing channel '%s' due to managed channel reset",
                channel->get_name());
            channel->close(_network_channel_closure_reason_6);
            break;
        }
    }
}

void c_network_channel_manager::update_owner(e_network_channel_manager_owner owner_type, long managed_session_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    assert_tag_debug_untracked_jul_11_2011(2606, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(2607, global_channel_manager->m_owners[owner_type].owner!=NULL);
    assert_tag_debug_untracked_jul_11_2011(2608, global_channel_manager->m_owners[owner_type].managed_session_index==NONE || managed_session_index==NONE);
    global_channel_manager->m_owners[owner_type].managed_session_index = managed_session_index;
}

void c_network_channel_manager::deregister_owner(e_network_channel_manager_owner owner_type, c_network_channel_owner const * owner)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    assert_tag_debug_untracked_jul_11_2011(2620, owner);
    assert_tag_debug_untracked_jul_11_2011(2621, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        if (global_channel_manager->m_managed_channels[channel_index].state != _managed_channel_state_none)
        {
            assert_tag_debug_untracked_jul_11_2011(2634, !global_channel_manager->m_managed_channels[channel_index].owner_flags.test(owner_type));
        }
    }
    assert_tag_debug_untracked_jul_11_2011(2641, global_channel_manager->m_owners[owner_type].owner==owner);
    global_channel_manager->m_owners[owner_type].owner = NULL;
    global_channel_manager->m_owners[owner_type].managed_session_index = NONE;
}

void c_network_channel_manager::channel_release(e_network_channel_manager_owner owner_type, long channel_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(3361, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(3362, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(3365, global_channel_manager->m_owners[owner_type].owner != NULL);
    assert_tag_debug_untracked_jul_11_2011(3366, managed_channel->owner_flags.test(owner_type));
    managed_channel->owner_flags.set(owner_type, false);
}

c_network_channel * c_network_channel_manager::channel_iterate(c_network_channel const * channel)
{
    c_network_channel * next_channel;
    s_managed_channel * managed_channel;
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    next_channel = NULL;
    managed_channel = (channel == NULL) ? &global_channel_manager->m_managed_channels[0] : (global_channel_manager->find_managed_channel_by_channel(channel) + 1);
    while (managed_channel <= &global_channel_manager->m_managed_channels[k_network_maximum_managed_channels - 1])
    {
        if (managed_channel->state != _managed_channel_state_none)
        {
            assert_tag_debug_untracked_jul_11_2011(3417, managed_channel->channel.allocated());
            next_channel = &managed_channel->channel;
            break;
        }
        managed_channel++;
    }
    return next_channel;
}

long c_network_channel_manager::channel_find_by_network_address(e_network_channel_manager_owner owner_type, s_transport_secure_address const * remote_address)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    long channel_index;
    long found_index;
    found_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(3462, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(3463, remote_address);
    for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
        if (managed_channel->state != _managed_channel_state_none &&
            managed_channel->owner_flags.test(owner_type) &&
            transport_secure_address_compare(&managed_channel->secure_address, remote_address))
        {
            found_index = channel_index;
            break;
        }
    }
    return found_index;
}

bool c_network_channel_manager::channel_currently_alive(e_network_channel_manager_owner owner_type, long channel_index) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner_type, channel_index);
    c_network_channel const * channel = &managed_channel->channel;
    bool currently_alive = false;
    assert_tag_debug_untracked_jul_11_2011(3588, channel->allocated());
    if (channel->connected())
    {
        long time_since_receive = network_time_since(channel->last_activity_time(static_cast<e_network_channel_activity>(1)));
        long time_since_send = network_time_since(channel->last_activity_time(static_cast<e_network_channel_activity>(4)));
        if (time_since_receive < global_channel_manager->m_configuration->alive_timeout_0 &&
            time_since_send >= global_channel_manager->m_configuration->alive_timeout_1)
        {
            currently_alive = false;
        }
        else
        {
            currently_alive = true;
        }
    }
    return currently_alive;
}

bool c_network_channel_manager::channel_backlogged(e_network_channel_manager_owner owner_type, long channel_index, e_network_message_type message_type, bool low_priority) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = global_channel_manager->get_managed_channel(owner_type, channel_index);
    c_network_channel const * channel = &managed_channel->channel;
    bool backlogged = false;
    assert_tag_debug_untracked_jul_11_2011(3754, channel->allocated());
    if (channel->connected())
    {
        e_network_channel_message_queue queue = low_priority ? _network_channel_message_queue_low_priority : _network_channel_message_queue_reliable;
        float threshold = 0.25f;
        if (managed_channel->message_queue_flags[queue].test(static_cast<long>(message_type)))
        {
            threshold = 0.75f;
        }
        if (queue == _network_channel_message_queue_low_priority)
        {
            threshold = 0.75f;
        }
        backlogged = static_cast<float>(channel->get_message_space_available(queue)) <
            threshold * static_cast<float>(channel->get_message_space_maximum_size_bytes(queue));
    }
    return backlogged;
}

void c_network_channel_manager::channel_get_bandwidth_events(e_network_channel_manager_owner owner_type, long channel_index, long bandwidth_event_type_count, long * bandwidth_event_counters) const
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner_type, channel_index);
    assert_tag_debug_untracked_jul_11_2011(3796, bandwidth_event_type_count==NUMBEROF(managed_channel->bandwidth_event_counters));
    assert_tag_debug_untracked_jul_11_2011(3797, bandwidth_event_counters);
    if (sizeof(managed_channel->bandwidth_event_counters) > 32 || (sizeof(managed_channel->bandwidth_event_counters) % 4 != 0))
    {
        memcpy_big_crossplatform_internal(bandwidth_event_counters, managed_channel->bandwidth_event_counters, sizeof(managed_channel->bandwidth_event_counters));
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(3802, pointer_is_aligned(bandwidth_event_counters, 2));
        assert_tag_debug_untracked_jul_11_2011(3802, pointer_is_aligned(managed_channel->bandwidth_event_counters, 2));
        if (!(pointer_is_aligned(bandwidth_event_counters, 2) && pointer_is_aligned(managed_channel->bandwidth_event_counters, 2) && (sizeof(managed_channel->bandwidth_event_counters) % sizeof(unsigned long)) == 0))
        {
            static volatile long x_event_category_index = -1;
            s_event_properties properties = { _event_error, 0, x_event_category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(
                    &properties,
                    "memory: memcpy_fast (or a variant) has been called with at least one unaligned parameter (%s, %d, 0x%x, 0x%x, 0x%x).  Falling back on memcpy.",
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    3802,
                    bandwidth_event_counters,
                    managed_channel->bandwidth_event_counters,
                    sizeof(managed_channel->bandwidth_event_counters));
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &x_event_category_index);
                }
            }
            if (sizeof(managed_channel->bandwidth_event_counters) > 32)
            {
                memcpy_big_crossplatform_internal(bandwidth_event_counters, managed_channel->bandwidth_event_counters, sizeof(managed_channel->bandwidth_event_counters));
            }
            else
            {
                memcpy(bandwidth_event_counters, managed_channel->bandwidth_event_counters, sizeof(managed_channel->bandwidth_event_counters));
            }
        }
        else
        {
            unsigned long word_count = sizeof(managed_channel->bandwidth_event_counters) / sizeof(unsigned long);
            for (unsigned long word_index = 0; word_index < sizeof(managed_channel->bandwidth_event_counters) / sizeof(unsigned long); word_index++)
            {
                reinterpret_cast<unsigned long *>(bandwidth_event_counters)[word_index] =
                    reinterpret_cast<unsigned long const *>(managed_channel->bandwidth_event_counters)[word_index];
            }
        }
    }
}

void c_network_channel_manager_internal::release_channel(long channel_index)
{
    assert_tag_debug_untracked_jul_11_2011(669, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(672, managed_channel->state!=_managed_channel_state_none);
    if (stream_is_active(channel_index))
    {
        stream_dispose(channel_index);
    }
    discard_secure_connection(channel_index, false, static_cast<e_network_channel_closure_reason>(14));
    if (managed_channel->channel.allocated())
    {
        managed_channel->channel.deallocate();
    }
    if (managed_channel->qos_attempt_index != NONE)
    {
        transport_qos_delete(managed_channel->qos_attempt_index);
        managed_channel->qos_attempt_index = NONE;
    }
    clear_channel(channel_index);
}

void c_network_channel_manager::channel_reset_security(e_network_channel_manager_owner owner_type, long channel_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner_type, channel_index);
    c_network_channel * channel = &managed_channel->channel;
    assert_tag_debug_untracked_jul_11_2011(4061, channel->allocated());
    if (!channel->closed())
    {
        generate_event(
            _event_message,
            "networking:channel_manager:connect: closing channel '%s' due to managed channel security reset",
            managed_channel->channel.get_name());
        global_channel_manager->discard_secure_connection(channel_index, false, static_cast<e_network_channel_closure_reason>(18));
        managed_channel->flags.set(static_cast<e_managed_channel_flags>(2), false);
    }
}

void c_network_channel_manager::notify_channel_packet_received(c_network_channel const * channel, long bytes_received)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->find_managed_channel_by_channel(channel);
    managed_channel->stats_0.add_event(bytes_received);
    if (managed_channel->last_packet_received_timestamp != NONE)
    {
        long elapsed = network_time_since(managed_channel->last_packet_received_timestamp);
        long delta = static_cast<long>(static_cast<float>(elapsed) - managed_channel->rtt_field_1EE4);
        managed_channel->rtt_field_1EE4 += static_cast<float>(delta) * 0.25f;
        managed_channel->rtt_field_1EE8 += (static_cast<float>(abs(delta)) - managed_channel->rtt_field_1EE8) * 0.05f;
    }
    managed_channel->last_packet_received_timestamp = network_time_get();
    stream_notify_packet_received(find_channel_index_by_channel(channel), bytes_received);
}

extern bool pointer_is_aligned(void const * pointer, long alignment_bits);

bool c_network_channel_manager::get_channel_status(long channel_index, s_network_managed_channel_status * status)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    bool result = false;
    assert_tag_debug_untracked_jul_11_2011(4601, status);
    if (sizeof(*status) > 32 || (sizeof(*status) % 4 != 0))
    {
        memset_big_crossplatform_internal(status, 0, sizeof(*status));
    }
    else if (!pointer_is_aligned(status, 2) || (sizeof(*status) % 4 != 0))
    {
        memset_big_crossplatform_internal(status, 0, sizeof(*status));
    }
    else
    {
        unsigned long word_count = sizeof(*status) / sizeof(unsigned long);
        unsigned long byte_val = 0;
        unsigned long fill_word = 0;
        for (unsigned long word_index = 0; word_index < sizeof(*status) / sizeof(unsigned long); word_index++)
        {
            reinterpret_cast<unsigned long *>(status)[word_index] = 0;
        }
    }
    if (channel_index >= 0 && channel_index < k_network_maximum_managed_channels)
    {
        s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
        if (managed_channel->state != _managed_channel_state_none)
        {
            c_network_channel * channel = &managed_channel->channel;
            assert_tag_debug_untracked_jul_11_2011(4613, channel->allocated());
            assert_tag_debug_untracked_jul_11_2011(4614, managed_channel->state>=0 && managed_channel->state<k_managed_channel_state_count);
            status->state_description = channel->get_short_name();
            status->received_bandwidth_bps = static_cast<long>(managed_channel->stats_0.average_values_per_second() * 8.0f);
            status->packets_received_per_second = managed_channel->stats_0.average_events_per_second();
            status->transmitted_bandwidth_bps = static_cast<long>(managed_channel->stats_2.average_values_per_second() * 8.0f);
            status->packets_transmitted_per_second = managed_channel->stats_2.average_events_per_second();
            status->field_18 = static_cast<long>(managed_channel->stats_3.average_values_per_second() * 8.0f);
            status->field_1C = managed_channel->stats_3.average_events_per_second();
            status->average_rtt_ms = managed_channel->rtt_average;
            status->slow_rtt_variance_ms = managed_channel->rtt_field_1EDC;
            status->fast_rtt_variance_ms = managed_channel->rtt_deviation;
            status->field_2C = managed_channel->rtt_field_1EE0;
            status->current_timeout_ms = managed_channel->current_timeout_ms;
            status->packet_loss_rate = 100.0f * managed_channel->stats_4.average_values_in_window();
            stream_get_status(channel_index, status);
            result = true;
        }
    }
    return result;
}

void c_secure_connection_owner::update(s_transport_secure_address const * secure_address)
{
    assert_tag_debug_untracked_jul_11_2011(4779, is_valid());
    e_transport_secure_connection connection_status = transport_secure_connection_status(&m_address);
    if (is_secured())
    {
        if (connection_status != static_cast<e_transport_secure_connection>(4))
        {
            generate_event(
                _event_message,
                "networking:channel_manager: lost secure connection '%s' to '%s' [state %d]",
                transport_address_get_string(&m_address),
                transport_secure_address_get_string(secure_address),
                connection_status);
            m_state = _secure_connection_owner_state_lost;
        }
    }
    else if (is_securing())
    {
        switch (connection_status)
        {
        case 4:
            generate_event(
                _event_message,
                "networking:channel_manager: acquire secure connection over '%s' to '%s'",
                transport_address_get_string(&m_address),
                transport_secure_address_get_string(secure_address));
            m_state = _secure_connection_owner_state_secured;
            break;
        case 3:
            break;
        default:
            generate_event(
                _event_message,
                "networking:channel_manager: failed to acquire secure connection over '%s' to '%s' [state %d]",
                transport_address_get_string(&m_address),
                transport_secure_address_get_string(secure_address),
                connection_status);
            m_state = static_cast<e_secure_connection_owner_state>(3);
            break;
        }
    }
}

void c_secure_connection_owner_manager::set_owner_by_address(e_network_channel_manager_owner owner, transport_address const * address, s_transport_secure_identifier const * secure_identifier)
{
    if (m_secure_connection_owners[owner].is_valid())
    {
        transport_address existing_address;
        m_secure_connection_owners[owner].get_address(&existing_address);
        if (transport_address_equivalent(address, &existing_address, false))
        {
            if (m_secure_connection_owners[owner].is_securing() && !m_secure_connection_owners[owner].is_secured())
            {
                generate_event(
                    _event_warning,
                    "networking:channel_manager: (%s) attempting to set owner by address, but is not secured, marking as secures [%s %s]",
                    transport_address_get_string(address),
                    g_owner_type_strings[owner],
                    m_secure_connection_owners[owner].get_address_string());
                m_secure_connection_owners[owner].promote_from_securing_to_secured();
            }
        }
        else
        {
            generate_event(
                _event_warning,
                "networking:channel_manager: (%s) attempting to set owner by address, but current owner is already valid [%s %s], removing and re-adding",
                transport_address_get_string(address),
                g_owner_type_strings[owner],
                m_secure_connection_owners[owner].get_address_string());
            remove_owner("current owner valid", owner);
            m_secure_connection_owners[owner].set_valid_and_secured(address, secure_identifier);
        }
    }
    else
    {
        m_secure_connection_owners[owner].set_valid_and_secured(address, secure_identifier);
    }
}

void c_secure_connection_owner_manager::add_owner(char const * reason, e_network_channel_manager_owner owner, transport_address const * address, s_transport_secure_identifier const * secure_identifier)
{
    assert_tag_debug_untracked_jul_11_2011(5111, !m_secure_connection_owners[owner].is_valid());
    generate_event(
        _event_message,
        "networking:channel_manager:secure_connection_owner_manager: adding owner %d / address %s / id %s [reason %s]",
        owner,
        transport_address_get_string(address),
        transport_secure_identifier_get_string(secure_identifier),
        reason);
    m_secure_connection_owners[owner].set_valid_and_securing(address, secure_identifier);
}

void c_secure_connection_owner_manager::get_secured_address_list(c_transport_address_list * address_list_out) const
{
    address_list_out->clear();
    assert_tag_debug_untracked_jul_11_2011(5222, address_list_out->max_count() >= m_secure_connection_owners.get_count());
    for (long owner_index = 0; owner_index < m_secure_connection_owners.get_count(); owner_index++)
    {
        if (m_secure_connection_owners[owner_index].is_valid() && m_secure_connection_owners[owner_index].is_secured())
        {
            transport_address address;
            m_secure_connection_owners[owner_index].get_address(&address);
            address_list_out->add(&address);
        }
    }
}

char const * c_network_channel_manager_internal::get_managed_channel_name(long channel_index) const
{
    s_managed_channel const * managed_channel = &m_managed_channels[channel_index];
    char const * name = "NONE";
    assert_tag_debug_untracked_jul_11_2011(2219, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(2220, managed_channel->state!=_managed_channel_state_none);
    assert_tag_debug_untracked_jul_11_2011(2221, managed_channel->channel.allocated());
    name = managed_channel->channel.get_name();
    return name;
}

float c_network_channel_manager_internal::get_managed_channel_rtt_deviation_sanitized(long channel_index) const
{
    s_managed_channel const * managed_channel = &m_managed_channels[channel_index];
    float result = -1.0f;
    assert_tag_debug_untracked_jul_11_2011(2234, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(2235, managed_channel->state!=_managed_channel_state_none);
    assert_tag_debug_untracked_jul_11_2011(2236, managed_channel->channel.allocated());
    if (managed_channel->rtt_field_1EDC >= 0.0f)
    {
        result = managed_channel->rtt_field_1EDC;
    }
    else
    {
        result = managed_channel->rtt_deviation;
    }
    return result;
}

bool c_network_channel_manager_internal::channel_connects_to_peer_in_my_squad(long channel_index) const
{
    bool result = false;
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(2257, managed_channel->state!=_managed_channel_state_none);
    assert_tag_debug_untracked_jul_11_2011(2258, managed_channel->channel.allocated());
    for (long owner_index = 0; owner_index <= 3; owner_index++)
    {
        c_network_channel_owner * owner = m_owners[owner_index].owner;
        long managed_session_index = NONE;
        managed_session_index = m_owners[owner_index].managed_session_index;
        if (managed_session_index == NONE)
        {
            continue;
        }
        if (!managed_session_is_live(managed_session_index))
        {
            continue;
        }
        if (managed_session_is_master_session(managed_session_index) &&
            owner->channel_connects_to_tracked_peer(channel_index))
        {
            result = true;
        }
    }
    return result;
}

bool c_network_channel_manager_internal::channel_state_allows_secure_connections(long channel_index) const
{
    c_network_channel_manager_internal const * global_channel_manager = get_global_channel_manager_const();
    s_managed_channel const * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    bool allows_secure_connections = true;
    assert_tag_debug_untracked_jul_11_2011(2302, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(2303, managed_channel->state!=_managed_channel_state_none);
    assert_tag_debug_untracked_jul_11_2011(2304, managed_channel->channel.allocated());
    switch (managed_channel->state)
    {
    case 1:
    case 2:
        allows_secure_connections = false;
        break;
    }
    return allows_secure_connections;
}

void c_network_channel_manager_internal::change_managed_channel_state(long channel_index, e_managed_channel_state new_state)
{
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(1198, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(1199, managed_channel->state!=_managed_channel_state_none);
    assert_tag_debug_untracked_jul_11_2011(1200, new_state!=_managed_channel_state_none);
    if (managed_channel->state != new_state)
    {
        generate_event(
            _event_message,
            "networking:channel_manager: channel '%s':'%s' state transitioning from %s to %s.",
            get_managed_channel_name(channel_index),
            transport_secure_address_get_string(&managed_channel->secure_address),
            g_managed_channel_state_strings[managed_channel->state],
            g_managed_channel_state_strings[new_state]);
        managed_channel->state = new_state;
        managed_channel->state_timestamp = network_time_get();
        if (!channel_state_allows_secure_connections(channel_index))
        {
            assert_tag_debug_untracked_jul_11_2011(1219, !managed_channel->secure_connection_owner_manager.any_owner_exists());
        }
        if (managed_channel->state == _managed_channel_state_dead)
        {
            for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; owner_index++)
            {
                if (managed_channel->owner_flags.test(static_cast<e_network_channel_manager_owner>(owner_index)))
                {
                    c_network_channel_owner * owner = m_owners[owner_index].owner;
                    assert_tag_debug_untracked_jul_11_2011(1235, owner!=NULL);
                    owner->notify_channel_died(channel_index);
                }
            }
        }
        if (managed_channel->state == _managed_channel_state_connected)
        {
            managed_channel->attempt_index = 0;
        }
    }
}

bool c_network_channel_manager_internal::channel_desires_heartbeat(long channel_index) const
{
    bool send_heartbeat = false;
    assert_tag_debug_untracked_jul_11_2011(1825, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel const * managed_channel = &m_managed_channels[channel_index];
    c_network_channel const * channel = &managed_channel->channel;
    assert_tag_debug_untracked_jul_11_2011(1829, channel->allocated());
    if (channel->established())
    {
        long time_since_activity = network_time_since(channel->last_activity_time(static_cast<e_network_channel_activity>(1)));
        if (time_since_activity >= m_configuration->heartbeat_interval_msec)
        {
            generate_event(
                _event_verbose,
                "networking:channel_manager:heartbeat: managed_channel %s desires heartbeat [%dmsec>=%dmsec]",
                get_managed_channel_name(channel_index),
                time_since_activity,
                m_configuration->heartbeat_interval_msec);
            send_heartbeat = true;
        }
    }
    return send_heartbeat;
}

bool c_network_channel_manager_internal::build_secure_connection(
    e_network_channel_manager_owner owner_type,
    bool a2,
    s_transport_secure_address const * secure_address,
    transport_address * secure_connection_address_out,
    s_transport_secure_identifier * secure_identifier_out) const
{
    s_transport_session_description session_description;
    bool success;
    transport_address remote_usable_address;
    success = false;
    assert_tag_debug_untracked_jul_11_2011(1896, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(1897, secure_connection_address_out);
    assert_tag_debug_untracked_jul_11_2011(1898, secure_identifier_out);
    memset(secure_connection_address_out, 0, sizeof(*secure_connection_address_out));
    transport_secure_identifier_invalidate(secure_identifier_out);
    if (m_owners[owner_type].managed_session_index != NONE)
    {
        if (managed_session_get_security_information(m_owners[owner_type].managed_session_index, a2, &session_description, NULL))
        {
            if (transport_secure_address_decode(&session_description, secure_address, 1000, &remote_usable_address))
            {
                assert_tag_debug_untracked_jul_11_2011(1920, transport_address_valid(&remote_usable_address));
                if (transport_secure_connection_initiate(&remote_usable_address))
                {
                    *secure_connection_address_out = remote_usable_address;
                    *secure_identifier_out = session_description.id;
                    success = true;
                }
                else
                {
                    generate_event(
                        _event_message,
                        "networking:channel_manager: unable to initiate secure connection to [%s] over [%s] for owner %d",
                        transport_secure_address_get_string(secure_address),
                        transport_address_get_string(&remote_usable_address),
                        owner_type);
                }
            }
            else
            {
                generate_event(
                    _event_message,
                    "networking:channel_manager: unable to decode address [%s] for owner %d",
                    transport_secure_address_get_string(secure_address),
                    owner_type);
            }
        }
    }
    if (success)
    {
        assert_tag_debug_untracked_jul_11_2011(1948, transport_address_valid(secure_connection_address_out));
        assert_tag_debug_untracked_jul_11_2011(1949, transport_secure_identifier_valid(secure_identifier_out));
    }
    return success;
}


void c_network_channel_manager_internal::update_channel_qos(long channel_index)
{
    bool other_channel_qos_active = false;
    assert_tag_debug_untracked_jul_11_2011(1335, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];

    for (long other_channel_index = 0; other_channel_index < NUMBEROF(m_managed_channels); other_channel_index++)
    {
        if (m_managed_channels[other_channel_index].state == _managed_channel_state_connected
            && m_managed_channels[other_channel_index].qos_attempt_index != NONE)
        {
            other_channel_qos_active = true;
            break;
        }
    }

    if (managed_channel->flags.test(_managed_channel_flag_3)
        && !managed_channel->flags.test(_managed_channel_flag_4)
        && managed_channel->state == _managed_channel_state_connected)
    {
        generate_event(
            _event_message,
            "networking:channel_manager:connectivity: qos attempt for managed channel '%s' reset because it become connected",
            get_managed_channel_name(channel_index));
        managed_channel->flags.set(_managed_channel_flag_3, false);
    }

    if (managed_channel->flags.test(_managed_channel_flag_3)
        && managed_channel->flags.test(_managed_channel_flag_4)
        && managed_channel->state == _managed_channel_state_dead)
    {
        generate_event(
            _event_message,
            "networking:channel_manager:connectivity: qos success for managed channel '%s' reset because it died",
            get_managed_channel_name(channel_index));
        managed_channel->flags.set(_managed_channel_flag_4, false);
    }

    if (!other_channel_qos_active
        && managed_channel->qos_attempt_index == NONE
        && !managed_channel->flags.test(_managed_channel_flag_3))
    {
        if (managed_channel->state == _managed_channel_state_connected)
        {
            bool found_target = false;
            s_transport_qos_target target;
            for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; owner_index++)
            {
                if (managed_channel->owner_flags.test(static_cast<e_network_channel_manager_owner>(owner_index)))
                {
                    assert_tag_debug_untracked_jul_11_2011(1394, m_owners[owner_index].owner!=NULL);
                    if (m_owners[owner_index].managed_session_index != NONE)
                    {
                        s_transport_session_description session_description;
                        if (managed_session_get_security_information(
                                m_owners[owner_index].managed_session_index,
                                false,
                                &session_description,
                                NULL))
                        {
                            target.id = session_description.id;
                            target.key = *reinterpret_cast<s_transport_secure_key const *>(session_description.key);
                            target.address = managed_channel->secure_address;
                            found_target = true;
                            break;
                        }
                    }
                }
            }

            if (found_target)
            {
                generate_event(
                    _event_message,
                    "networking:channel_manager:connectivity: initiating qos to managed channel '%s'",
                    get_managed_channel_name(channel_index));
                managed_channel->qos_attempt_index = transport_qos_target_new(
                    _transport_qos_type_normal,
                    1,
                    &target,
                    NONE);
            }
            else
            {
                generate_event(
                    _event_message,
                    "networking:channel_manager:connectivity: unabled to qos managed channel '%s' because we do not have a secure channel to it",
                    get_managed_channel_name(channel_index));
            }
        }
        else if (managed_channel->state == _managed_channel_state_dead)
        {
            m_parent->quality_statistics_notify_established_connectivity(channel_index, false);
            managed_channel->flags.set(_managed_channel_flag_4, false);
            managed_channel->flags.set(_managed_channel_flag_3, true);
        }
    }

    if (managed_channel->qos_attempt_index != NONE
        && transport_qos_is_complete(managed_channel->qos_attempt_index))
    {
        bool result_valid = transport_qos_get_result(
            managed_channel->qos_attempt_index,
            0,
            &managed_channel->qos_result);
        if (result_valid)
        {
            managed_channel->flags.set(_managed_channel_flag_4, true);
            managed_channel->qos_result.m_data_block = NULL;
            managed_channel->qos_result.m_data_block_size = 0;
        }
        m_parent->quality_statistics_notify_established_connectivity(channel_index, result_valid);
        transport_qos_delete(managed_channel->qos_attempt_index);
        managed_channel->qos_attempt_index = NONE;
        managed_channel->flags.set(_managed_channel_flag_3, true);

        char local_string[512];
        transport_secure_address_to_string(&managed_channel->secure_address, local_string, sizeof(local_string), true, true);

        char remote_string[512];
        s_transport_secure_address our_insecure_address;
        transport_address local_insecure;
        if (transport_secure_address_get(&our_insecure_address)
            && transport_secure_address_get_insecure(&local_insecure))
        {
            transport_address_to_string(&local_insecure, &our_insecure_address, remote_string, sizeof(remote_string), false, true);
        }
        else
        {
            csstrnzcpy(remote_string, "local-address-unresolved", sizeof(remote_string));
        }

        char stats_string[512];
        if (result_valid)
        {
            csnzprintf(
                stats_string,
                sizeof(stats_string),
                "probes %d/%d ping min/med %d/%dms bw %.1f/%.1fkbps",
                managed_channel->qos_result.probes_sent,
                managed_channel->qos_result.probes_received,
                managed_channel->qos_result.ping_msec_minimum,
                managed_channel->qos_result.ping_msec_median,
                static_cast<float>(managed_channel->qos_result.m_downstream_bandwidth_bps) / 1024.0f,
                static_cast<float>(managed_channel->qos_result.m_upstream_bandwidth_bps) / 1024.0f);
        }
        else
        {
            csstrnzcpy(stats_string, "no info", sizeof(stats_string));
        }

        generate_event(
            _event_message,
            "networking:channel_manager:qos: %s (%s) from %s to %s",
            result_valid ? "succeeded" : "failed",
            stats_string,
            remote_string,
            local_string);
    }
}

bool c_network_channel_manager_internal::check_stream_channel_connections(void)
{
    bool enable_streams = true;
    bool online_mode = m_online_network_environment;
    bool sim_stream_created = false;
    bool streams_updated = false;
    bool mute_voice = !online_mode;
    if (network_globals.m_streams_disable)
    {
        enable_streams = false;
    }
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
    {
        s_managed_channel * managed_channel = &m_managed_channels[channel_index];
        if (managed_channel->state == _managed_channel_state_none)
        {
            if (stream_is_active(channel_index))
            {
                generate_event(_event_error, "networking:channel_manager: Active stream with managed channel in state none.");
                stream_dispose(channel_index);
                streams_updated = true;
            }
        }
        else
        {
            bool was_simulation = false;
            bool allow_stream = enable_streams;
            bool channel_online_flag = online_mode;
            c_network_channel * channel_object = &managed_channel->channel;
            vassert_tag_debug_untracked_jul_11_2011(2027, channel_object->allocated(), "channel->allocated()");
            e_network_channel_owner_state max_owner_state = _network_channel_owner_state_0;
            for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; owner_index++)
            {
                if (managed_channel->owner_flags.test(static_cast<e_network_channel_manager_owner>(owner_index)))
                {
                    c_network_channel_owner * owner = m_owners[owner_index].owner;
                    assert_tag_debug_untracked_jul_11_2011(2039, owner!=NULL);
                    e_network_channel_owner_state owner_state = owner->channel_get_state(channel_index);
                    if (owner_state > max_owner_state)
                    {
                        max_owner_state = owner_state;
                    }
                }
            }
            bool need_load_bearing = max_owner_state >= _network_channel_owner_state_1;
            bool synchronous = max_owner_state >= _network_channel_owner_state_2;
            if (synchronous)
            {
                channel_online_flag = false;
            }
            if (!channel_online_flag)
            {
                mute_voice = true;
            }
            if (stream_is_active(channel_index))
            {
                was_simulation = stream_is_simulation(channel_index);
                if (!allow_stream ||
                    !channel_object->connected() ||
                    channel_object->simulation_attached() != stream_is_simulation(channel_index) ||
                    channel_object->simulation_is_authority() != stream_is_simulation_authority(channel_index))
                {
                    if (!channel_object->connected() &&
                        !network_configuration_disable_bad_connectivity_anticheating() &&
                        stream_is_simulation(channel_index))
                    {
                        stream_report_badness(channel_index, true, "simulation_channel_disconnected");
                    }
                    stream_dispose(channel_index);
                    streams_updated = true;
                }
            }
            if (channel_object->connected() && allow_stream && !stream_is_active(channel_index))
            {
                stream_initialize(
                    channel_index,
                    channel_online_flag,
                    synchronous,
                    channel_object->simulation_attached(),
                    channel_object->simulation_is_authority(),
                    channel_object->simulation_attached() && !channel_object->simulation_is_authority());
                managed_channel->last_packet_received_timestamp = NONE;
                managed_channel->rtt_average = 0.0f;
                managed_channel->rtt_field_1EE4 = 0.0f;
                managed_channel->rtt_field_1EE8 = 33.0f;
                managed_channel->rtt_field_1EDC = -1.0f;
                managed_channel->rtt_field_1EE0 = -1.0f;
                managed_channel->rtt_deviation = static_cast<float>(get_network_configuration().sub_1750_group.sub_176C.m_u32_17A0);
                managed_channel->current_timeout_ms = m_configuration->initial_packet_timeout_msec;
                managed_channel->channel.set_connection_packet_timeout(managed_channel->current_timeout_ms);
                streams_updated = true;
            }
            vassert_tag_debug_untracked_jul_11_2011(2114, stream_is_active(channel_index)==(allow_stream && channel_object->connected()), "stream_is_active(channel_index)==(stream_uses_stream_control && channel->connected())");
            if (stream_is_active(channel_index))
            {
                if (!was_simulation && stream_is_simulation(channel_index))
                {
                    sim_stream_created = true;
                }
                bool load_bearing_changed = stream_update_load_bearing_status(channel_index, need_load_bearing);
                if (load_bearing_changed && !stream_is_simulation(channel_index))
                {
                    streams_updated = true;
                }
                streams_updated |= stream_update_synchronous_status(channel_index, synchronous);
            }
        }
    }
    if (mute_voice)
    {
        voice_set_outgoing_channel_count(15, 15);
    }
    if (sim_stream_created)
    {
        bool is_multi_session = false;
        long secondary_session_players = 0;
        long host_players = 0;
        for (long owner_index = 0; owner_index <= 3; owner_index++)
        {
            c_network_channel_owner * owner = m_owners[owner_index].owner;
            long managed_session_index = NONE;
            managed_session_index = m_owners[owner_index].managed_session_index;
            if (managed_session_index == NONE)
            {
                continue;
            }
            if (!managed_session_is_live(managed_session_index))
            {
                continue;
            }
            if (managed_session_is_master_session(managed_session_index))
            {
                host_players = owner->get_player_count();
            }
            else
            {
                secondary_session_players = (owner->get_player_count() > secondary_session_players) ? owner->get_player_count() : secondary_session_players;
                is_multi_session = true;
            }
        }
        for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
        {
            s_managed_channel * managed_channel = &m_managed_channels[channel_index];
            if (managed_channel->state != _managed_channel_state_none &&
                stream_is_active(channel_index) &&
                stream_is_simulation(channel_index))
            {
                stream_update_badness_game_type(channel_index, is_multi_session, host_players, secondary_session_players);
            }
        }
    }
    return streams_updated;
}

void c_network_channel_manager_internal::update_channel_secure_state(long channel_index)
{
    assert_tag_debug_untracked_jul_11_2011(754, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    if (managed_channel->state != _managed_channel_state_none)
    {
        if (!channel_state_allows_secure_connections(channel_index))
        {
            assert_tag_debug_untracked_jul_11_2011(762, !managed_channel->secure_connection_owner_manager.any_owner_exists());
        }
        else
        {
            for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; owner_index++)
            {
                e_network_channel_manager_owner current_owner = static_cast<e_network_channel_manager_owner>(owner_index);
                if (managed_channel->owner_flags.test(current_owner))
                {
                    bool owner_exists = managed_channel->secure_connection_owner_manager.owner_exists(current_owner);
                    if (owner_exists)
                    {
                        c_secure_connection_owner const * owner = managed_channel->secure_connection_owner_manager.get_owner(current_owner);
                        if (!owner->is_securing() && !owner->is_secured())
                        {
                            bool remove = false;
                            assert_tag_debug_untracked_jul_11_2011(814, m_owners[current_owner].managed_session_index != NONE);
                            s_transport_session_description session_description;
                            if (!managed_session_get_security_information(
                                    m_owners[current_owner].managed_session_index,
                                    managed_channel->flags.test(_managed_channel_flag_5),
                                    &session_description,
                                    NULL))
                            {
                                generate_event(
                                    _event_message,
                                    "networking:channel_manager: '%s' failed to get security information for owner %d",
                                    get_managed_channel_name(channel_index),
                                    current_owner);
                                remove = true;
                            }
                            else
                            {
                                s_transport_secure_identifier owner_id;
                                owner->get_secure_identifier(&owner_id);
                                if (!transport_secure_identifier_compare(&owner_id, &session_description.id))
                                {
                                    remove = true;
                                }
                            }
                            if (network_globals.m_channel_manager_tear_down_secure_connection_early)
                            {
                                remove = false;
                            }
                            if (remove)
                            {
                                managed_channel->secure_connection_owner_manager.remove_owner(
                                    "owner no longer exists or secure identifier changed",
                                    static_cast<e_network_channel_manager_owner>(owner_index));
                                owner_exists = false;
                            }
                        }
                    }
                    if (!owner_exists)
                    {
                        transport_address secure_address;
                        s_transport_secure_identifier secure_identifier;
                        if (build_secure_connection(
                                current_owner,
                                managed_channel->flags.test(_managed_channel_flag_5),
                                &managed_channel->secure_address,
                                &secure_address,
                                &secure_identifier))
                        {
                            managed_channel->secure_connection_owner_manager.add_owner(
                                "update_channel_secure_state",
                                current_owner,
                                &secure_address,
                                &secure_identifier);
                        }
                    }
                }
            }
            if (!managed_channel->secure_connection_owner_manager.any_owner_exists())
            {
                generate_event(
                    _event_message,
                    "networking:channel_manager: '%s' no secure connection owners exist, we must die",
                    get_managed_channel_name(channel_index));
                discard_secure_connection(channel_index, false, static_cast<e_network_channel_closure_reason>(13));
                change_managed_channel_state(channel_index, _managed_channel_state_dead);
            }
            else
            {
                managed_channel->secure_connection_owner_manager.update(&managed_channel->secure_address);
                update_channel_with_secure_connection_owners(channel_index);
                switch (managed_channel->state)
                {
                case 3:
                    if (managed_channel->secure_connection_owner_manager.any_owner_secured())
                    {
                        change_managed_channel_state(channel_index, static_cast<e_managed_channel_state>(4));
                    }
                    else if (managed_channel->secure_connection_owner_manager.any_owner_securing())
                    {
                    }
                    else
                    {
                        generate_event(
                            _event_message,
                            "networking:channel_manager: '%s' all security owners failed to secure; must die",
                            get_managed_channel_name(channel_index));
                        discard_secure_connection(channel_index, true, _network_channel_closure_reason_none);
                        change_managed_channel_state(channel_index, _managed_channel_state_dead);
                        m_parent->quality_statistics_notify_established_connectivity(channel_index, false);
                    }
                    break;
                default:
                    if (managed_channel->secure_connection_owner_manager.any_owner_secured())
                    {
                        break;
                    }
                    generate_event(_event_message, "networking:channel_manager: lost secure connection");
                    discard_secure_connection(channel_index, false, static_cast<e_network_channel_closure_reason>(13));
                    if (managed_channel->attempt_index >= m_configuration->maximum_connection_attempts)
                    {
                        generate_event(
                            _event_message,
                            "networking:channel_manager: giving up on secure connection because we already had %d connection attempts",
                            managed_channel->attempt_index);
                        change_managed_channel_state(channel_index, _managed_channel_state_dead);
                    }
                    else
                    {
                        generate_event(_event_message, "networking:channel_manager: retrying secure connection");
                        change_managed_channel_state(channel_index, static_cast<e_managed_channel_state>(2));
                    }
                    break;
                }
            }
        }
    }
}

void c_network_channel_manager_internal::update_channel_connection_state(long channel_index)
{
    assert_tag_debug_untracked_jul_11_2011(998, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    if (managed_channel->state != _managed_channel_state_none)
    {
        c_network_channel * channel = &managed_channel->channel;
        assert_tag_debug_untracked_jul_11_2011(1005, channel->allocated());
        switch (managed_channel->state)
        {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 9:
            assert_tag_debug_untracked_jul_11_2011(1017, channel->closed());
            break;
        case 6:
        case 8:
            if (channel->connected())
            {
                change_managed_channel_state(channel_index, _managed_channel_state_connected);
            }
            else if (channel->closed())
            {
                bool fatal_failure = false;
                switch (channel->closure_reason())
                {
                case 1:
                case 2:
                case 5:
                    fatal_failure = true;
                    break;
                case 9:
                    discard_secure_connection(channel_index, true, _network_channel_closure_reason_none);
                    change_managed_channel_state(channel_index, static_cast<e_managed_channel_state>(2));
                    managed_channel->attempt_index = 0;
                    break;
                case 3:
                case 4:
                case 6:
                case 7:
                case 8:
                    break;
                }
                if (fatal_failure)
                {
                    generate_event(
                        _event_message,
                        "networking:channel_manager: managed channel %s died with a fatal channel failure",
                        get_managed_channel_name(channel_index));
                    discard_secure_connection(channel_index, true, static_cast<e_network_channel_closure_reason>(15));
                    change_managed_channel_state(channel_index, _managed_channel_state_dead);
                }
                else if (managed_channel->state == static_cast<e_managed_channel_state>(6))
                {
                    change_managed_channel_state(channel_index, static_cast<e_managed_channel_state>(5));
                    managed_channel->attempt_index += 1;
                }
                else
                {
                    change_managed_channel_state(channel_index, static_cast<e_managed_channel_state>(9));
                    managed_channel->attempt_index += 1;
                }
            }
            break;
        case 7:
            if (!channel->connected())
            {
                if (!channel->closed())
                {
                    change_managed_channel_state(channel_index, static_cast<e_managed_channel_state>(8));
                }
                else
                {
                    change_managed_channel_state(channel_index, static_cast<e_managed_channel_state>(9));
                    managed_channel->attempt_index = 0;
                }
            }
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(1094, "unreachable");
            break;
        }
        assert_tag_debug_untracked_jul_11_2011(1098, (managed_channel->state==_managed_channel_state_connected)==(channel && channel->connected()));
        if (managed_channel->flags.test(static_cast<e_managed_channel_flags>(1)))
        {
            assert_tag_debug_untracked_jul_11_2011(1106, managed_channel->owner_connection_identifier!=NONE);
            if (!channel || !channel->connected() || channel->get_identifier() != managed_channel->owner_connection_identifier)
            {
                for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; owner_index++)
                {
                    if (managed_channel->owner_flags.test(static_cast<e_network_channel_manager_owner>(owner_index)))
                    {
                        c_network_channel_owner * owner = m_owners[owner_index].owner;
                        assert_tag_debug_untracked_jul_11_2011(1120, owner!=NULL);
                        owner->notify_channel_connection(channel_index, managed_channel->owner_connection_identifier, false);
                    }
                }
                managed_channel->flags.set(static_cast<e_managed_channel_flags>(1), false);
                managed_channel->owner_connection_identifier = NONE;
            }
        }
        if (!managed_channel->flags.test(static_cast<e_managed_channel_flags>(1)) && managed_channel->state == _managed_channel_state_connected)
        {
            assert_tag_debug_untracked_jul_11_2011(1137, channel);
            assert_tag_debug_untracked_jul_11_2011(1138, channel->connected());
            managed_channel->connected_timestamp = network_time_get();
            managed_channel->stats_0.reset();
            managed_channel->stats_1.reset();
            managed_channel->stats_2.reset();
            managed_channel->stats_3.reset();
            managed_channel->stats_4.reset();
            managed_channel->last_packet_slot_timestamp = network_time_get() - 1000;
            managed_channel->flags.set(static_cast<e_managed_channel_flags>(2), true);
            managed_channel->flags.set(static_cast<e_managed_channel_flags>(1), true);
            managed_channel->owner_connection_identifier = channel->get_identifier();
            for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; owner_index++)
            {
                if (managed_channel->owner_flags.test(static_cast<e_network_channel_manager_owner>(owner_index)))
                {
                    c_network_channel_owner * owner = m_owners[owner_index].owner;
                    assert_tag_debug_untracked_jul_11_2011(1171, owner!=NULL);
                    owner->notify_channel_connection(channel_index, managed_channel->owner_connection_identifier, true);
                }
            }
        }
        assert_tag_debug_untracked_jul_11_2011(1182, managed_channel->flags.test(_managed_channel_owners_connected_bit)== (managed_channel->state==_managed_channel_state_connected));
        assert_tag_debug_untracked_jul_11_2011(1185, managed_channel->flags.test(_managed_channel_owners_connected_bit)== (managed_channel->owner_connection_identifier!=NONE));
    }
}

unsigned long network_time_get(void)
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

void c_network_channel_manager_internal::clear_channel(long channel_index)
{
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(657, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    memset(managed_channel, 0, sizeof(*managed_channel));
    new (&managed_channel->channel) c_network_channel;
    managed_channel->qos_attempt_index = NONE;
}

void c_network_channel_manager::channel_set_waiting_on_backlog(e_network_channel_manager_owner owner_type, long channel_index, e_network_message_type message_type, bool low_priority)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner_type, channel_index);
    c_network_channel * channel = &managed_channel->channel;
    e_network_channel_message_queue queue = low_priority ? _network_channel_message_queue_low_priority : _network_channel_message_queue_reliable;
    assert_tag_debug_untracked_jul_11_2011(4011, channel->allocated());
    if (channel->connected() && !managed_channel->message_queue_flags[queue].test(message_type))
    {
        generate_event(_event_message,
            "networking:channel_manager:backlog: backlog reported for %s message '%s' over channel '%s', message summary follows",
            get_owner_type_string(owner_type), global_channel_manager->m_message_types->get_message_type_name(message_type), get_managed_channel_name(channel_index));
        managed_channel->message_queue_flags[queue].set(message_type, true);
        channel->generate_outgoing_message_summary();
    }
}

void c_network_channel_manager::channel_reset(e_network_channel_manager_owner owner_type, long channel_index)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner_type, channel_index);
    c_network_channel * channel = &managed_channel->channel;
    assert_tag_debug_untracked_jul_11_2011(4042, channel->allocated());
    if (!channel->closed())
    {
        generate_event(_event_message,
            "networking:channel_manager:connect: closing channel '%s' due to managed channel reset",
            managed_channel->channel.get_name());
        channel->close(_network_channel_closure_reason_channel_manager_reset);
    }
}

void c_network_channel_manager::quality_statistics_notify_established_connectivity(long channel_index, bool success)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    if (managed_channel->state != _managed_channel_state_none)
    {
        long cache_index = NONE;
        for (long index = 0; index < global_channel_manager->m_connectivity_badness_cache.count(); ++index)
        {
            if (transport_secure_address_compare(&managed_channel->secure_address, &global_channel_manager->m_connectivity_badness_cache[index].address))
            {
                cache_index = index;
                break;
            }
        }
        if (cache_index != NONE)
        {
            s_connectivity_badness_cache_entry * entry = &global_channel_manager->m_connectivity_badness_cache[cache_index];
            if (entry->successes >= 1 && !success && entry->failures < 3)
            {
                e_network_quality_context context = static_cast<e_network_quality_context>(1);
                if (global_channel_manager->channel_connects_to_peer_in_my_squad(channel_index))
                    context = static_cast<e_network_quality_context>(0);
                network_bandwidth_record_badness(static_cast<e_badness_type>(4), true, 1, context, "quality_statistics_notify_established_connectivity");
            }
            if (success)
                ++entry->successes;
            else
                ++entry->failures;
        }
        else
        {
            if (!global_channel_manager->channel_connects_to_peer_in_my_squad(channel_index))
                network_bandwidth_record_badness(static_cast<e_badness_type>(2), !success, 1, static_cast<e_network_quality_context>(-1), "quality_statistics_notify_established_connectivity");
            s_connectivity_badness_cache_entry new_entry;
            memset(&new_entry, 0, sizeof(new_entry));
            generate_event(_event_message, "networking:channel_manager:quality: [%s] recording connectivity as '%s'", get_managed_channel_name(channel_index), success ? "good" : "bad");
            if (global_channel_manager->m_connectivity_badness_cache.full())
            {
                memmove(&global_channel_manager->m_connectivity_badness_cache[0], &global_channel_manager->m_connectivity_badness_cache[1], global_channel_manager->m_connectivity_badness_cache.count() - 1);
                global_channel_manager->m_connectivity_badness_cache.resize(global_channel_manager->m_connectivity_badness_cache.count() - 1);
            }
            new_entry.address = managed_channel->secure_address;
            if (success)
                new_entry.successes = 1;
            else
                new_entry.failures = 1;
            global_channel_manager->m_connectivity_badness_cache.push_back(new_entry);
        }
    }
}


#include "omaha\networking\delivery\network_connection.h"

c_network_connection::c_network_connection(void) :
    m_incoming_window(128),
    m_outgoing_window(128)
{
    m_allocated = false;
    m_name = NULL;
}

c_network_connection::~c_network_connection(void)
{
}

c_network_channel::c_network_channel(void)
{
    m_link = NULL;
    m_message_gateway = NULL;
    m_message_handler = NULL;
    m_client_count = 0;
    memset(m_clients, 0, sizeof(m_clients));
    m_simulation_interface = NULL;
    m_channel_flags = 0;
    m_identifier = NONE;
    m_remote_identifier = NONE;
    m_state = _network_channel_state_none;
    m_closure_reason = _network_channel_closure_reason_none;
    m_destination_unreachable = false;
    m_remote_address_list.clear();
    m_last_connect_packet_timestamp = 0;
}

c_network_channel::~c_network_channel(void)
{
}

c_network_channel_simulation_gatekeeper::c_network_channel_simulation_gatekeeper(void)
{
    m_write_simulation_data_available = false;
    m_read_simulation_data_expected = false;
}

c_network_channel_simulation_gatekeeper::~c_network_channel_simulation_gatekeeper(void)
{
}

c_sliding_window::c_sliding_window(long size) :
    m_window(size)
{
    m_initialized = false;
    m_size = size;
}

c_sliding_window::~c_sliding_window(void)
{
}

char const * c_network_connection::get_client_name(void) const
{
    char const * name = NULL;
    name = "connection";
    return name;
}

bool c_network_connection::connection_lost(e_network_channel_closure_reason * reason) const
{
    bool lost = false;
    if (m_allocated && m_overflow)
    {
        lost = true;
        if (reason)
            *reason = _network_channel_closure_reason_connection_overflow;
    }
    return lost;
}

void c_network_channel::set_connection_packet_timeout(long timeout)
{
    m_connection.set_packet_timeout(timeout);
}

void c_network_connection::set_packet_timeout(long timeout)
{
    m_packet_timeout = timeout;
}

extern void stream_manager_initialize(s_channel_manager_configuration const * configuration);

bool c_network_channel_manager::initialize(c_network_link * link, c_network_message_type_collection * message_types, c_network_message_gateway * message_gateway,
    c_network_message_handler * message_handler, s_channel_manager_configuration const * configuration)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    assert_tag_debug_untracked_jul_11_2011(2473, link);
    assert_tag_debug_untracked_jul_11_2011(2474, message_types);
    assert_tag_debug_untracked_jul_11_2011(2475, configuration);
    assert_tag_debug_untracked_jul_11_2011(2476, global_channel_manager->m_link==NULL);
    assert_tag_debug_untracked_jul_11_2011(2477, global_channel_manager->m_message_types==NULL);
    assert_tag_debug_untracked_jul_11_2011(2478, global_channel_manager->m_configuration==NULL);
    global_channel_manager->m_link = link;
    global_channel_manager->m_message_types = message_types;
    global_channel_manager->m_message_gateway = message_gateway;
    global_channel_manager->m_message_handler = message_handler;
    global_channel_manager->m_configuration = configuration;
    global_channel_manager->m_parent = this;
    for (long owner_index = 0; owner_index < 5u; ++owner_index)
    {
        global_channel_manager->m_owners[owner_index].owner = NULL;
        global_channel_manager->m_owners[owner_index].managed_session_index = NONE;
    }
    for (long channel_index = 0; channel_index < k_network_maximum_managed_channels; ++channel_index)
        global_channel_manager->clear_channel(channel_index);
    global_channel_manager->m_online_network_environment = false;
    global_channel_manager->m_time_statistics.initialize(1000);
    global_channel_manager->m_connectivity_badness_cache.clear();
    stream_manager_initialize(configuration);
    return true;
}

void c_network_channel_manager_internal::update_channel_with_secure_connection_owners(long channel_index)
{
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(1867, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(1868, managed_channel->state>_managed_channel_state_none && managed_channel->state<k_managed_channel_state_count);
    if (!managed_channel->channel.closed())
    {
        c_transport_address_list address_list;
        managed_channel->secure_connection_owner_manager.get_secured_address_list(&address_list);
        if (address_list.count() > 0)
            managed_channel->channel.set_remote_address_list(&address_list);
    }
}

void c_network_channel_manager_internal::discard_secure_connection(long channel_index, bool, e_network_channel_closure_reason channel_closure_reason)
{
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(1963, channel_index>=0 && channel_index<k_network_maximum_managed_channels);
    assert_tag_debug_untracked_jul_11_2011(1964, managed_channel->state>_managed_channel_state_none && managed_channel->state<k_managed_channel_state_count);
    {
        c_network_channel * channel = &managed_channel->channel;
        assert_tag_debug_untracked_jul_11_2011(1969, channel->allocated());
        if (!channel->closed())
        {
            vassert_tag_debug_untracked_jul_11_2011(1975, channel_closure_reason!=_network_channel_closure_reason_none, "channel_closure_reason!=_network_channel_reason_none");
            channel->close(channel_closure_reason);
        }
    }
    managed_channel->secure_connection_owner_manager.remove_all_owners();
}

void network_channel_manager_record_event(long channel_index, e_bandwidth_event event_type)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = &global_channel_manager->m_managed_channels[channel_index];
    ++managed_channel->bandwidth_event_counters[event_type];
    if (event_type != 0)
    {
        generate_event(_event_message, "networking:channel_manager: '%s' recorded bandwidth event %d, now has events n/d/i/c/l %d/%d/%d/%d/%d",
            global_channel_manager->get_managed_channel_name(channel_index), event_type,
            managed_channel->bandwidth_event_counters[0], managed_channel->bandwidth_event_counters[1],
            managed_channel->bandwidth_event_counters[2], managed_channel->bandwidth_event_counters[3],
            managed_channel->bandwidth_event_counters[4]);
    }
}

bool c_network_channel_manager_internal::update_channel_existence(long channel_index)
{
    assert_tag_debug_untracked_jul_11_2011(706, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    if (managed_channel->state != _managed_channel_state_none && managed_channel->owner_flags.is_clear())
    {
        bool release = false;
        if (update_undesired_connection_timers(channel_index, _network_channel_closure_reason_channel_manager_released))
        {
            generate_event(_event_message, "networking:channel_manager: releasing channel '%s' after undesirable times %dmsec/%dmsec",
                get_managed_channel_name(channel_index),
                managed_channel->undesired_connection_timer_1 ? network_time_since(managed_channel->undesired_connection_timer_1) : -1,
                managed_channel->undesired_connection_timer_0 ? network_time_since(managed_channel->undesired_connection_timer_0) : -1);
            release = true;
        }
        if (!release && !managed_channel->secure_connection_owner_manager.any_owner_secured() && !managed_channel->secure_connection_owner_manager.any_owner_securing())
        {
            generate_event(_event_message, "networking:channel_manager: releasing channel '%s' due to loss of security", get_managed_channel_name(channel_index));
            release = true;
        }
        if (release)
            release_channel(channel_index);
    }
    return managed_channel->state != _managed_channel_state_none;
}

bool c_network_channel_manager_internal::update_undesired_connection_timers(long channel_index, e_network_channel_closure_reason reason)
{
    bool expired;
    c_network_channel * channel;
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    assert_tag_debug_untracked_jul_11_2011(1538, managed_channel->state!=_managed_channel_state_none);
    {
        bool empty = true;
        channel = &managed_channel->channel;
        assert_tag_debug_untracked_jul_11_2011(1542, channel->allocated());
        if (channel->connected())
        {
            if (channel->get_message_space_available(_network_channel_message_queue_reliable) < channel->get_message_space_maximum_size_bytes(_network_channel_message_queue_reliable))
                empty = false;
            else
                channel->close(reason);
        }
        if (!managed_channel->undesired_connection_timer_0)
            managed_channel->undesired_connection_timer_0 = network_time_get();
        long elapsed = network_time_since(managed_channel->undesired_connection_timer_0);
        expired = elapsed > get_network_configuration().channel_manager.m_u32_1450;
        if (empty)
        {
            if (!managed_channel->undesired_connection_timer_1)
                managed_channel->undesired_connection_timer_1 = network_time_get();
            long empty_time = network_time_since(managed_channel->undesired_connection_timer_1);
            expired = expired || empty_time > get_network_configuration().channel_manager.m_u32_144C;
        }
        else
            managed_channel->undesired_connection_timer_1 = 0;
    }
    return expired;
}

extern bool stream_is_synchronous(long channel_index);

void c_network_channel_manager_internal::update_channel_timeout(long channel_index)
{
    assert_tag_debug_untracked_jul_11_2011(1255, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    if (managed_channel->state != _managed_channel_state_none)
    {
        bool active = false;
        c_network_channel * channel = &managed_channel->channel;
        assert_tag_debug_untracked_jul_11_2011(1262, channel->allocated());
        if (channel->connected())
        {
            long time_since_activity = network_time_since(channel->last_activity_time(_network_channel_activity_0));
            if (time_since_activity < m_configuration->activity_timeout_msec)
            {
                active = true;
                if (!network_globals.m_security_challenges_never_timeout)
                {
                    long time_since_inactivity = network_time_since(managed_channel->connected_timestamp);
                    long time_since_receive = network_time_since(channel->last_activity_time(_network_channel_activity_3));
                    bool timed_out = false;
                    if (!stream_is_active(channel_index) || (stream_is_simulation(channel_index) && stream_is_synchronous(channel_index)))
                    {
                        if (time_since_inactivity >= m_configuration->synchronous_minimum_active_time_msec &&
                            time_since_receive >= m_configuration->synchronous_receive_timeout_msec)
                            timed_out = true;
                    }
                    else
                    {
                        if (time_since_inactivity >= m_configuration->minimum_active_time_msec &&
                            time_since_receive >= m_configuration->receive_timeout_msec)
                            timed_out = true;
                    }
                    if (timed_out)
                    {
                        generate_event(_event_message,
                            "networking:channel_manager:connect: closing channel (local %d) due to timeout (time since activity %d<%d, time since inactivity %d>%d, time since receive %d>%d)",
                            channel->get_identifier(), time_since_activity, m_configuration->activity_timeout_msec,
                            time_since_inactivity, m_configuration->minimum_active_time_msec,
                            time_since_receive, m_configuration->receive_timeout_msec);
                        channel->close(_network_channel_closure_reason_channel_manager_timeout);
                    }
                }
            }
        }
        if (!active)
            managed_channel->connected_timestamp = network_time_get();
    }
}

bool c_network_channel_manager::channel_send_message(e_network_channel_manager_owner owner_type, long channel_index, bool out_of_band, bool low_priority,
    e_network_message_type message_type, long data_length, void const * data)
{
    bool success = false;
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    s_managed_channel * managed_channel = global_channel_manager->get_managed_channel(owner_type, channel_index);
    c_network_channel * channel = &managed_channel->channel;
    if (out_of_band)
    {
        transport_address remote_address;
        bool remote_address_valid = false;
        if (managed_channel->secure_connection_owner_manager.owner_exists(owner_type))
        {
            c_secure_connection_owner const * owner = managed_channel->secure_connection_owner_manager.get_owner(owner_type);
            if (owner->is_secured())
            {
                owner->get_address(&remote_address);
                remote_address_valid = true;
            }
        }
        if (!remote_address_valid && managed_channel->secure_connection_owner_manager.any_owner_secured())
        {
            c_transport_address_list address_list;
            c_transport_address_list_iterator iterator;
            generate_event(_event_message,
                "networking:channel_manager: secure connection for %s [message '%s' out-of-band to '%s'] unavailable, falling back to backup secure owner",
                get_owner_type_string(owner_type), global_channel_manager->m_message_types->get_message_type_name(message_type), channel->get_name());
            managed_channel->secure_connection_owner_manager.get_secured_address_list(&address_list);
            address_list.iterator_new(&iterator);
            remote_address_valid = address_list.iterator_next(&iterator, &remote_address);
            assert_tag_debug_untracked_jul_11_2011(3883, remote_address_valid);
        }
        if (!remote_address_valid)
        {
            s_transport_secure_identifier secure_identifier;
            remote_address_valid = global_channel_manager->build_secure_connection(owner_type, managed_channel->flags.test(_managed_channel_flag_5),
                &managed_channel->secure_address, &remote_address, &secure_identifier);
            if (remote_address_valid)
            {
                generate_event(_event_message,
                    "networking:channel_manager: secure connection for %s [message '%s' out-of-band to '%s'] unavailable, building the secure connection from scratch",
                    get_owner_type_string(owner_type), global_channel_manager->m_message_types->get_message_type_name(message_type), channel->get_name());
            }
        }
        if (remote_address_valid)
            success = global_channel_manager->m_message_gateway->send_message_directed(&remote_address, message_type, data_length, data);
        else
        {
            generate_event(_event_warning,
                "networking:channel_manager: discarding %s message '%s' out-of-band to '%s', unable to build remote address",
                get_owner_type_string(owner_type), global_channel_manager->m_message_types->get_message_type_name(message_type), channel->get_name());
        }
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(3931, channel->allocated());
        if (!channel->closed())
        {
            e_network_channel_message_queue queue = low_priority ? _network_channel_message_queue_low_priority : _network_channel_message_queue_reliable;
            if (managed_channel->message_queue_flags[queue].test(message_type))
            {
                generate_event(_event_message,
                    "networking:channel_manager:backlog: backlog cleared for %s message '%s' over channel '%s'",
                    get_owner_type_string(owner_type), global_channel_manager->m_message_types->get_message_type_name(message_type), channel->get_name());
                managed_channel->message_queue_flags[queue].set(message_type, false);
            }
            channel->send_message(queue, message_type, data_length, data);
            success = true;
        }
        else
        {
            generate_event(_event_warning,
                "networking:channel_manager: discarding %s message '%s' over closed channel '%s'",
                get_owner_type_string(owner_type), global_channel_manager->m_message_types->get_message_type_name(message_type), channel->get_name());
        }
    }
    return success;
}


extern bool stream_manager_has_at_least_one_simulation_stream(void);

void c_network_channel_manager_internal::update_channel_connection_initiation(long channel_index)
{
    assert_tag_debug_untracked_jul_11_2011(1611, VALID_INDEX(channel_index, NUMBEROF(m_managed_channels)));
    s_managed_channel * managed_channel = &m_managed_channels[channel_index];
    if (managed_channel->state != _managed_channel_state_none)
    {
        c_network_channel * channel = &managed_channel->channel;
        assert_tag_debug_untracked_jul_11_2011(1617, channel->allocated());
        if (managed_channel->state == _managed_channel_state_dead &&
            network_time_since(managed_channel->state_timestamp) >= m_configuration->death_recovery_time_msec)
        {
            generate_event(_event_message,
                "networking:channel_manager: ressurecting managed channel '%s' after death recovery time %dmsec/%dmsec",
                get_managed_channel_name(channel_index), network_time_since(managed_channel->state_timestamp), m_configuration->death_recovery_time_msec);
            change_managed_channel_state(channel_index, _managed_channel_state_connecting);
            managed_channel->attempt_index = 0;
            discard_secure_connection(channel_index, false, _network_channel_closure_reason_none);
            update_channel_secure_state(channel_index);
            update_channel_connection_state(channel_index);
            update_channel_connection_initiation(channel_index);
        }
        if (managed_channel->state == _managed_channel_state_secured && managed_channel->flags.test(_managed_channel_flag_0))
        {
            change_managed_channel_state(channel_index, _managed_channel_state_waiting_to_open);
            managed_channel->attempt_index = 0;
        }
        if (managed_channel->state == _managed_channel_state_connecting ||
            managed_channel->state == _managed_channel_state_waiting_to_open ||
            managed_channel->state == _managed_channel_state_waiting_to_reopen)
        {
            bool connection_desired = false;
            bool initiate_connection = false;
            {
                long retry_count;
                long const * connection_intervals_msec;
                if (managed_channel->state == _managed_channel_state_connecting)
                {
                    retry_count = m_configuration->secure_attempt_count;
                    connection_intervals_msec = m_configuration->secure_attempt_delays;
                }
                else if (!managed_channel->flags.test(_managed_channel_reconnect_bit))
                {
                    retry_count = m_configuration->connect_attempt_count;
                    connection_intervals_msec = m_configuration->connect_attempt_delays;
                }
                else if (stream_manager_has_at_least_one_simulation_stream() && stream_is_active(channel_index) && !stream_is_simulation(channel_index))
                {
                    retry_count = m_configuration->background_retry_count;
                    connection_intervals_msec = m_configuration->background_retry_delays;
                }
                else
                {
                    retry_count = m_configuration->retry_count;
                    connection_intervals_msec = m_configuration->retry_delays;
                }
                if (managed_channel->attempt_index == 0 && !managed_channel->flags.test(_managed_channel_reconnect_bit))
                    connection_desired = true;
                else
                {
                    for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; ++owner_index)
                    {
                        if (managed_channel->owner_flags.test(static_cast<e_network_channel_manager_owner>(owner_index)))
                        {
                            c_network_channel_owner * owner = m_owners[owner_index].owner;
                            assert_tag_debug_untracked_jul_11_2011(1703, owner!=NULL);
                            if (owner->attempt_channel_reconnection(channel_index, managed_channel->flags.test(_managed_channel_reconnect_bit)))
                                connection_desired = true;
                        }
                    }
                }
                if (!connection_desired)
                {
                    bool kill_channel = false;
                    if (update_undesired_connection_timers(channel_index, _network_channel_closure_reason_none))
                    {
                        generate_event(_event_message,
                            "networking:channel_manager: killing managed channel '%s' after undesirable times %dmsec/%dmsec",
                            get_managed_channel_name(channel_index),
                            managed_channel->undesired_connection_timer_1 ? network_time_since(managed_channel->undesired_connection_timer_1) : 0,
                            managed_channel->undesired_connection_timer_0 ? network_time_since(managed_channel->undesired_connection_timer_0) : 0);
                        kill_channel = true;
                    }
                    if (!managed_channel->secure_connection_owner_manager.any_owner_secured() &&
                        !managed_channel->secure_connection_owner_manager.any_owner_securing())
                    {
                        generate_event(_event_message, "networking:channel_manager: killing managed channel '%s' due to loss of secure connection",
                            get_managed_channel_name(channel_index));
                        kill_channel = true;
                    }
                    if (kill_channel)
                    {
                        discard_secure_connection(channel_index, false, _network_channel_closure_reason_none);
                        change_managed_channel_state(channel_index, _managed_channel_state_dead);
                    }
                }
                else
                {
                    clear_undesired_connection_timers(channel_index);
                    if (network_globals.m_security_challenges_never_timeout && managed_channel->flags.test(_managed_channel_reconnect_bit))
                        managed_channel->attempt_index = static_cast<short>(managed_channel->attempt_index > retry_count - 1 ? retry_count - 1 : managed_channel->attempt_index);
                    if (VALID_INDEX(managed_channel->attempt_index, retry_count))
                    {
                        long delay_msec = connection_intervals_msec[managed_channel->attempt_index];
                        initiate_connection = network_time_since(managed_channel->state_timestamp) >= delay_msec;
                    }
                    else
                    {
                        generate_event(_event_message, "networking:channel_manager: managed channel %s died exceeding the maximum retries",
                            get_managed_channel_name(channel_index));
                        discard_secure_connection(channel_index, false, _network_channel_closure_reason_none);
                        change_managed_channel_state(channel_index, _managed_channel_state_dead);
                        m_parent->quality_statistics_notify_established_connectivity(channel_index, false);
                    }
                }
            }
            if (initiate_connection)
            {
                if (managed_channel->state == _managed_channel_state_connecting)
                    change_managed_channel_state(channel_index, _managed_channel_state_securing);
                else
                {
                    c_transport_address_list address_list;
                    managed_channel->secure_connection_owner_manager.get_secured_address_list(&address_list);
                    assert_tag_debug_untracked_jul_11_2011(1799, address_list.count() > 0);
                    channel->open(&address_list, true, NONE);
                    if (managed_channel->state == _managed_channel_state_waiting_to_open)
                        change_managed_channel_state(channel_index, _managed_channel_state_opening);
                    else
                        change_managed_channel_state(channel_index, _managed_channel_state_reopening);
                }
            }
        }
    }
}


extern void network_bandwidth_desires_clear(long channel_index);

long c_network_channel_manager_internal::allocate_channel(e_network_channel_manager_owner owner_type, s_transport_secure_address const * address)
{
    long channel_index = NONE;
    assert_tag_debug_untracked_jul_11_2011(499, owner_type>=0 && owner_type<k_network_channel_manager_owner_count);
    assert_tag_debug_untracked_jul_11_2011(500, m_owners[owner_type].owner!=NULL);
    for (long index = 0; index < k_network_maximum_managed_channels; ++index)
    {
        s_managed_channel * managed_channel = &m_managed_channels[index];
        if (managed_channel->state != _managed_channel_state_none && transport_secure_address_compare(address, &managed_channel->secure_address))
        {
            assert_tag_debug_untracked_jul_11_2011(513, !managed_channel->owner_flags.test(owner_type));
            channel_index = index;
            break;
        }
    }
    if (channel_index == NONE)
    {
        for (long index = 0; index < k_network_maximum_managed_channels; ++index)
        {
            s_managed_channel * managed_channel = &m_managed_channels[index];
            if (managed_channel->state == _managed_channel_state_none)
            {
                channel_index = index;
                break;
            }
        }
        if (channel_index == NONE)
        {
            for (long index = 0; index < k_network_maximum_managed_channels; ++index)
            {
                s_managed_channel * managed_channel = &m_managed_channels[index];
                if (managed_channel->state != _managed_channel_state_none && managed_channel->owner_flags.is_clear())
                {
                    channel_index = index;
                    release_channel(channel_index);
                    assert_tag_debug_untracked_jul_11_2011(551, managed_channel->state==_managed_channel_state_none);
                    break;
                }
            }
        }
        if (channel_index != NONE)
        {
            s_managed_channel * managed_channel = &m_managed_channels[channel_index];
            assert_tag_debug_untracked_jul_11_2011(561, managed_channel->state==_managed_channel_state_none);
            {
                unsigned long const channel_flags = FLAG(_network_channel_flag_simulation_bit);
                char name[256];
                transport_secure_address_to_string(address, name, sizeof(name), false, false);
                managed_channel->channel.allocate(channel_flags, name, m_link, m_parent, m_message_gateway, m_message_handler, m_message_types,
                    reinterpret_cast<s_channel_configuration const *>(&get_network_configuration().sub_1750_group.sub_1750));
            }
            assert_tag_debug_untracked_jul_11_2011(575, managed_channel->flags.is_clear());
            assert_tag_debug_untracked_jul_11_2011(576, managed_channel->owner_flags.is_clear());
            assert_tag_debug_untracked_jul_11_2011(577, managed_channel->qos_attempt_index==NONE);
            managed_channel->state = _managed_channel_state_connecting;
            managed_channel->state_timestamp = network_time_get();
            managed_channel->owner_connection_identifier = NONE;
            managed_channel->secure_address = *address;
            managed_channel->connected_timestamp = network_time_get();
            managed_channel->undesired_connection_timer_0 = 0;
            managed_channel->undesired_connection_timer_1 = 0;
            managed_channel->last_packet_received_timestamp = NONE;
            managed_channel->rtt_average = 0.0f;
            managed_channel->rtt_field_1EE4 = 0.0f;
            managed_channel->rtt_field_1EE8 = 33.0f;
            managed_channel->rtt_field_1EDC = -1.0f;
            managed_channel->rtt_deviation = static_cast<float>(get_network_configuration().sub_1750_group.sub_176C.m_u32_17A0);
            managed_channel->rtt_field_1EE0 = -1.0f;
            managed_channel->current_timeout_ms = m_configuration->initial_packet_timeout_msec;
            managed_channel->channel.set_connection_packet_timeout(managed_channel->current_timeout_ms);
            managed_channel->stats_0.initialize(m_configuration->statistics_period_msec);
            managed_channel->stats_1.initialize(m_configuration->statistics_window_size);
            managed_channel->stats_2.initialize(m_configuration->statistics_period_msec);
            managed_channel->stats_3.initialize(m_configuration->statistics_period_msec);
            managed_channel->stats_4.initialize(m_configuration->statistics_window_size);
            managed_channel->stats_5.initialize(m_configuration->statistics_window_size);
            managed_channel->attempt_index = 0;
            managed_channel->secure_connection_owner_manager.initialize(m_message_gateway);
            discard_secure_connection(channel_index, false, _network_channel_closure_reason_none);
            network_bandwidth_desires_clear(channel_index);
            // The original allocator reloads and stores its selected index at +0x6D0.
            channel_index = channel_index;
        }
        if (channel_index == NONE)
        {
            generate_event(_event_error, "networking:channel_manager: unable to allocate managed channel for new connection to [%s]",
                transport_secure_address_get_string(address));
        }
    }
    if (channel_index != NONE)
    {
        s_managed_channel * managed_channel = &m_managed_channels[channel_index];
        assert_tag_debug_untracked_jul_11_2011(636, m_owners[owner_type].owner != NULL);
        managed_channel->owner_flags.set(owner_type, true);
        if (managed_channel->flags.test(_managed_channel_owners_connected_bit))
            m_owners[owner_type].owner->notify_channel_connection(channel_index, managed_channel->owner_connection_identifier, true);
    }
    return channel_index;
}


#include "omaha\render\render_debug_auto_graph.h"
extern void stream_handle_packet_event(long channel_index, e_network_packet_event event_type, long sequence_number, long size_bytes, long round_trip_msec, bool valid_rtt);


extern long managed_session_retrieve_security_information(
    transport_address const * address,
    e_transport_platform platform,
    s_transport_session_description * out_description,
    s_transport_secure_address * out_secure_address);

void c_network_channel_manager::handle_connect_request(
    transport_address const * incoming_address,
    s_network_message_connect_request const * message)
{
    c_network_channel_manager_internal * internal_manager = get_global_channel_manager();
    e_network_connect_refuse_reason refuse_reason = _network_connect_refuse_reason_none;
    e_transport_secure_connection conn_status = transport_secure_connection_status(incoming_address);

    if (conn_status != _transport_secure_connection_connected)
    {
        if (conn_status != _transport_secure_connection_unconnected)
        {
            generate_event(
                _event_error,
                "networking:channel_manager: unexpected secure connection status [%d] handling connect request",
                conn_status);
        }
        refuse_reason = _network_connect_refuse_reason_security_failed;
    }

    unsigned long new_channel_flags;
    if (refuse_reason == _network_connect_refuse_reason_none)
    {
        new_channel_flags = 0;
        SET_FLAG(new_channel_flags, 0, TEST_BIT(message->flags, 1));
        SET_FLAG(new_channel_flags, 1, TEST_BIT(message->flags, 0));
        SET_FLAG(new_channel_flags, 2, TEST_BIT(message->flags, 2));
        SET_FLAG(new_channel_flags, 3, TEST_BIT(message->flags, 3));
        if (!c_network_channel::valid_channel_flags(new_channel_flags))
        {
            refuse_reason = _network_connect_refuse_reason_invalid_channel_flags;
        }
    }

    if (refuse_reason == _network_connect_refuse_reason_none)
    {
        e_transport_platform peer_platform = _transport_platform_unknown;
        s_transport_session_description remote_session_description;
        s_transport_secure_address incoming_address_secure;
        bool channel_found = false;
        long incoming_session_index = managed_session_retrieve_security_information(
            incoming_address,
            peer_platform,
            &remote_session_description,
            &incoming_address_secure);

        if (incoming_session_index == NONE)
        {
            generate_event(
                _event_message,
                "networking:channel:connect: unable to locate a managed session that secures '%s'",
                transport_address_get_string(incoming_address));
            refuse_reason = _network_connect_refuse_reason_unknown_stranger;
        }
        else
        {
            long channel_index;
            for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
            {
                s_managed_channel * managed_channel = &internal_manager->m_managed_channels[channel_index];
                if (managed_channel->state != _managed_channel_state_none
                    && transport_secure_address_compare(&incoming_address_secure, &managed_channel->secure_address)
                    && !managed_channel->owner_flags.is_clear())
                {
                    c_network_channel * channel = &managed_channel->channel;
                    c_transport_address_list channel_addresses;
                    bool existing_channel_address_valid = channel->get_remote_address_list(&channel_addresses);
                    unsigned long existing_remote_identifier = channel->get_remote_identifier();
                    unsigned long identifier_delta = message->identifier - existing_remote_identifier;

                    vassert_tag_debug_untracked_jul_11_2011(2756, channel->allocated(), "channel->allocated()");
                    if (channel->closed())
                    {
                    }
                    else
                    {
                        bool incoming_address_matches_existing = false;
                        vassert_tag_debug_untracked_jul_11_2011(2770, existing_channel_address_valid, "existing_channel_address_valid");
                        c_transport_address_list_iterator list_iter;
                        channel_addresses.iterator_new(&list_iter);
                        transport_address candidate_addr;
                        while (channel_addresses.iterator_next(&list_iter, &candidate_addr))
                        {
                            if (transport_address_equivalent(incoming_address, &candidate_addr, false))
                            {
                                incoming_address_matches_existing = true;
                                break;
                            }
                        }

                        if (!incoming_address_matches_existing)
                        {
                            c_transport_address_list_iterator second_iterator;
                            channel_addresses.iterator_new(&second_iterator);
                            transport_address existing_addr;
                            s_transport_session_description existing_session_desc;
                            s_transport_secure_address saved_secure_address;
                            while (channel_addresses.iterator_next(&second_iterator, &existing_addr))
                            {
                                if (managed_session_retrieve_security_information(
                                    &existing_addr,
                                    peer_platform,
                                    &existing_session_desc,
                                    &saved_secure_address) != NONE)
                                {
                                    vassert_tag_debug_untracked_jul_11_2011(2810, transport_secure_address_compare(&saved_secure_address, &incoming_address_secure), "transport_secure_address_compare( &existing_secure_address, &incoming_secure_address)");
                                }
                                if (transport_secure_connection_status(&existing_addr) == _transport_secure_connection_connected)
                                {
                                    generate_event(
                                        _event_warning,
                                        "networking:channel:connect: new secure connection with existing ESTABLISHED secure connection (current '%s'/%d key [%s]) for '%s'/%d key [%s]",
                                        transport_address_get_string(&existing_addr),
                                        existing_remote_identifier,
                                        transport_secure_identifier_get_string(&remote_session_description.id),
                                        transport_address_get_string(incoming_address),
                                        message->identifier,
                                        transport_secure_identifier_get_string(&existing_session_desc.id));
                                }
                            }
                            generate_event(
                                _event_message,
                                "networking:channel:connect: new secure connection on incoming channel (current '%s'/%d key [%s]) for '%s'/%d key [%s]",
                                channel_addresses.get_description(),
                                existing_remote_identifier,
                                transport_secure_identifier_get_string(&remote_session_description.id),
                                transport_address_get_string(incoming_address),
                                message->identifier,
                                transport_secure_identifier_get_string(&existing_session_desc.id));
                            channel->close(static_cast<e_network_channel_closure_reason>(6));
                        }
                        else if (existing_remote_identifier == NONE)
                        {
                            generate_event(
                                _event_message,
                                "networking:channel:connect: establishing currently-open channel (current '%s'/%d, incoming '%s'/%d)",
                                channel_addresses.get_description(),
                                existing_remote_identifier,
                                transport_address_get_string(incoming_address),
                                message->identifier);
                        }
                        else if (identifier_delta > 0)
                        {
                            generate_event(
                                _event_message,
                                "networking:channel:connect: closing and reopening incoming channel (current '%s'/%d, incoming '%s'/%d)",
                                channel_addresses.get_description(),
                                existing_remote_identifier,
                                transport_address_get_string(incoming_address),
                                message->identifier);
                            channel->close(static_cast<e_network_channel_closure_reason>(6));
                        }
                        else if (identifier_delta < 0)
                        {
                            generate_event(
                                _event_warning,
                                "networking:channel:connect: ignoring old incoming channel (current '%s'/%d, incoming '%s'/%d)",
                                channel_addresses.get_description(),
                                existing_remote_identifier,
                                transport_address_get_string(incoming_address),
                                message->identifier);
                            refuse_reason = _network_connect_refuse_reason_old_identifier;
                        }
                        else
                        {
                            generate_event(
                                _event_message,
                                "networking:channel:connect: duplicate incoming channel (current '%s'/%d, incoming '%s'/%d)",
                                channel_addresses.get_description(),
                                existing_remote_identifier,
                                transport_address_get_string(incoming_address),
                                message->identifier);
                        }
                    }

                    if (refuse_reason == _network_connect_refuse_reason_none)
                    {
                        if (channel->closed())
                        {
                            bool found_owner = false;
                            for (long owner_index = 0; owner_index < k_network_channel_manager_owner_count; owner_index++)
                            {
                                if (internal_manager->m_owners[owner_index].managed_session_index == incoming_session_index)
                                {
                                    managed_channel->secure_connection_owner_manager.set_owner_by_address(
                                        static_cast<e_network_channel_manager_owner>(owner_index),
                                        incoming_address,
                                        &remote_session_description.id);
                                    found_owner = true;
                                    break;
                                }
                            }
                            if (!found_owner)
                            {
                                refuse_reason = _network_connect_refuse_reason_unknown_stranger;
                                generate_event(
                                    _event_warning,
                                    "networking:channel:connect: from '%s'/%d, we didn't find a matching owner session, rejecting this weirdo.",
                                    transport_address_get_string(incoming_address),
                                    message->identifier);
                            }
                            else
                            {
                                c_transport_address_list new_address_list;
                                managed_channel->secure_connection_owner_manager.get_secured_address_list(&new_address_list);
                                assert_tag_debug_untracked_jul_11_2011(2945, new_address_list.count() > 0);
                                channel->open(&new_address_list, false, NONE);
                                assert_tag_debug_untracked_jul_11_2011(2955, !TEST_BIT(new_channel_flags, _network_channel_transmit_only_bit) && !channel->is_transmit_only());
                                assert_tag_debug_untracked_jul_11_2011(2958, !TEST_BIT(new_channel_flags, _network_channel_receive_only_bit) && !channel->is_receive_only());
                                assert_tag_debug_untracked_jul_11_2011(2961, !TEST_BIT(new_channel_flags, _network_channel_voice_only_bit) && !channel->is_voice_only());
                                assert_tag_debug_untracked_jul_11_2011(2964, TEST_BIT(new_channel_flags, _network_channel_simulation_bit) && channel->simulation_can_be_established());
                                internal_manager->change_managed_channel_state(channel_index, _managed_channel_state_opening);
                                managed_channel->attempt_index = 0;
                                internal_manager->update_channel_connection_state(channel_index);
                            }
                        }

                        if (refuse_reason == _network_connect_refuse_reason_none)
                        {
                            c_transport_address_list peer_addresses;
                            unsigned long remote_channel_id = channel->get_remote_identifier();
                            bool has_channel_address = channel->get_remote_address_list(&peer_addresses);
                            vassert_tag_debug_untracked_jul_11_2011(2989, has_channel_address, "channel_address_valid");
                            bool addr_in_channel = false;
                            c_transport_address_list_iterator addr_iter;
                            peer_addresses.iterator_new(&addr_iter);
                            transport_address test_address;
                            while (peer_addresses.iterator_next(&addr_iter, &test_address))
                            {
                                if (transport_address_equivalent(&test_address, incoming_address, false))
                                {
                                    addr_in_channel = true;
                                    break;
                                }
                            }
                            vassert_tag_debug_untracked_jul_11_2011(3007, addr_in_channel, "incoming_address_valid_in_channel");
                            assert_tag_debug_untracked_jul_11_2011(3014, managed_channel->secure_connection_owner_manager.any_secured_owner_using_address( incoming_address));
                            vassert_tag_debug_untracked_jul_11_2011(3019, remote_channel_id==NONE || remote_channel_id==message->identifier, "channel_remote_identifier==NONE || channel_remote_identifier==message->channel_identifier");
                            generate_event(
                                _event_message,
                                "networking:channel:connect: incoming connection established (local %d) to '%s'/%d",
                                channel->get_identifier(),
                                transport_address_get_string(incoming_address),
                                message->identifier);
                            channel->establish(message->identifier);
                            internal_manager->update_channel_secure_state(channel_index);
                            internal_manager->update_channel_connection_state(channel_index);
                        }
                        else
                        {
                            vassert_tag_debug_untracked_jul_11_2011(3039, refuse_reason!=_network_connect_refuse_reason_none, "refuse_reason!=_network_connect_refuse_reason_none");
                        }
                    }

                    channel_found = true;
                    break;
                }
            }

            if (!channel_found)
            {
                char address_string[32];
                transport_secure_address_to_string(&incoming_address_secure, address_string, sizeof(address_string), true, true);
                generate_event(
                    _event_message,
                    "networking:channel:connect: unable to locate an managed channel that secures '%s'",
                    address_string);
                for (channel_index = 0; channel_index < k_network_maximum_managed_channels; channel_index++)
                {
                    s_managed_channel * managed_channel = &internal_manager->m_managed_channels[channel_index];
                    if (managed_channel->state != _managed_channel_state_none)
                    {
                        char managed_address_string[32];
                        transport_secure_address_to_string(&managed_channel->secure_address, managed_address_string, sizeof(managed_address_string), true, true);
                        generate_event(
                            _event_message,
                            "networking:channel:connect:     managed channel #%d address='%s', owner_flags=%X",
                            channel_index,
                            managed_address_string,
                            *reinterpret_cast<unsigned char const *>(&managed_channel->owner_flags));
                    }
                }
                refuse_reason = _network_connect_refuse_reason_unknown_stranger;
            }
        }
    }

    if (refuse_reason != _network_connect_refuse_reason_none)
    {
        generate_event(
            _event_message,
            "networking:channel:connect: incoming connection refused (%s) to '%s'",
            network_message_connect_refuse_get_reason_string(refuse_reason),
            transport_address_get_string(incoming_address));
        s_network_message_connect_refuse refuse_message;
        refuse_message.identifier = message->identifier;
        refuse_message.reason = refuse_reason;
        internal_manager->m_message_gateway->send_message_directed(
            incoming_address,
            static_cast<e_network_message_type>(5),
            sizeof(refuse_message),
            &refuse_message);
    }
}

void c_network_channel_manager::handle_packet_event(c_network_channel const * channel, e_network_packet_event event_type, long sequence_number,
    long size_bytes, long round_trip_msec, bool valid_rtt)
{
    c_network_channel_manager_internal * global_channel_manager = get_global_channel_manager();
    assert_tag_debug_untracked_jul_11_2011(4120, channel);
    s_managed_channel * managed_channel = global_channel_manager->find_managed_channel_by_channel(channel);
    long channel_index = find_channel_index_by_channel(channel);
    if (event_type == _network_packet_event_6 || event_type == _network_packet_event_1 || event_type == _network_packet_event_7 ||
        event_type == _network_packet_event_8 || event_type == _network_packet_event_2)
    {
        bool stream_active = stream_is_active(channel_index);
        assert_tag_debug_untracked_jul_11_2011(4132, managed_channel != NULL);
        managed_channel->stats_3.add_event(size_bytes);
        assert_tag_debug_untracked_jul_11_2011(4138, round_trip_msec>=0);
        if (valid_rtt && managed_channel->last_packet_received_timestamp != NONE)
        {
            managed_channel->stats_1.add_event(round_trip_msec);
            if (g_network_pretend_latency_msec != NONE)
                round_trip_msec = g_network_pretend_latency_msec;

            long latency_delta = static_cast<long>(round_trip_msec - managed_channel->rtt_average);
            long rtt_deviation_delta = static_cast<long>(abs(latency_delta) - managed_channel->rtt_deviation);
            float packets_per_second = managed_channel->stats_2.average_events_per_second();
            float expected_interval = 1.0f / real_max(packets_per_second, 1.0f);
            float tick_spacing = expected_interval / (1.0f / 30.0f);
            float alpha_scale = tick_spacing / 2.0f;
            float update_factor = global_channel_manager->m_configuration->rtt_update_factor;
            float variance_factor = get_network_configuration().sub_1750_group.sub_176C.m_f32_177C;
            update_factor *= alpha_scale;
            variance_factor *= alpha_scale;
            update_factor = real_pin(update_factor, 0.0f, 0.7f);
            variance_factor = real_pin(variance_factor, 0.0f, 0.7f);
            managed_channel->rtt_average += latency_delta * update_factor;
            managed_channel->rtt_deviation += rtt_deviation_delta * variance_factor;

            long dev_min_ms;
            long std_multiplier;
            std_multiplier = 0;
            dev_min_ms = 0;
            long timeout_minimum = 0;
            if (stream_active)
            {
                std_multiplier = get_network_configuration().sub_1750_group.sub_176C.m_u32_1780;
                dev_min_ms = get_network_configuration().sub_1750_group.sub_176C.m_u32_1784;
                timeout_minimum = get_network_configuration().sub_1750_group.sub_176C.m_u32_1788;
            }
            else
            {
                std_multiplier = get_network_configuration().sub_1750_group.sub_176C.m_u32_178C;
                dev_min_ms = get_network_configuration().sub_1750_group.sub_176C.m_u32_1790;
                timeout_minimum = get_network_configuration().sub_1750_group.sub_176C.m_u32_1794;
            }

            long total_timeout = static_cast<long>(managed_channel->rtt_average);
            {
                long deviation_timeout = static_cast<long>(global_channel_manager->get_managed_channel_rtt_deviation_sanitized(channel_index) * std_multiplier);
                deviation_timeout = deviation_timeout > dev_min_ms ? deviation_timeout : dev_min_ms;
                total_timeout += deviation_timeout;
            }
            {
                long reception_interval = static_cast<long>(managed_channel->rtt_field_1EE4 + managed_channel->rtt_field_1EE8 * 4.0f);
                total_timeout += 2 * reception_interval;
            }
            {
                float updates_per_second = global_channel_manager->m_time_statistics.average_events_per_second();
                long refresh_interval = static_cast<long>(1000.0f / (updates_per_second > 1.0f ? updates_per_second : 1.0f));
                long const sample_count = 2;
                total_timeout += sample_count * refresh_interval;
            }
            total_timeout = total_timeout > timeout_minimum ? total_timeout : timeout_minimum;
            assert_tag_debug_untracked_jul_11_2011(4293, total_timeout > 0);
            if (channel_index == g_net_debug_channel_to_graph)
            {
                render_debug_auto_graph("channel_packet_timeout", static_cast<float>(total_timeout), _auto_graph_domain_0);
                render_debug_auto_graph("channel_packet_reception_interval", managed_channel->rtt_field_1EE4, _auto_graph_domain_0);
                render_debug_auto_graph("channel_packet_reception_interval_deviation", managed_channel->rtt_field_1EE8, _auto_graph_domain_0);
                render_debug_auto_graph("channel_local_updates_per_second", global_channel_manager->m_time_statistics.average_events_per_second(), _auto_graph_domain_0);
                render_debug_auto_graph("channel_wire_average_rtt_msec", managed_channel->rtt_average, _auto_graph_domain_0);
                render_debug_auto_graph("channel_wire_average_rtt_fast_deviation_msec", managed_channel->rtt_deviation, _auto_graph_domain_0);
                render_debug_auto_graph("channel_wire_average_rtt_deviation_msec", global_channel_manager->get_managed_channel_rtt_deviation_sanitized(channel_index), _auto_graph_domain_0);
                render_debug_auto_graph("channel_wire_average_rtt_maximum_mini_period_deviation_msec", managed_channel->rtt_field_1EE0, _auto_graph_domain_0);
                render_debug_auto_graph("channel_per_packet_round_trip_msec", static_cast<float>(round_trip_msec), _auto_graph_domain_0);
            }
            managed_channel->current_timeout_ms = total_timeout;
            managed_channel->channel.set_connection_packet_timeout(total_timeout);
            if (!stream_active)
            {
                managed_channel->rtt_field_1EDC = managed_channel->rtt_deviation;
                managed_channel->rtt_field_1EE0 = managed_channel->rtt_deviation;
            }
        }
    }
    if (event_type == _network_packet_event_5)
        managed_channel->stats_4.add_event(1);
    if (event_type == _network_packet_event_1 || event_type == _network_packet_event_3)
        managed_channel->stats_4.add_event(0);
    stream_handle_packet_event(channel_index, event_type, sequence_number, size_bytes, round_trip_msec, valid_rtt);
}

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\delivery\\network_channel.h"

void * c_network_channel::operator new(unsigned int size, void * address)
{
    assert_tag_debug_untracked_jul_11_2011(201, size==sizeof(c_network_channel));
    return address;
}

bool c_network_channel::closed(void) const
{
    return get_state() <= _network_channel_state_closed;
}

bool c_network_channel::established(void) const
{
    return get_state() >= _network_channel_state_established;
}

unsigned long c_network_channel::get_remote_identifier(void) const
{
    return m_remote_identifier;
}

e_network_channel_closure_reason c_network_channel::closure_reason(void) const
{
    e_network_channel_closure_reason reason = _network_channel_closure_reason_none;
    if (closed())
    {
        vassert_tag_debug_untracked_jul_11_2011(461, m_closure_reason>_network_channel_closure_reason_none && m_closure_reason<k_network_channel_closure_reason_count, "m_channel_closure_reason>_network_channel_reason_none && m_channel_closure_reason<k_network_channel_reason_count");
        reason = m_closure_reason;
    }
    return reason;
}

bool c_network_channel::simulation_attached(void) const
{
    return m_simulation_interface != NULL;
}

bool c_network_channel::simulation_is_authority(void) const
{
    return m_simulation_interface && m_simulation_interface->is_authority();
}

bool c_network_channel::is_transmit_only(void) const
{
    return !closed() && TEST_BIT(m_channel_flags, _network_channel_flag_0_bit);
}

bool c_network_channel::is_receive_only(void) const
{
    return !closed() && TEST_BIT(m_channel_flags, _network_channel_flag_1_bit);
}

bool c_network_channel::is_voice_only(void) const
{
    return !closed() && TEST_BIT(m_channel_flags, _network_channel_flag_2_bit);
}

bool c_network_channel::simulation_can_be_established(void) const
{
    return !closed() && TEST_BIT(m_channel_flags, _network_channel_flag_simulation_bit);
}

bool c_network_channel::is_empty(void) const
{
    return !m_message_queues[_network_channel_message_queue_reliable].has_messages();
}

