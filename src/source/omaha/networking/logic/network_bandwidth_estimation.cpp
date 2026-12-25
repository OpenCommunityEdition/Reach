/* ---------- headers */

#include "omaha\networking\logic\network_bandwidth_estimation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"

#include <time.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\network_bandwidth_estimation.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

float build_and_compute_weighted_average_simple(e_sample_peer_type sample_peer_type, e_sample_client_data_type sample_client_data_type, e_bandwidth_measurement_type host_bandwidth_measurement_type, e_network_quality_context quality_context, e_sample_type sample_type);
float build_and_compute_weighted_average(e_sample_peer_type sample_peer_type, e_sample_client_data_type sample_client_data_type, e_bandwidth_measurement_type host_bandwidth_measurement_type, e_network_quality_context quality_context, e_sample_type sample_type, float minimum_value, float * out_total_weight);
float weighted_average(s_weighted_sample const * weighted_sample_array, long weighted_sample_count, float minimum_value, float * out_total_weight);
float weighted_sum(s_weighted_sample const * weighted_sample_array, long weighted_sample_count, float minimum_value, float * out_total_weight);
void build_weighted_sample_set(e_sample_peer_type sample_peer_type, e_sample_client_data_type sample_client_data_type, e_bandwidth_measurement_type host_bandwidth_measurement_type, e_network_quality_context quality_context, e_sample_type sample_type, s_weighted_sample * weighted_sample_array, long * inout_weighted_sample_count);
float get_weight_for_sample(e_sample_type sample_type, unsigned __int64 timestamp, float sample_value);
float get_host_sample(s_bandwidth_host_measurement const * measurement, e_sample_type sample_type);
float get_latency_sample(s_latency_measurement const * measurement, e_sample_type sample_type);
float get_packet_loss_sample(s_packet_loss_measurement const * measurement, e_sample_type sample_type);
float get_client_sample(s_bandwidth_client_measurement const * measurement, e_sample_type sample_type, e_sample_client_data_type sample_client_data_type);
float get_local_sample(s_bandwidth_local_measurement const * measurement, e_sample_type sample_type);
float get_upstream_congested(e_network_quality_context quality_context, float * out_total_weight);
float get_upstream_peak(e_network_quality_context quality_context, float minimum_upstream_bps, float * out_total_weight);
float get_matchmaking_weighted_average(e_sample_type sample_type, float minimum_total_weight, float * out_total_weight);
float get_host_constrained_and_unconstrained(e_network_quality_context quality_context, e_sample_type sample_type, float * out_total_weight);
float get_client_loaded_and_unloaded(e_network_quality_context quality_context, e_sample_type sample_type, float * out_total_weight);

/* ---------- globals */

/* ---------- public code */

float network_bandwidth_estimate_upstream_bps(float * out_reliability)
{
    s_host_selection_configuration const * configuration = &get_network_configuration().host_selection;
    float estimated_upstream_bps = 0.0f;
    float baseline_upstream_bps = 0.0f;
    float congested_weight;
    float congested_average;
    float peak_weight;
    float peak_average;

    if (out_reliability != NULL)
    {
        *out_reliability = 0.0f;
    }

    {
        float matchmaking_weight;
        float matchmaking_upstream_bps = get_upstream_congested(_network_quality_context_matchmaking, &matchmaking_weight);
        float buddies_weight;
        float buddies_upstream_bps = get_upstream_congested(_network_quality_context_buddies, &buddies_weight);
        float matchmaking_context_multiplier = get_network_configuration().host_selection.m_f32_03FC;
        float buddies_context_multiplier = get_network_configuration().host_selection.m_f32_0400;

        congested_weight = buddies_weight * buddies_context_multiplier + matchmaking_weight * matchmaking_context_multiplier;
        congested_average = buddies_upstream_bps * buddies_weight * buddies_context_multiplier + matchmaking_upstream_bps * matchmaking_weight * matchmaking_context_multiplier;
        if (!realcmp(congested_weight, 0.0f))
        {
            congested_average = congested_average / congested_weight;
        }
    }

    if (!realcmp(congested_weight, 0.0f))
    {
        baseline_upstream_bps = congested_average;
    }
    else
    {
        baseline_upstream_bps = static_cast<float>(configuration->m_u32_000C * 1024);
    }

    {
        float matchmaking_weight;
        float matchmaking_peak_upstream_bps = get_upstream_peak(_network_quality_context_matchmaking, baseline_upstream_bps, &matchmaking_weight);
        float buddies_weight;
        float buddies_peak_upstream_bps = get_upstream_peak(_network_quality_context_buddies, baseline_upstream_bps, &buddies_weight);
        float matchmaking_context_multiplier = get_network_configuration().host_selection.m_f32_0404;
        float buddies_context_multiplier = get_network_configuration().host_selection.m_f32_0408;

        peak_weight = matchmaking_weight * matchmaking_context_multiplier + buddies_weight * buddies_context_multiplier;
        peak_average = matchmaking_peak_upstream_bps * matchmaking_weight * matchmaking_context_multiplier + buddies_peak_upstream_bps * buddies_weight * buddies_context_multiplier;
        if (!realcmp(peak_weight, 0.0f))
        {
            peak_average = peak_average / peak_weight;
            assert_tag_debug_untracked_jul_11_2011(255, peak_average >= baseline_upstream_bps);
        }
    }

    {
        float total_weight = congested_weight + peak_weight + configuration->m_f32_001C;

        estimated_upstream_bps += congested_average * congested_weight;
        estimated_upstream_bps += peak_average * peak_weight;
        estimated_upstream_bps += static_cast<float>(configuration->m_u32_000C * 1024) * configuration->m_f32_001C;
        if (!realcmp(total_weight, 0.0f))
        {
            estimated_upstream_bps /= total_weight;
            if (out_reliability != NULL)
            {
                *out_reliability = real_map_linear_intervals(0.1f, 1.0f, 1.0f, 0.0f, configuration->m_f32_001C / total_weight);
            }

            if (peak_average > baseline_upstream_bps)
            {
                float congested_fraction = congested_weight / total_weight;
                float upstream_boost_bps = static_cast<float>(get_network_configuration().host_selection.m_u32_040C);
                float original_upstream_bps = estimated_upstream_bps;

                estimated_upstream_bps += real_map_linear_intervals(1.0f, 0.0f, 0.0f, upstream_boost_bps, congested_fraction);
                generate_event(_event_message, "networking:bandwidth:estimation: Boosting estimated upstream from %.2f to %.2f because only %.2f%% of our sample weight comes from congested samples.",
                    original_upstream_bps, estimated_upstream_bps, congested_fraction * 100.0f);
            }

            if (network_bandwidth_has_quality_statistics_from_LSP() && network_bandwidth_get_quality_statistics()->m_qos_connection_change_detected)
            {
                long connection_change_boost_bps = get_network_configuration().host_selection.m_u32_0410;

                estimated_upstream_bps += static_cast<float>(connection_change_boost_bps);
                generate_event(_event_message, "networking:bandwidth:estimation: Boosting estimated upstream from %.2f to %.2f because qos signaled connection change.",
                    estimated_upstream_bps - static_cast<float>(connection_change_boost_bps), estimated_upstream_bps);
            }
        }
    }

    return estimated_upstream_bps;
}

float network_bandwidth_estimate_upstream_congestion_variance(void)
{
    float estimated_upstream_congestion_variance = 0.0f;

    estimated_upstream_congestion_variance = build_and_compute_weighted_average_simple(_sample_peer_type_host, _sample_client_data_type_none, _bandwidth_measurement_type_constrained, _network_quality_context_matchmaking, _sample_type_congestion_variance);
    assert_tag_debug_untracked_jul_11_2011(358, IN_RANGE_INCLUSIVE(estimated_upstream_congestion_variance, 0.0f, 1.0f));

    return estimated_upstream_congestion_variance;
}

float network_bandwidth_estimate_latency_ms(void)
{
    float minimum_total_weight = get_network_configuration().host_selection.m_f32_0414;

    return get_matchmaking_weighted_average(_sample_type_latency, minimum_total_weight, NULL);
}

float network_bandwidth_estimate_latency_variance_ms(void)
{
    float minimum_total_weight = get_network_configuration().host_selection.m_f32_0418;

    return get_matchmaking_weighted_average(_sample_type_latency_variance, minimum_total_weight, NULL);
}

float network_bandwidth_estimate_packet_loss_pct(void)
{
    float minimum_total_weight = get_network_configuration().host_selection.m_f32_041C;

    return get_matchmaking_weighted_average(_sample_type_packet_loss, minimum_total_weight, NULL);
}

long network_days_since(unsigned __int64 timestamp)
{
    unsigned __int64 seconds = static_cast<unsigned __int64>(difftime(time(NULL), timestamp));
    long days_old = static_cast<long>(seconds / (24 * 60 * 60));

    return days_old;
}

long network_weeks_since(unsigned __int64 timestamp)
{
    long const k_days_per_week = 7;

    return network_days_since(timestamp) / k_days_per_week;
}

/* ---------- private code */

float build_and_compute_weighted_average_simple(e_sample_peer_type sample_peer_type, e_sample_client_data_type sample_client_data_type, e_bandwidth_measurement_type host_bandwidth_measurement_type, e_network_quality_context quality_context, e_sample_type sample_type)
{
    return build_and_compute_weighted_average(sample_peer_type, sample_client_data_type, host_bandwidth_measurement_type, quality_context, sample_type, 0.0f, NULL);
}

float build_and_compute_weighted_average(e_sample_peer_type sample_peer_type, e_sample_client_data_type sample_client_data_type, e_bandwidth_measurement_type host_bandwidth_measurement_type, e_network_quality_context quality_context, e_sample_type sample_type, float minimum_value, float * out_total_weight)
{
    s_static_array<s_weighted_sample, k_maximum_weighted_sample_count> samples;
    long sample_count = samples.get_count();

    build_weighted_sample_set(sample_peer_type, sample_client_data_type, host_bandwidth_measurement_type, quality_context, sample_type, samples.get_elements(), &sample_count);

    return weighted_average(samples.get_elements(), sample_count, minimum_value, out_total_weight);
}

float weighted_average(s_weighted_sample const * weighted_sample_array, long weighted_sample_count, float minimum_value, float * out_total_weight)
{
    float weight_sum = 0.0f;
    float value_sum = weighted_sum(weighted_sample_array, weighted_sample_count, minimum_value, &weight_sum);
    float average = value_sum;

    if (!realcmp(weight_sum, 0.0f))
    {
        average = value_sum / weight_sum;
    }

    if (out_total_weight != NULL)
    {
        *out_total_weight = weight_sum;
    }

    return average;
}

float weighted_sum(s_weighted_sample const * weighted_sample_array, long weighted_sample_count, float minimum_value, float * out_total_weight)
{
    float sum = 0.0f;
    float total_weight = 0.0f;

    for (long sample_index = 0; sample_index < weighted_sample_count; sample_index++)
    {
        if (weighted_sample_array[sample_index].value >= minimum_value)
        {
            sum += weighted_sample_array[sample_index].value * weighted_sample_array[sample_index].weight;
            total_weight += weighted_sample_array[sample_index].weight;
        }
    }

    if (out_total_weight != NULL)
    {
        *out_total_weight = total_weight;
    }

    return sum;
}

void build_weighted_sample_set(e_sample_peer_type sample_peer_type, e_sample_client_data_type sample_client_data_type, e_bandwidth_measurement_type host_bandwidth_measurement_type, e_network_quality_context quality_context, e_sample_type sample_type, s_weighted_sample * weighted_sample_array, long * inout_weighted_sample_count)
{
    s_network_quality_statistics const * statistics = network_bandwidth_get_quality_statistics();
    long weighted_sample_array_length = *inout_weighted_sample_count;
    long weighted_sample_count = 0;
    long sample_count = 0;
    long max_count = 0;
    s_network_quality_context_statistics const * context_statistics = &statistics->m_context_statistics[quality_context];

    switch (sample_peer_type)
    {
    case _sample_peer_type_host:
        assert_tag_debug_untracked_jul_11_2011(737, quality_context!=_network_quality_context_none);
        assert_tag_debug_untracked_jul_11_2011(738, sample_client_data_type==_sample_client_data_type_none);
        assert_tag_debug_untracked_jul_11_2011(739, host_bandwidth_measurement_type!=_bandwidth_measurement_type_none);
        sample_count = context_statistics->m_host_measurements[host_bandwidth_measurement_type].count();
        max_count = context_statistics->m_host_measurements[host_bandwidth_measurement_type].maximum_count();
        break;
    case _sample_peer_type_client:
        assert_tag_debug_untracked_jul_11_2011(745, quality_context!=_network_quality_context_none);
        assert_tag_debug_untracked_jul_11_2011(746, sample_client_data_type!=_sample_client_data_type_none);
        assert_tag_debug_untracked_jul_11_2011(747, host_bandwidth_measurement_type==_bandwidth_measurement_type_none);
        sample_count = context_statistics->m_client_measurements.count();
        max_count = context_statistics->m_client_measurements.maximum_count();
        break;
    case _sample_peer_type_local:
        assert_tag_debug_untracked_jul_11_2011(753, quality_context==_network_quality_context_none);
        assert_tag_debug_untracked_jul_11_2011(754, sample_client_data_type==_sample_client_data_type_none);
        assert_tag_debug_untracked_jul_11_2011(755, host_bandwidth_measurement_type==_bandwidth_measurement_type_none);
        sample_count = statistics->m_local_measurements.count();
        max_count = statistics->m_local_measurements.maximum_count();
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(761, "unreachable");
        break;
    }

    assert_tag_debug_untracked_jul_11_2011(766, weighted_sample_array_length >= max_count);

    for (long sample_index = 0; sample_index < sample_count; sample_index++)
    {
        s_weighted_sample * weighted_sample = &weighted_sample_array[weighted_sample_count];
        weighted_sample_count++;
        unsigned __int64 timestamp = time(NULL);

        switch (sample_peer_type)
        {
        case _sample_peer_type_host:
        {
            s_bandwidth_host_measurement const * host_measurement = &context_statistics->m_host_measurements[host_bandwidth_measurement_type][sample_index];
            weighted_sample->value = get_host_sample(host_measurement, sample_type);
            timestamp = host_measurement->m_metadata.m_timestamp;
            break;
        }
        case _sample_peer_type_client:
        {
            s_bandwidth_client_measurement const * client_measurement = &context_statistics->m_client_measurements[sample_index];
            weighted_sample->value = get_client_sample(client_measurement, sample_type, sample_client_data_type);
            timestamp = client_measurement->m_metadata.m_timestamp;
            break;
        }
        case _sample_peer_type_local:
        {
            s_bandwidth_local_measurement const * local_measurement = &statistics->m_local_measurements[sample_index];
            weighted_sample->value = get_local_sample(local_measurement, sample_type);
            break;
        }
        default:
            halt_tag_debug_untracked_jul_11_2011(802, "unreachable");
            break;
        }

        weighted_sample->weight = get_weight_for_sample(sample_type, timestamp, weighted_sample->value);
    }

    *inout_weighted_sample_count = weighted_sample_count;
}

float get_weight_for_sample(e_sample_type sample_type, unsigned __int64 timestamp, float sample_value)
{
    long days_old = network_days_since(timestamp);
    float computed_weight = 0.0f;
    s_host_selection_configuration const * configuration = &get_network_configuration().host_selection;
    s_bandwidth_sample_weight_configuration const * weight_range = NULL;

    switch (sample_type)
    {
    case _sample_type_upstream_bandwidth:
        assert_tag_debug_untracked_jul_11_2011(433, 0);
        break;
    case _sample_type_0:
        assert_tag_debug_untracked_jul_11_2011(438, 0);
        break;
    case _sample_type_latency:
        if (IN_RANGE_INCLUSIVE(sample_value, 0.0f, 10000.0f))
        {
            weight_range = &configuration->m_latency_sample_weight;
        }
        break;
    case _sample_type_latency_variance:
        if (IN_RANGE_INCLUSIVE(sample_value, 0.0f, 500.0f))
        {
            weight_range = &configuration->m_latency_sample_weight;
        }
        break;
    case _sample_type_packet_loss:
        if (IN_RANGE_INCLUSIVE(sample_value, 0.0f, 100.0f))
        {
            weight_range = &configuration->m_packet_loss_sample_weight;
        }
        break;
    case _sample_type_congested_bandwidth:
        if (IN_RANGE_INCLUSIVE(sample_value, 0.0f, 10485760.0f))
        {
            weight_range = &configuration->m_congested_bandwidth_sample_weight;
        }
        break;
    case _sample_type_congestion_variance:
        if (IN_RANGE_INCLUSIVE(sample_value, 0.0f, 1.0f))
        {
            weight_range = &configuration->m_congested_bandwidth_sample_weight;
        }
        break;
    case _sample_type_peak_bandwidth:
        if (IN_RANGE_INCLUSIVE(sample_value, 0.0f, 10485760.0f))
        {
            weight_range = &configuration->m_peak_bandwidth_sample_weight;
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(478, "unreachable");
        break;
    }

    if (weight_range != NULL)
    {
        computed_weight = real_map_linear_intervals(
            static_cast<float>(weight_range->minimum_age_days),
            static_cast<float>(weight_range->maximum_age_days),
            weight_range->weight_at_minimum_age,
            weight_range->weight_at_maximum_age,
            static_cast<float>(days_old));
    }
    else
    {
        computed_weight = 0.0f;
    }

    return computed_weight;
}

float get_host_sample(s_bandwidth_host_measurement const * measurement, e_sample_type sample_type)
{
    float result = 0.0f;

    switch (sample_type)
    {
    case _sample_type_latency:
    case _sample_type_latency_variance:
        result = get_latency_sample(&measurement->m_latency, sample_type);
        break;
    case _sample_type_packet_loss:
        result = get_packet_loss_sample(&measurement->m_packet_loss, sample_type);
        break;
    case _sample_type_congested_bandwidth:
        result = static_cast<float>(measurement->m_congested_bps);
        break;
    case _sample_type_congestion_variance:
        if (measurement->m_congested_bps > 0)
        {
            long congestion_range = measurement->m_latency_last_stable_average - measurement->m_channel_max_count;
            result = static_cast<float>(congestion_range / measurement->m_congested_bps);
            result = real_pin(result, 0.0f, 1.0f);
        }
        else
        {
            result = 0.0f;
            generate_event(_event_error, "networking:bandwidth: Trying to gather congestion variance from a non-congesting sample.");
        }
        break;
    case _sample_type_peak_bandwidth:
        result = static_cast<float>(measurement->m_highest_bps);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(588, "unreachable");
        break;
    }

    return result;
}

float get_latency_sample(s_latency_measurement const * measurement, e_sample_type sample_type)
{
    float result = 0.0f;

    switch (sample_type)
    {
    case _sample_type_latency:
        result = static_cast<float>(measurement->m_unknown_00);
        result = real_pin(result, 0.0f, 10240.0f);
        break;
    case _sample_type_latency_variance:
        result = static_cast<float>(measurement->m_latency_variance_ms);
        result = real_pin(result, 0.0f, 1024.0f);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(515, "unreachable");
        break;
    }

    return result;
}

float get_packet_loss_sample(s_packet_loss_measurement const * measurement, e_sample_type sample_type)
{
    float result = 0.0f;

    switch (sample_type)
    {
    case _sample_type_packet_loss:
        result = measurement->m_unknown_00;
        if (result < 0.0f)
        {
            result = 0.0f;
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(543, "unreachable");
        break;
    }

    return result;
}

float get_client_sample(s_bandwidth_client_measurement const * measurement, e_sample_type sample_type, e_sample_client_data_type sample_client_data_type)
{
    float result = 0.0f;

    assert_tag_debug_untracked_jul_11_2011(602, sample_client_data_type!=_sample_client_data_type_none);

    switch (sample_type)
    {
    case _sample_type_latency:
    case _sample_type_latency_variance:
        if (sample_client_data_type == _sample_client_data_type_loaded)
        {
            result = get_latency_sample(&measurement->m_latency_0, sample_type);
        }
        else
        {
            result = get_latency_sample(&measurement->m_latency_1, sample_type);
        }
        break;
    case _sample_type_packet_loss:
        if (sample_client_data_type == _sample_client_data_type_loaded)
        {
            result = get_packet_loss_sample(&measurement->m_packet_loss_0, sample_type);
        }
        else
        {
            result = get_packet_loss_sample(&measurement->m_packet_loss_1, sample_type);
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(628, "unreachable");
        break;
    }

    return result;
}

float get_local_sample(s_bandwidth_local_measurement const * measurement, e_sample_type sample_type)
{
    float result = 0.0f;

    switch (sample_type)
    {
    case _sample_type_0:
        assert_tag_debug_untracked_jul_11_2011(645, 0);
        break;
    case _sample_type_upstream_bandwidth:
        result = static_cast<float>(measurement->m_upstream_bandwidth_bps);
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(652, "unreachable");
        break;
    }

    return result;
}

float get_upstream_congested(e_network_quality_context quality_context, float * out_total_weight)
{
    return build_and_compute_weighted_average(_sample_peer_type_host, _sample_client_data_type_none, _bandwidth_measurement_type_constrained, quality_context, _sample_type_congested_bandwidth, 0.0f, out_total_weight);
}

float get_upstream_peak(e_network_quality_context quality_context, float minimum_upstream_bps, float * out_total_weight)
{
    float constrained_weight;
    float constrained_peak_average = build_and_compute_weighted_average(_sample_peer_type_host, _sample_client_data_type_none, _bandwidth_measurement_type_constrained, quality_context, _sample_type_peak_bandwidth, minimum_upstream_bps, &constrained_weight);
    float unconstrained_weight;
    float unconstrained_peak_average = build_and_compute_weighted_average(_sample_peer_type_host, _sample_client_data_type_none, _bandwidth_measurement_type_unconstrained, quality_context, _sample_type_peak_bandwidth, minimum_upstream_bps, &unconstrained_weight);
    float combined_weight = constrained_weight + unconstrained_weight;
    float average = constrained_peak_average * constrained_weight + unconstrained_peak_average * unconstrained_weight;

    if (!realcmp(combined_weight, 0.0f))
    {
        average = average / combined_weight;
    }
    *out_total_weight = combined_weight;

    return average;
}

float get_matchmaking_weighted_average(e_sample_type sample_type, float minimum_total_weight, float * out_total_weight)
{
    float total_weight = 0.0f;
    float total_value = 0.0f;
    float context_weight;
    float context_average = get_host_constrained_and_unconstrained(_network_quality_context_matchmaking, sample_type, &context_weight);

    total_value += context_average * context_weight;
    total_weight += context_weight;
    if (total_weight < minimum_total_weight)
    {
        context_average = get_client_loaded_and_unloaded(_network_quality_context_matchmaking, sample_type, &context_weight);
        total_value += context_average * context_weight;
        total_weight += context_weight;
        if (total_weight < minimum_total_weight)
        {
            context_average = get_host_constrained_and_unconstrained(_network_quality_context_buddies, sample_type, &context_weight);
            total_value += context_average * context_weight;
            total_weight += context_weight;
            if (total_weight < minimum_total_weight)
            {
                context_average = get_client_loaded_and_unloaded(_network_quality_context_buddies, sample_type, &context_weight);
                total_value += context_average * context_weight;
                total_weight += context_weight;
            }
        }
    }

    if (out_total_weight != NULL)
    {
        *out_total_weight = total_weight;
    }

    return total_value / MAX(total_weight, 1.0f);
}

float get_host_constrained_and_unconstrained(e_network_quality_context quality_context, e_sample_type sample_type, float * out_total_weight)
{
    float constrained_weight;
    float constrained_average = build_and_compute_weighted_average(_sample_peer_type_host, _sample_client_data_type_none, _bandwidth_measurement_type_constrained, quality_context, sample_type, 0.0f, &constrained_weight);
    float unconstrained_weight;
    float unconstrained_average = build_and_compute_weighted_average(_sample_peer_type_host, _sample_client_data_type_none, _bandwidth_measurement_type_unconstrained, quality_context, sample_type, 0.0f, &unconstrained_weight);

    if (out_total_weight != NULL)
    {
        *out_total_weight = constrained_weight + unconstrained_weight;
    }

    return (constrained_average * constrained_weight + unconstrained_average * unconstrained_weight) / FLOOR(constrained_weight + unconstrained_weight, 1.0f);
}

float get_client_loaded_and_unloaded(e_network_quality_context quality_context, e_sample_type sample_type, float * out_total_weight)
{
    float loaded_weight;
    float loaded_average = build_and_compute_weighted_average(_sample_peer_type_client, _sample_client_data_type_loaded, _bandwidth_measurement_type_none, quality_context, sample_type, 0.0f, &loaded_weight);
    float unloaded_weight;
    float unloaded_average = build_and_compute_weighted_average(_sample_peer_type_client, _sample_client_data_type_unloaded, _bandwidth_measurement_type_none, quality_context, sample_type, 0.0f, &unloaded_weight);

    if (out_total_weight != NULL)
    {
        *out_total_weight = loaded_weight + unloaded_weight;
    }

    return (loaded_average * loaded_weight + unloaded_average * unloaded_weight) / FLOOR(loaded_weight + unloaded_weight, 1.0f);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
