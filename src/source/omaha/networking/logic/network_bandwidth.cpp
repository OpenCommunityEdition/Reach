/* ---------- headers */

#include "omaha\networking\logic\network_bandwidth.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\logic\network_bandwidth_estimation.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_globals.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_qos.h"

#include <math.h>
#include <string.h>
#include <time.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_bandwidth.cpp"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_network_quality_context, char, _network_quality_context_none, k_network_quality_context_count, s_network_quality_context_string_resolver> c_network_quality_context;
typedef c_enum<e_badness_type, char, _badness_type_host, k_badness_type_count, s_badness_type_string_resolver> c_badness_type;

struct s_network_bandwidth_globals
{
    bool initialized;                               // 0x0000
    c_network_channel_manager * channel_manager;    // 0x0004
    s_bandwidth_configuration const * configuration;// 0x0008
    bool has_lsp_statistics;                        // 0x000C
    s_network_quality_statistics statistics;        // 0x0010
    s_network_quality quality;                      // 0x1B70
    bool online_network_environment;                // 0x1BA4
    bool in_game;                                   // 0x1BA5
    bool tracking_active;                           // 0x1BA6
    unsigned long tracking_start_time;              // 0x1BA8
    long speculative_migration_count;               // 0x1BAC
    long last_speculative_migration_count;          // 0x1BB0
}; // 0x1BB8 (7096 B)

/* ---------- prototypes */

static void network_bandwidth_update_quality_from_channel_manager(void);
static void network_bandwidth_update_quality(void);
static void network_bandwidth_update_quality_from_machine_file(void);
static void network_bandwidth_tracking_begin(void);
static void network_bandwidth_tracking_end(void);
static void network_bandwidth_check_qos_for_connection_change(void);
static void network_bandwidth_in_game_changed(void);
static void compute_average_and_standard_deviation(long * values, long count, float * out_average, float * out_std_dev);

template<typename t_type, long k_maximum_count>
static void network_bandwidth_rotate_in_new_element(c_static_stack<t_type, k_maximum_count> * stack, t_type * element)
{
    if (stack->full())
    {
        memmove(stack->get(0), stack->get(1), stack->count() * stack->element_size());
        stack->pop();
    }
    stack->push_back(*element);
}

template<typename t_flags>
static void rotate_in_bits(t_flags * flags, bool bad, long num_bits)
{
    if (num_bits >= 1 && num_bits <= t_flags::k_maximum_count)
    {
        *flags <<= num_bits;
        flags->set_range(0, num_bits - 1, bad);
    }
    else
    {
        generate_event(_event_error, "networking:bandwidth: asked to rotate in %d bits, makes no sense", num_bits);
    }
}

template<typename t_flags>
static long count_lowest_run_in_flags(t_flags flags)
{
    bool lowest = flags.test(0);
    long count = 1;
    for (long bit = 1; bit < t_flags::k_maximum_count; bit++)
    {
        if (flags.test(bit) != lowest)
        {
            break;
        }
        else
        {
            count++;
        }
    }
    return count;
}

static e_network_quality_context operator++(e_network_quality_context & value, int)
{
    e_network_quality_context previous = value;
    value = static_cast<e_network_quality_context>(value + 1);
    return previous;
}

/* ---------- globals */

char const * network_quality_context_names[3] =
{
    "none",
    "buddies",
    "matchmaking"
};

char const * badness_type_names[k_badness_type_count] =
{
    "host",
    "client",
    "connectivity",
    "speculative_host_migration",
    "bridging",
    "cheating",
    "idle-controller",
    "host-throttling-downstream"
};

static s_network_bandwidth_globals network_bandwidth_globals;

/* ---------- public code */

void s_network_quality_context_string_resolver::to_string(e_network_quality_context value, c_static_string<64> * out_string)
{
#line 38
    assert_tag_debug_untracked_jul_11_2011(38, (long)value >= (long)c_network_quality_context::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(38, (long)value < (long)c_network_quality_context::k_maximum_value_plus_one);
    value = static_cast<e_network_quality_context>(PIN(value, _network_quality_context_none, k_network_quality_context_count - 1));
    out_string->set(network_quality_context_names[value + 1]);
}

void s_badness_type_string_resolver::to_string(e_badness_type value, c_static_string<64> * out_string)
{
#line 56
    assert_tag_debug_untracked_jul_11_2011(56, (long)value >= (long)c_badness_type::k_minimum_value);
    assert_tag_debug_untracked_jul_11_2011(56, (long)value < (long)c_badness_type::k_maximum_value_plus_one);
    value = static_cast<e_badness_type>(PIN(value, _badness_type_host, k_badness_type_count - 1));
    out_string->set(badness_type_names[value]);
}

bool network_bandwidth_initialize(c_network_channel_manager * channel_manager, s_bandwidth_configuration const * configuration)
{
#line 126
    assert_tag_debug_untracked_jul_11_2011(126, channel_manager);
#line 127
    assert_tag_debug_untracked_jul_11_2011(127, configuration);
    memset(&network_bandwidth_globals, 0, sizeof(network_bandwidth_globals));
    network_bandwidth_globals.channel_manager = channel_manager;
    network_bandwidth_globals.configuration = configuration;
    network_bandwidth_globals.online_network_environment = false;
    network_bandwidth_globals.has_lsp_statistics = false;
    network_bandwidth_globals.initialized = true;
    network_bandwidth_update_quality();
    return true;
}

void network_bandwidth_dispose(void)
{
    network_bandwidth_globals.initialized = false;
}

void network_bandwidth_update(void)
{
    bool track = false;
    bool in_game = false;

    network_bandwidth_update_quality_from_channel_manager();

    if (network_bandwidth_globals.online_network_environment &&
        game_in_progress() &&
        !game_is_playback() &&
        !game_is_ui_shell())
    {
        track = true;
    }

    if (track && !network_bandwidth_globals.tracking_active)
    {
        network_bandwidth_tracking_begin();
    }
    else if (!track && network_bandwidth_globals.tracking_active)
    {
        network_bandwidth_tracking_end();
    }

    if (!game_in_progress())
    {
        in_game = network_bandwidth_globals.in_game;
    }
    else if (!game_is_ui_shell())
    {
        in_game = true;
    }

    if (in_game && !network_bandwidth_globals.in_game)
    {
        generate_event(_event_message, "networking:bandwidth: resetting congestion bandwidth going into a game");
        network_bandwidth_globals.in_game = true;
        network_bandwidth_in_game_changed();
    }
    else if (!in_game && network_bandwidth_globals.in_game)
    {
        generate_event(_event_message, "networking:bandwidth: resetting congestion bandwidth leaving a game");
        network_bandwidth_globals.in_game = false;
        network_bandwidth_in_game_changed();
    }
}

void network_bandwidth_set_quality_statistics_from_LSP(s_network_quality_statistics const * statistics, bool force)
{
    if (!network_bandwidth_has_quality_statistics_from_LSP() ||
        force ||
        get_network_configuration().sub_1AF4.m_u8_1AFC)
    {
        bool had_local = false;
        s_bandwidth_local_measurement saved_local;
        generate_event(_event_message, "networking:bandwidth: network_bandwidth_set_quality_statistics_from_LSP().");
        if (!network_bandwidth_globals.has_lsp_statistics && network_bandwidth_globals.statistics.m_local_measurements.count() > 0)
        {
            saved_local = network_bandwidth_globals.statistics.m_local_measurements[0];
            had_local = true;
        }
        memcpy(&network_bandwidth_globals.statistics, statistics, sizeof(network_bandwidth_globals.statistics));
        network_bandwidth_globals.has_lsp_statistics = true;
        if (had_local)
        {
            network_bandwidth_rotate_in_new_element(&network_bandwidth_globals.statistics.m_local_measurements, &saved_local);
        }
        network_bandwidth_update_quality();
    }
}

bool network_bandwidth_has_quality_statistics_from_LSP(void)
{
    return network_bandwidth_globals.has_lsp_statistics;
}

s_network_quality_statistics const * network_bandwidth_get_quality_statistics(void)
{
    return &network_bandwidth_globals.statistics;
}

s_network_quality const * network_bandwidth_get_quality(void)
{
    return &network_bandwidth_globals.quality;
}

void network_bandwidth_set_online_network_environment(bool online)
{
#line 272
    assert_tag_debug_untracked_jul_11_2011(272, network_bandwidth_globals.channel_manager);
    network_bandwidth_globals.channel_manager->set_online_network_environment(online);
    network_bandwidth_globals.online_network_environment = online;
    network_bandwidth_update_quality();
}

bool network_bandwidth_get_online_network_environment(void)
{
    return network_bandwidth_globals.online_network_environment;
}

void network_bandwidth_notify_live_service_qos_measurement(s_transport_qos_result const * qos_result)
{
    s_network_quality_statistics * stats = &network_bandwidth_globals.statistics;
#line 293
    assert_tag_debug_untracked_jul_11_2011(293, qos_result);
#line 294
    assert_tag_debug_untracked_jul_11_2011(294, network_bandwidth_globals.initialized);
    generate_event(_event_message, "networking:bandwidth: record qos measurement (%d)", qos_result->m_upstream_bandwidth_bps);
    s_bandwidth_local_measurement measurement;
    measurement.m_timestamp = time(0);
    measurement.m_upstream_bandwidth_bps = qos_result->m_upstream_bandwidth_bps;
    measurement.m_nat_type = online_get_nat_type();
    measurement.m_wireless = (transport_is_wireless() != false);
    network_bandwidth_rotate_in_new_element(&stats->m_local_measurements, &measurement);
    network_bandwidth_update_quality();
}

void network_bandwidth_notify_local_machine_selected_as_matchmaking_game_host(void)
{
    network_bandwidth_globals.statistics.m_qos_connection_change_detected = false;
}

void network_bandwidth_record_badness(e_badness_type badness_type, bool bad, long num_bits, e_network_quality_context quality_context, char const * reason)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    s_network_quality_context_statistics * context_stats = 0;

    generate_event(
        _event_message,
        "networking:bandwidth: recording badness (badness type: %s, bad: %s, num_bits %d, quality context: %s, reason: \"%s\")",
        c_badness_type(badness_type).to_string().get_string(),
        bad ? "yes" : "no",
        num_bits,
        c_network_quality_context(quality_context).to_string().get_string(),
        reason);

    if (num_bits <= 0)
    {
        generate_event(_event_warning, "networking:bandwidth: asked to record %d bits of badness, makes no sense", num_bits);
    }

    if (badness_type != _badness_type_connectivity && badness_type != _badness_type_cheating)
    {
        context_stats = &statistics->m_context_statistics[quality_context];
    }

    switch (badness_type)
    {
    case _badness_type_host:
        rotate_in_bits(&context_stats->m_host_badness_history, bad, num_bits);
        break;
    case _badness_type_client:
        rotate_in_bits(&context_stats->m_client_badness_history, bad, num_bits);
        break;
    case _badness_type_connectivity:
        rotate_in_bits(&statistics->m_connectivity_badness_history, bad, num_bits);
        break;
    case _badness_type_speculative_host_migration:
        rotate_in_bits(&context_stats->m_speculative_migration_badness_history, bad, num_bits);
        break;
    case _badness_type_bridging:
        rotate_in_bits(&context_stats->m_bridging_badness_history, bad, num_bits);
        break;
    case _badness_type_cheating:
        rotate_in_bits(&statistics->m_cheating_badness_history, bad, num_bits);
        break;
    case _badness_type_idle_controller:
        rotate_in_bits(&context_stats->m_idle_controller_badness_history, bad, num_bits);
        break;
    case _badness_type_host_throttling_downstream:
        rotate_in_bits(&context_stats->m_host_throttling_downstream_badness_history, bad, num_bits);
        break;
    default:
#line 380
        halt_tag_debug_untracked_jul_11_2011(380, "unreachable");
        break;
    }
}

void network_bandwidth_record_speculative_host_migration_count(long count)
{
    if (network_bandwidth_globals.tracking_active &&
        network_bandwidth_globals.speculative_migration_count < count)
    {
        network_bandwidth_globals.speculative_migration_count = count;
    }
}

void s_network_quality_estimated::sanitize_for_encode(void)
{
    m_estimated_upstream_bps = PIN(m_estimated_upstream_bps / 1024, 0, 10240) * 1024;
    m_estimated_upstream_bps_reliability = PIN(m_estimated_upstream_bps_reliability, 0.0f, 1.0f);
    m_estimated_upstream_congestion_variance = PIN(m_estimated_upstream_congestion_variance, 0.0f, 1.0f);
    m_estimated_latency_ms = PIN(m_estimated_latency_ms, 0, 10240);
    m_estimated_latency_variance_ms = PIN(m_estimated_latency_variance_ms, 0, 1024);
    m_estimated_packet_loss_pct = PIN(m_estimated_packet_loss_pct, 0.0f, 100.0f);
    m_connectivity_badness_pct = PIN(m_connectivity_badness_pct, 0.0f, 100.0f);
    m_host_badness_pct = PIN(m_host_badness_pct, 0.0f, 100.0f);
    m_client_badness_pct = PIN(m_client_badness_pct, 0.0f, 100.0f);
}

void s_network_quality_estimated::encode(c_bitstream * packet) const
{
    packet->write_integer("estimated_upstream_kbps", m_estimated_upstream_bps / 1024, 14);
    packet->write_quantized_real("estimated_upstream_bps_reliability", m_estimated_upstream_bps_reliability, 0.0f, 1.0f, 9, false, true);
    packet->write_quantized_real("estimated_upstream_congestion_variance", m_estimated_upstream_congestion_variance, 0.0f, 1.0f, 9, false, true);
    packet->write_integer("estimated_latency_ms", m_estimated_latency_ms, 14);
    packet->write_integer("estimated_latency_variance_ms", m_estimated_latency_variance_ms, 11);
    packet->write_quantized_real("estimated_packet_loss_pct", m_estimated_packet_loss_pct, 0.0f, 100.0f, 9, false, true);
    packet->write_quantized_real("connectivity_badness_pct", m_connectivity_badness_pct, 0.0f, 100.0f, 9, false, true);
    packet->write_quantized_real("host_badness_pct", m_host_badness_pct, 0.0f, 100.0f, 9, false, true);
    packet->write_quantized_real("client_badness_pct", m_client_badness_pct, 0.0f, 100.0f, 9, false, true);
}

void s_network_quality_estimated::decode(c_bitstream * packet)
{
    m_estimated_upstream_bps = static_cast<long>(packet->read_integer("estimated_upstream_kbps", 14) * 1024);
    m_estimated_upstream_bps_reliability = packet->read_quantized_real("estimated_upstream_bps_reliability", 0.0f, 1.0f, 9, false, true);
    m_estimated_upstream_congestion_variance = packet->read_quantized_real("estimated_upstream_congestion_variance", 0.0f, 1.0f, 9, false, true);
    m_estimated_latency_ms = static_cast<long>(packet->read_integer("estimated_latency_ms", 14));
    m_estimated_latency_variance_ms = static_cast<long>(packet->read_integer("estimated_latency_variance_ms", 11));
    m_estimated_packet_loss_pct = packet->read_quantized_real("estimated_packet_loss_pct", 0.0f, 100.0f, 9, false, true);
    m_connectivity_badness_pct = packet->read_quantized_real("connectivity_badness_pct", 0.0f, 100.0f, 9, false, true);
    m_host_badness_pct = packet->read_quantized_real("host_badness_pct", 0.0f, 100.0f, 9, false, true);
    m_client_badness_pct = packet->read_quantized_real("client_badness_pct", 0.0f, 100.0f, 9, false, true);
}

bool s_network_quality_estimated::compare_and_sanitize(s_network_quality_estimated * other) const
{
    bool equal = true;
    equal = equal && c_bitstream::compare_quantized_reals(m_estimated_upstream_bps_reliability, other->m_estimated_upstream_bps_reliability, 0.0f, 1.0f, 9, false, true, false);
    equal = equal && c_bitstream::compare_quantized_reals(m_estimated_upstream_congestion_variance, other->m_estimated_upstream_congestion_variance, 0.0f, 100.0f, 9, false, true, false);
    equal = equal && c_bitstream::compare_quantized_reals(m_estimated_packet_loss_pct, other->m_estimated_packet_loss_pct, 0.0f, 100.0f, 9, false, true, false);
    equal = equal && c_bitstream::compare_quantized_reals(m_connectivity_badness_pct, other->m_connectivity_badness_pct, 0.0f, 100.0f, 9, false, true, false);
    equal = equal && c_bitstream::compare_quantized_reals(m_host_badness_pct, other->m_host_badness_pct, 0.0f, 100.0f, 9, false, true, false);
    equal = equal && c_bitstream::compare_quantized_reals(m_client_badness_pct, other->m_client_badness_pct, 0.0f, 100.0f, 9, false, true, false);
    if (equal)
    {
        other->m_estimated_upstream_bps_reliability = m_estimated_upstream_bps_reliability;
        other->m_estimated_upstream_congestion_variance = m_estimated_upstream_congestion_variance;
        other->m_estimated_packet_loss_pct = m_estimated_packet_loss_pct;
        other->m_connectivity_badness_pct = m_connectivity_badness_pct;
        other->m_host_badness_pct = m_host_badness_pct;
        other->m_client_badness_pct = m_client_badness_pct;
    }
    return equal;
}

void s_network_quality_live::sanitize_for_encode(void)
{
    m_current_upstream_congestion_bps = PIN(m_current_upstream_congestion_bps / 1024, 0, 10240) * 1024;
    m_current_average_latency_ms = PIN(m_current_average_latency_ms, 0.0f, 10240.0f);
    m_current_average_latency_variance_ms = PIN(m_current_average_latency_variance_ms, 0.0f, 1024.0f);
    m_current_average_packet_loss_pct = PIN(m_current_average_packet_loss_pct, 0.0f, 100.0f);
}

void s_network_quality_live::encode(c_bitstream * packet) const
{
    packet->write_integer("current_upstream_congestion_kbps", m_current_upstream_congestion_bps / 1024, 14);
    packet->write_integer("current_average_latency_ms", static_cast<unsigned long>(m_current_average_latency_ms), 14);
    packet->write_integer("current_average_latency_variance_ms", static_cast<unsigned long>(m_current_average_latency_variance_ms), 11);
    packet->write_quantized_real("current_average_packet_loss_pct", m_current_average_packet_loss_pct, 0.0f, 100.0f, 9, false, true);
}

bool s_network_quality_live::compare_and_sanitize(s_network_quality_live * other) const
{
    bool equal = true;
    equal = equal && c_bitstream::compare_quantized_reals(m_current_average_packet_loss_pct, other->m_current_average_packet_loss_pct, 0.0f, 100.0f, 9, false, true, false);
    if (equal)
    {
        other->m_current_average_packet_loss_pct = m_current_average_packet_loss_pct;
    }
    return equal;
}

void s_network_quality_live::decode(c_bitstream * packet)
{
    m_current_upstream_congestion_bps = static_cast<long>(packet->read_integer("current_upstream_congestion_kbps", 14) * 1024);
    m_current_average_latency_ms = static_cast<float>(packet->read_integer("current_average_latency_ms", 14));
    m_current_average_latency_variance_ms = static_cast<float>(packet->read_integer("current_average_latency_variance_ms", 11));
    m_current_average_packet_loss_pct = packet->read_quantized_real("current_average_packet_loss_pct", 0.0f, 100.0f, 9, false, true);
}

void s_network_quality::sanitize_for_encode(void)
{
    m_estimated.sanitize_for_encode();
    m_live.sanitize_for_encode();
}

void s_network_quality::encode(c_bitstream * packet) const
{
    m_estimated.encode(packet);
    m_live.encode(packet);
}

void s_network_quality::decode(c_bitstream * packet)
{
    m_estimated.decode(packet);
    m_live.decode(packet);
}

bool s_network_quality::compare_and_sanitize(s_network_quality * other) const
{
    return m_estimated.compare_and_sanitize(&other->m_estimated) &&
        m_live.compare_and_sanitize(&other->m_live);
}

bool s_measurement_metadata::valid(void)
{
    return true;
}

bool s_latency_measurement::valid(void)
{
    bool is_valid = true;
    return is_valid;
}

bool s_packet_loss_measurement::valid(void)
{
    bool is_valid = true;
    is_valid = is_valid && ((m_unknown_00 >= 0.0f && m_unknown_00 <= 100.0f) || (m_unknown_00 < 0.0f));
    is_valid = is_valid && ((m_unknown_04 >= 0.0f && m_unknown_04 <= 100.0f) || (m_unknown_04 < 0.0f));
    return is_valid;
}

bool s_bandwidth_host_measurement::valid(void)
{
    bool is_valid = true;
    is_valid = is_valid && m_metadata.valid();
    is_valid = is_valid && (m_unknown_10 >= 0 && m_unknown_10 < 100);
    is_valid = is_valid && (m_unknown_14 >= 0 && m_unknown_14 < 100);
    is_valid = is_valid && m_latency.valid();
    is_valid = is_valid && m_packet_loss.valid();
    return is_valid;
}

bool s_bandwidth_client_measurement::valid(void)
{
    bool is_valid = true;
    is_valid = is_valid && m_metadata.valid();
    is_valid = is_valid && m_latency_0.valid();
    is_valid = is_valid && m_packet_loss_0.valid();
    is_valid = is_valid && m_latency_1.valid();
    is_valid = is_valid && m_packet_loss_1.valid();
    return is_valid;
}

void network_bandwidth_quality_statistics_dump(void)
{
    if (!network_bandwidth_has_quality_statistics_from_LSP())
    {
        generate_event(_event_warning, "networking:bandwidth:quality: current quality statistics are local junk (not set yet from LSP).");
    }

    s_network_quality_statistics const * statistics = network_bandwidth_get_quality_statistics();

    generate_event(
        _event_warning,
        "networking:bandwidth:quality: connection bits=%d of %d(lowest %d is %d) ",
        statistics->m_connectivity_badness_history.count_set(),
        128,
        count_lowest_run_in_flags(statistics->m_connectivity_badness_history),
        statistics->m_connectivity_badness_history.test(0));

    for (e_network_quality_context context = _network_quality_context_buddies; context < k_network_quality_context_count; context++)
    {
        generate_event(
            _event_warning,
            "networking:bandwidth:quality: %s client=%d of %d(lowest %d is %d), squad host=%d of %d(lowest %d is %d), spec mig=%d of %d(lowest %d is %d), bridging=%d of %d(lowest %d is %d)",
            c_network_quality_context(context).to_string().get_string(),
            statistics->m_context_statistics[context].m_client_badness_history.count_set(),
            128,
            count_lowest_run_in_flags(statistics->m_context_statistics[context].m_client_badness_history),
            statistics->m_context_statistics[context].m_client_badness_history.test(0),
            statistics->m_context_statistics[context].m_host_badness_history.count_set(),
            128,
            count_lowest_run_in_flags(statistics->m_context_statistics[context].m_host_badness_history),
            statistics->m_context_statistics[context].m_host_badness_history.test(0),
            statistics->m_context_statistics[context].m_speculative_migration_badness_history.count_set(),
            128,
            count_lowest_run_in_flags(statistics->m_context_statistics[context].m_speculative_migration_badness_history),
            statistics->m_context_statistics[context].m_speculative_migration_badness_history.test(0),
            statistics->m_context_statistics[context].m_bridging_badness_history.count_set(),
            256,
            count_lowest_run_in_flags(statistics->m_context_statistics[context].m_bridging_badness_history),
            statistics->m_context_statistics[context].m_bridging_badness_history.test(0));
    }

    generate_event(
        _event_warning,
        "networking:bandwidth:quality: bandwidth history, %d local samples",
        statistics->m_local_measurements.count());

    for (e_network_quality_context context = _network_quality_context_buddies; context < k_network_quality_context_count; context++)
    {
        generate_event(
            _event_warning,
            "networking:bandwidth:quality: %s: %d host constrained measurements, %d host unconstrained measurements, %d client measurements",
            c_network_quality_context(context).to_string().get_string(),
            statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_constrained].count(),
            statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_unconstrained].count(),
            statistics->m_context_statistics[context].m_client_measurements.count());
    }

    for (long sample_index = 0; sample_index < statistics->m_local_measurements.count(); sample_index++)
    {
        generate_event(
            _event_warning,
            "networking:bandwidth:quality: qos upstream sample= %8d bps",
            statistics->m_local_measurements[sample_index].m_upstream_bandwidth_bps);
    }

    for (e_network_quality_context context = _network_quality_context_buddies; context < k_network_quality_context_count; context++)
    {
        for (long index = 0; index < statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_constrained].count(); index++)
        {
            generate_event(
                _event_warning,
                "networking:bandwidth:quality: (context %d) (constrained) highest= %8d bps congested= %8d bps",
                context,
                statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_constrained][index].m_highest_bps,
                statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_constrained][index].m_congested_bps);
        }

        for (long index = 0; index < statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_unconstrained].count(); index++)
        {
            generate_event(
                _event_warning,
                "networking:bandwidth:quality: (context %d) (unconstrained) highest= %8d bps",
                context,
                statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_unconstrained][index].m_highest_bps,
                statistics->m_context_statistics[context].m_host_measurements[_bandwidth_measurement_type_unconstrained][index].m_congested_bps);
        }
    }
}

void network_bandwidth_quality_statistics_clear(void)
{
    memset(&network_bandwidth_globals.statistics, 0, sizeof(network_bandwidth_globals.statistics));
}

void network_bandwidth_quality_set_connection_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_connectivity_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_squad_client_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_buddies].m_client_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_squad_bridging_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_buddies].m_bridging_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_squad_host_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_buddies].m_host_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_squad_speculative_migration_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_buddies].m_speculative_migration_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_group_client_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_matchmaking].m_client_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_group_host_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_matchmaking].m_host_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_group_speculative_migration_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_matchmaking].m_speculative_migration_badness_history, bad, num_bits);
}

void network_bandwidth_quality_set_group_bridging_badness_history(bool bad, short num_bits)
{
    s_network_quality_statistics * statistics = &network_bandwidth_globals.statistics;
    rotate_in_bits(&statistics->m_context_statistics[_network_quality_context_matchmaking].m_bridging_badness_history, bad, num_bits);
}

static void network_bandwidth_update_quality_from_channel_manager(void)
{
    s_network_quality * quality = &network_bandwidth_globals.quality;
    s_network_quality_live * network_live = &quality->m_live;
    c_network_channel_manager * channel_manager = network_bandwidth_globals.channel_manager;
    s_network_channel_manager_global_status status;
    channel_manager->get_global_status(&status);

    if (status.m_upstream_congestion_bps >= 0)
    {
        network_live->m_current_upstream_congestion_bps = status.m_upstream_congestion_bps;
    }
    if (status.m_average_latency_ms >= 0)
    {
        network_live->m_current_average_latency_ms = static_cast<float>(status.m_average_latency_ms);
    }
    if (status.m_average_latency_variance_ms >= 0)
    {
        network_live->m_current_average_latency_variance_ms = static_cast<float>(status.m_average_latency_variance_ms);
    }
    if (status.m_average_packet_loss_pct >= 0.0f)
    {
        network_live->m_current_average_packet_loss_pct = status.m_average_packet_loss_pct;
    }
}

static void network_bandwidth_update_quality(void)
{
    generate_event(_event_message, "networking:bandwidth: network_bandwidth_update_quality()");
    network_bandwidth_update_quality_from_machine_file();
    if (!network_bandwidth_globals.tracking_active)
    {
        network_bandwidth_globals.channel_manager->set_estimated_bandwidth(
            network_bandwidth_get_quality()->m_estimated.m_estimated_upstream_bps,
            network_bandwidth_get_quality()->m_estimated.m_estimated_upstream_bps_reliability,
            network_bandwidth_get_quality()->m_estimated.m_estimated_upstream_congestion_variance,
            false);
    }
    network_bandwidth_update_quality_from_channel_manager();
    network_bandwidth_check_qos_for_connection_change();
}

static void network_bandwidth_update_quality_from_machine_file(void)
{
    s_network_quality * cur_quality = &network_bandwidth_globals.quality;
    s_network_quality_estimated * est_quality = &cur_quality->m_estimated;
    s_network_quality_statistics const * stats = network_bandwidth_get_quality_statistics();

    est_quality->m_estimated_upstream_bps = static_cast<long>(network_bandwidth_estimate_upstream_bps(&est_quality->m_estimated_upstream_bps_reliability));
    est_quality->m_estimated_upstream_congestion_variance = network_bandwidth_estimate_upstream_congestion_variance();
    est_quality->m_estimated_latency_ms = static_cast<long>(network_bandwidth_estimate_latency_ms());
    est_quality->m_estimated_latency_variance_ms = static_cast<long>(network_bandwidth_estimate_latency_variance_ms());
    est_quality->m_estimated_packet_loss_pct = network_bandwidth_estimate_packet_loss_pct();

    float max_connectivity_badness = 0.0f;
    float max_host_pct = 0.0f;
    float client_pct = 0.0f;

    long bits_set = stats->m_connectivity_badness_history.count_set();
    max_connectivity_badness = (static_cast<float>(bits_set) * 100.0f) / 128.0f;

    for (long context = 0; context < k_network_quality_context_count; context++)
    {
        s_network_quality_context_statistics const * context_stats = &stats->m_context_statistics[context];
        bits_set = context_stats->m_client_badness_history.count_set();
        float ctx_badness = (static_cast<float>(bits_set) * 100.0f) / 128.0f;
        if (ctx_badness > client_pct)
        {
            client_pct = ctx_badness;
        }
        bits_set = context_stats->m_host_badness_history.count_set();
        ctx_badness = (static_cast<float>(bits_set) * 100.0f) / 128.0f;
        if (ctx_badness > max_host_pct)
        {
            max_host_pct = ctx_badness;
        }
    }

    est_quality->m_connectivity_badness_pct = max_connectivity_badness;
    est_quality->m_host_badness_pct = max_host_pct;
    est_quality->m_client_badness_pct = client_pct;
}

static void network_bandwidth_tracking_begin(void)
{
    if (network_bandwidth_globals.initialized)
    {
        generate_event(_event_message, "networking:bandwidth: bandwidth_tracking_begin");
        network_bandwidth_globals.channel_manager->reset_bandwidth();
        network_bandwidth_globals.tracking_active = true;
        network_bandwidth_globals.tracking_start_time = network_time_get();
        memset(&network_bandwidth_globals.speculative_migration_count, 0, sizeof(network_bandwidth_globals.speculative_migration_count));
    }
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

static void network_bandwidth_tracking_end(void)
{
    if (network_bandwidth_globals.tracking_active)
    {
        e_network_quality_context quality_context = _network_quality_context_none;
        e_bandwidth_measurement_type qos_measurement_type = static_cast<e_bandwidth_measurement_type>(NONE);
        s_network_quality const * active_net_quality = network_bandwidth_get_quality();
        long tracking_duration_msec = network_time_since(network_bandwidth_globals.tracking_start_time);
        float minimum_duration_msec = static_cast<float>(network_bandwidth_globals.configuration->m_minimum_tracking_duration_msec);
        long spec_delta_count = network_bandwidth_globals.speculative_migration_count - network_bandwidth_globals.last_speculative_migration_count;

        if (network_globals.m_bandwidth_tracking_minimum_duration_disabled)
        {
            minimum_duration_msec = 0.0f;
        }

        float min_tracking_sec = minimum_duration_msec / 1000.0f;

        generate_event(
            _event_message,
            "networking:bandwidth: bandwidth_tracking_end, period duration %dmsec, minimum required duration %dmsec",
            tracking_duration_msec,
            minimum_duration_msec);

        s_bandwidth_host_measurement host_result;
        memset(&host_result, 0, sizeof(host_result));
        s_bandwidth_client_measurement client_measurement;
        memset(&client_measurement, 0, sizeof(client_measurement));

        if (bool host_valid = network_bandwidth_globals.channel_manager->get_host_bandwidth_results(&host_result, &quality_context))
        {
            s_network_quality_context_statistics * host_context_stats = &network_bandwidth_globals.statistics.m_context_statistics[quality_context];
            c_static_stack<s_bandwidth_host_measurement, 16> * stack_host = 0;
            bool record_host = (static_cast<float>(host_result.m_metadata.m_duration_sec) >= min_tracking_sec);

#line 1128
            assert_tag_debug_untracked_jul_11_2011(1128, quality_context != _network_quality_context_none);
            if (record_host)
            {
                network_bandwidth_globals.channel_manager->record_host_badness_at_end_of_bandwidth_tracking();
            }

            if (host_result.m_congested_bps != NONE)
            {
                qos_measurement_type = _bandwidth_measurement_type_constrained;
            }
            else
            {
                qos_measurement_type = _bandwidth_measurement_type_unconstrained;
            }

            stack_host = &host_context_stats->m_host_measurements[qos_measurement_type];
            host_result.m_metadata.m_timestamp = time(0);

            if (qos_measurement_type == _bandwidth_measurement_type_unconstrained && stack_host->count() > 0)
            {
                bool lower_than_estimate = (host_result.m_highest_bps < active_net_quality->m_estimated.m_estimated_upstream_bps);
                if (lower_than_estimate)
                {
                    unsigned __int64 days_since_last = static_cast<unsigned __int64>(network_days_since(stack_host->get(stack_host->top())->m_metadata.m_timestamp));
                    if (days_since_last <= static_cast<unsigned __int64>(network_bandwidth_globals.configuration->m_recent_measurement_days))
                    {
                        record_host = false;
                        generate_event(
                            _event_message,
                            "networking:bandwidth: Discarding bandwidth measurement because it would lower our unconstrained average and we have other recent enough measurements (days since last %ld, new measurement %d bps, current estimate %d bps).",
                            days_since_last,
                            host_result.m_highest_bps,
                            active_net_quality->m_estimated.m_estimated_upstream_bps);
                    }
                }
            }

            if (spec_delta_count > 0 && qos_measurement_type == _bandwidth_measurement_type_unconstrained)
            {
                qos_measurement_type = _bandwidth_measurement_type_constrained;
                host_result.m_congested_bps = host_result.m_highest_bps;
                host_result.m_channel_max_count = host_result.m_highest_bps / 2;
                host_result.m_latency_last_stable_average = host_result.m_highest_bps;
            }

            if (qos_measurement_type == _bandwidth_measurement_type_constrained)
            {
                record_host = true;
            }

            generate_event(
                _event_message,
                "networking:bandwidth: end bandwidth tracking with host measurement (%d sec, type:%s, context:%s, highest:%d, congested:%d, channel_max_count:%d, latency_last_stable_average:%d, host_badness:%d). Result: %s",
                host_result.m_metadata.m_duration_sec,
                qos_measurement_type == _bandwidth_measurement_type_constrained ? "CONSTRAINED" : "UNCONSTRAINED",
                c_network_quality_context(quality_context).to_string().get_string(),
                host_result.m_highest_bps,
                host_result.m_congested_bps,
                host_result.m_unknown_14,
                host_result.m_latency.m_unknown_00,
                host_result.m_host_badness,
                record_host ? "RECORD" : "DISCARD");

            if (record_host)
            {
                network_bandwidth_rotate_in_new_element(stack_host, &host_result);
            }
        }
        else
        {
            generate_event(_event_message, "networking:bandwidth: end bandwidth tracking, host measurement unavailable.");
        }

        if (bool client_valid = network_bandwidth_globals.channel_manager->get_client_bandwidth_results(&client_measurement, &quality_context))
        {
            s_network_quality_context_statistics * client_ctx_stats = &network_bandwidth_globals.statistics.m_context_statistics[quality_context];
            c_static_stack<s_bandwidth_client_measurement, 8> * client_stack = &client_ctx_stats->m_client_measurements;
            bool should_record_client = (static_cast<float>(client_measurement.m_metadata.m_duration_sec) >= min_tracking_sec);
            if (should_record_client)
            {
                network_bandwidth_globals.channel_manager->record_client_badness_at_end_of_bandwidth_tracking();
            }
#line 1244
            assert_tag_debug_untracked_jul_11_2011(1244, quality_context != _network_quality_context_none);
            client_measurement.m_metadata.m_timestamp = time(0);
            generate_event(
                _event_message,
                "networking:bandwidth: end bandwidth tracking with client measurement (duration:%d sec / context:%s / result:%s). ",
                client_measurement.m_metadata.m_duration_sec,
                c_network_quality_context(quality_context).to_string().get_string(),
                should_record_client ? "RECORD" : "DISCARD");
            if (should_record_client)
            {
                network_bandwidth_rotate_in_new_element(client_stack, &client_measurement);
            }
        }
        else
        {
            generate_event(_event_message, "networking:bandwidth: end bandwidth tracking, client measurement unavailable.");
        }

        if (quality_context == _network_quality_context_matchmaking)
        {
            if (static_cast<float>(tracking_duration_msec) >= minimum_duration_msec)
            {
                network_bandwidth_record_badness(_badness_type_cheating, false, 1, _network_quality_context_none, "cheating dilution");
                network_bandwidth_record_badness(_badness_type_host_throttling_downstream, false, 1, quality_context, "dilution");
                if (spec_delta_count == 0)
                {
                    network_bandwidth_record_badness(_badness_type_speculative_host_migration, false, 1, quality_context, "no speculative migration occurred");
                }
            }
            if (spec_delta_count > 0)
            {
                long max_count = 3;
                long capped_count = (spec_delta_count > 3) ? 3 : spec_delta_count;
                network_bandwidth_record_badness(_badness_type_speculative_host_migration, true, capped_count, quality_context, "speculative migrations occurred");
                network_bandwidth_globals.last_speculative_migration_count += spec_delta_count;
            }
            if (static_cast<float>(tracking_duration_msec) >= minimum_duration_msec)
            {
                network_bandwidth_record_badness(_badness_type_bridging, false, 1, quality_context, "end of long game");
            }
        }
        else
        {
            network_bandwidth_globals.last_speculative_migration_count = network_bandwidth_globals.speculative_migration_count;
        }

        network_bandwidth_globals.channel_manager->reset_bandwidth();
        network_bandwidth_globals.tracking_active = false;
        network_bandwidth_update_quality();
    }

    network_banhammer_upload_network_statistics();
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

static void network_bandwidth_check_qos_for_connection_change(void)
{
    if (network_bandwidth_has_quality_statistics_from_LSP())
    {
        s_network_quality_statistics const * statistics = network_bandwidth_get_quality_statistics();
        long min_recent = 8;
        long threshold_days = 7;

        if (!statistics->m_qos_connection_change_detected &&
            statistics->m_local_measurements.count() >= 16)
        {
            s_bandwidth_local_measurement const * threshold_sample = statistics->m_local_measurements.get(statistics->m_local_measurements.count() - 8);
            if (network_days_since(threshold_sample->m_timestamp) > 7)
            {
                long count_recent = 0;
                long total_old = 0;
                long old_samples[32];
                long recent_samples[8];

                for (long i = 0; i < 8; i++)
                {
                    s_bandwidth_local_measurement const * sample = statistics->m_local_measurements.get(statistics->m_local_measurements.count() - (i + 1));
                    recent_samples[count_recent++] = sample->m_upstream_bandwidth_bps;
                }
                for (long i = 0; i < statistics->m_local_measurements.count() - 8; i++)
                {
                    s_bandwidth_local_measurement const * sample = statistics->m_local_measurements.get(i);
                    old_samples[total_old++] = sample->m_upstream_bandwidth_bps;
                }

                {
                    float new_deviation;
                    float old_avg;
                    float new_avg;
                    float old_sd;

                    compute_average_and_standard_deviation(old_samples, total_old, &old_avg, &old_sd);
                    compute_average_and_standard_deviation(recent_samples, count_recent, &new_avg, &new_deviation);

                    if (fabsf(new_avg - old_avg) > static_cast<float>(network_bandwidth_globals.configuration->m_qos_change_min_delta_bps) &&
                        new_deviation <= new_avg * network_bandwidth_globals.configuration->m_qos_change_new_std_dev_factor &&
                        old_sd < old_avg * network_bandwidth_globals.configuration->m_qos_change_old_std_dev_factor)
                    {
                        network_bandwidth_globals.statistics.m_qos_connection_change_detected = true;
                        network_bandwidth_globals.statistics.m_qos_connection_change_timestamp = time(0);
                    }
                }
            }
        }
    }
}

static void network_bandwidth_in_game_changed(void)
{
    network_bandwidth_globals.channel_manager->reset_congestion_bandwidth();
    network_session_interface_clear_speculative_migration_history();
    memset(&network_bandwidth_globals.last_speculative_migration_count, 0, sizeof(network_bandwidth_globals.last_speculative_migration_count));
}

static void compute_average_and_standard_deviation(long * values, long count, float * out_average, float * out_std_dev)
{
    long sum = 0;
    float average = 0.0f;
    float var = 0.0f;
    float standard_deviation = 0.0f;

    if (count > 1)
    {
        for (long i = 0; i < count; i++)
        {
            sum += values[i];
        }
        average = static_cast<float>(sum) / static_cast<float>(count);
        for (long i = 0; i < count; i++)
        {
            var += (static_cast<float>(values[i]) - average) * (static_cast<float>(values[i]) - average);
        }
        var /= static_cast<float>(count - 1);
        standard_deviation = sqrtf(var);
    }
    else if (count == 1)
    {
        average = static_cast<float>(values[0]);
        standard_deviation = 0.0f;
    }

    *out_average = average;
    *out_std_dev = standard_deviation;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
