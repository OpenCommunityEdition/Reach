/* ---------- headers */

#include <string.h>
#include <math.h>
#include "omaha\networking\network_statistics.h"
#include "omaha\networking\network_time.h"
#include "omaha\multithreading\threads.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\static_arrays.h"
#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

/* ---------- constants */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\network_statistics.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_network_time_statistics::initialize(long period_duration_msec)
{
    assert_tag_debug_untracked_jul_11_2011(20, period_duration_msec>0);
    m_period_duration_msec = period_duration_msec;
    m_interval_duration_msec = m_period_duration_msec / k_network_statistics_interval_count;
    m_period_inverse_seconds = 1000.0f / static_cast<float>(m_period_duration_msec);
    reset();
}

void c_network_time_statistics::reset(void)
{
    m_most_recent_value = 0;
    m_approximate_variance = 0.0f;
    m_total_events = 0;
    m_total_values = 0;
    m_current_interval_start_timestamp = 0;
    memset(&m_current_interval, 0, sizeof(m_current_interval));
    m_next_interval_index = 0;
    memset(m_stored_intervals, 0, sizeof(m_stored_intervals));
    memset(&m_stored_total, 0, sizeof(m_stored_total));
}

void c_network_time_statistics::add_event(long value)
{
    assert_tag_debug_untracked_jul_11_2011(56, value>=0);
    check_interval_rollover();
    m_most_recent_value = value;
    m_total_events++;
    m_total_values += value;
    m_current_interval.events++;
    m_current_interval.total_values += value;
}

unsigned __int64 c_network_time_statistics::total_events(void) const
{
    return m_total_events;
}

unsigned __int64 c_network_time_statistics::total_values(void) const
{
    return m_total_values;
}

float c_network_time_statistics::average_events_per_second(void)
{
    check_interval_rollover();
    return static_cast<float>(m_stored_total.events) * m_period_inverse_seconds;
}

float c_network_time_statistics::average_values_per_second(void)
{
    check_interval_rollover();
    return static_cast<float>(m_stored_total.total_values) * m_period_inverse_seconds;
}

float c_network_time_statistics::average_value(void)
{
    check_interval_rollover();
    long divisor;
    if (m_stored_total.events > 1)
    {
        divisor = m_stored_total.events;
    }
    else
    {
        divisor = 1;
    }
    return static_cast<float>(m_stored_total.total_values) / static_cast<float>(divisor);
}

long c_network_time_statistics::most_recent_value(void)
{
    check_interval_rollover();
    return m_most_recent_value;
}

void c_network_time_variance_statistics::add_event(long value)
{
    c_network_time_statistics::add_event(value);
    float delta;
    {
        long deviation = static_cast<long>(abs(average_value() - static_cast<float>(value)));
        delta = static_cast<float>(deviation) - m_approximate_variance;
    }
    m_approximate_variance += delta / 16.0f;
}

float c_network_time_variance_statistics::approximate_variance(void)
{
    check_interval_rollover();
    return m_approximate_variance;
}

void c_network_accumulator_statistics::reset(void)
{
    m_most_recent_value = 0;
    m_approximate_variance = 0.0f;
    m_total_events = 0;
    m_total_values = 0;
}

void c_network_accumulator_statistics::add_event(long value)
{
    m_total_events++;
    m_total_values += value;
    m_most_recent_value = value;
    float delta;
    {
        long deviation = static_cast<long>(abs(average_value() - static_cast<float>(value)));
        delta = static_cast<float>(deviation) - m_approximate_variance;
    }
    m_approximate_variance += delta / 16.0f;
}

unsigned __int64 c_network_accumulator_statistics::total_events(void) const
{
    return m_total_events;
}

unsigned __int64 c_network_accumulator_statistics::total_values(void) const
{
    return m_total_values;
}

float c_network_accumulator_statistics::average_value(void) const
{
    unsigned __int64 divisor;
    if (m_total_events > 1)
    {
        divisor = m_total_events;
    }
    else
    {
        divisor = 1;
    }
    return static_cast<float>(m_total_values) / static_cast<float>(divisor);
}

long c_network_accumulator_statistics::most_recent_value(void) const
{
    return m_most_recent_value;
}

float c_network_accumulator_statistics::approximate_variance(void) const
{
    return m_approximate_variance;
}

void c_network_time_statistics::check_interval_rollover(void)
{
    unsigned long interval_timestamp = m_current_interval_start_timestamp;
    long time_since = network_time_since(interval_timestamp);
    assert_tag_debug_untracked_jul_11_2011(217, is_main_thread());
    assert_tag_debug_untracked_jul_11_2011(220, m_period_duration_msec>0);
    assert_tag_debug_untracked_jul_11_2011(221, m_interval_duration_msec>0);
    if (interval_timestamp == 0 || time_since >= m_interval_duration_msec)
    {
        if (m_current_interval_start_timestamp == 0)
        {
            m_current_interval_start_timestamp = network_time_get();
        }
        else if (time_since >= m_interval_duration_msec * k_network_statistics_interval_count)
        {
            if (sizeof(m_stored_intervals) >= 64 || (sizeof(m_stored_intervals) % sizeof(unsigned long)) != 0)
            {
                memset_big_crossplatform_internal(m_stored_intervals, 0, sizeof(m_stored_intervals));
            }
            else if (!(pointer_is_aligned(m_stored_intervals, 2) && (sizeof(m_stored_intervals) % sizeof(unsigned long)) == 0))
            {
                memset_big_crossplatform_internal(m_stored_intervals, 0, sizeof(m_stored_intervals));
            }
            else
            {
                unsigned long byte_val;
                unsigned long fill_word;
                unsigned long word_count = sizeof(m_stored_intervals) / sizeof(unsigned long);
                byte_val = 0;
                fill_word = 0;
                for (unsigned long word_index = 0; word_index < sizeof(m_stored_intervals) / sizeof(unsigned long); word_index++)
                {
                    reinterpret_cast<unsigned long *>(m_stored_intervals)[word_index] = 0;
                }
            }
            m_stored_total.events = 0;
            m_stored_total.total_values = 0;
            m_current_interval.events = 0;
            m_current_interval.total_values = 0;
            m_current_interval_start_timestamp = network_time_get() - (time_since % m_interval_duration_msec);
        }
        else
        {
            long total_events = 0;
            long total_values = 0;
            long index;
            for (index = 0; index < k_network_statistics_interval_count; index++)
            {
                total_events += m_stored_intervals[index].events;
                total_values += m_stored_intervals[index].total_values;
            }
            if (total_events != m_stored_total.events || total_values != m_stored_total.total_values)
            {
                generate_event(
                    _event_error,
                    "networking:statistics: index=%d, total_events= %d, stored_total_events=%d, total_values=%d, stored_total_values=%d",
                    index,
                    total_events,
                    m_stored_total.events,
                    total_values,
                    m_stored_total.total_values);
            }
            assert_tag_debug_untracked_jul_11_2011(260, total_events == m_stored_total.events);
            assert_tag_debug_untracked_jul_11_2011(261, total_values == m_stored_total.total_values);
            while (time_since >= m_interval_duration_msec)
            {
                assert_tag_debug_untracked_jul_11_2011(267, m_next_interval_index>=0 && m_next_interval_index<k_network_statistics_interval_count);
                long old_event = m_stored_intervals[m_next_interval_index].events;
                long old_total_values = m_stored_intervals[m_next_interval_index].total_values;
                m_stored_total.events -= old_event;
                m_stored_total.total_values -= old_total_values;
                assert_tag_debug_untracked_jul_11_2011(275, m_stored_total.events>=0);
                assert_tag_debug_untracked_jul_11_2011(276, m_stored_total.total_values>=0);
                m_stored_total.events += m_current_interval.events;
                m_stored_total.total_values += m_current_interval.total_values;
                assert_tag_debug_untracked_jul_11_2011(281, m_stored_total.events>=0);
                assert_tag_debug_untracked_jul_11_2011(282, m_stored_total.total_values>=0);
                m_stored_intervals[m_next_interval_index] = m_current_interval;
                m_next_interval_index = (m_next_interval_index + 1) % k_network_statistics_interval_count;
                {
                    long total_events = 0;
                    long total_values = 0;
                    long index;
                    for (index = 0; index < k_network_statistics_interval_count; index++)
                    {
                        total_events += m_stored_intervals[index].events;
                        total_values += m_stored_intervals[index].total_values;
                    }
                    if (total_events != m_stored_total.events || total_values != m_stored_total.total_values)
                    {
                        generate_event(
                            _event_error,
                            "networking:statistics: index=%d, old_event=%d, old_total_values=%d, total_events= %d, stored_total_events=%d, total_values=%d, stored_total_values=%d",
                            index,
                            old_event,
                            old_total_values,
                            total_events,
                            m_stored_total.events,
                            total_values,
                            m_stored_total.total_values);
                    }
                    assert_tag_debug_untracked_jul_11_2011(306, total_events == m_stored_total.events);
                    assert_tag_debug_untracked_jul_11_2011(307, total_values == m_stored_total.total_values);
                }
                m_current_interval_start_timestamp += m_interval_duration_msec;
                m_current_interval.events = 0;
                m_current_interval.total_values = 0;
                time_since -= m_interval_duration_msec;
            }
        }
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

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return static_cast<long>(end_time - start_time);
}

void c_network_window_statistics::initialize(long window_size)
{
    assert_tag_debug_untracked_jul_11_2011(330, window_size>0);
    assert_tag_debug_untracked_jul_11_2011(331, window_size<=k_network_statistics_maximum_window_size);
    m_window_size = window_size;
    reset();
}

void c_network_window_statistics::reset(void)
{
    long index;
    unsigned long current_timestamp = network_time_get();
    assert_tag_debug_untracked_jul_11_2011(346, m_window_size>0);
    for (index = 0; index < m_window_size; index++)
    {
        m_window_entries[index].timestamp = current_timestamp;
        m_window_entries[index].value = 0;
    }
    m_window_next_entry = 0;
    m_window_total_values = 0;
    m_window_aperture_msec = 0;
}

void c_network_window_statistics::add_event(long value)
{
    unsigned long current_timestamp = network_time_get();
    assert_tag_debug_untracked_jul_11_2011(366, m_window_size>0);
    assert_tag_debug_untracked_jul_11_2011(367, m_window_next_entry>=0 && m_window_next_entry<m_window_size);
    m_window_aperture_msec = network_time_difference_msec(m_window_entries[m_window_next_entry].timestamp, current_timestamp);
    assert_tag_debug_untracked_jul_11_2011(371, m_window_aperture_msec>=0);
    assert_tag_debug_untracked_jul_11_2011(374, m_window_total_values>=m_window_entries[m_window_next_entry].value);
    m_window_total_values -= m_window_entries[m_window_next_entry].value;
    m_window_entries[m_window_next_entry].timestamp = current_timestamp;
    m_window_entries[m_window_next_entry].value = value;
    m_window_total_values += value;
    m_window_next_entry = (m_window_next_entry + 1) % m_window_size;
}

long c_network_window_statistics::window_size(void) const
{
    assert_tag_debug_untracked_jul_11_2011(392, m_window_size>0);
    return m_window_size;
}

long c_network_window_statistics::window_aperture_msec(void) const
{
    return m_window_aperture_msec;
}

float c_network_window_statistics::average_values_in_window(void) const
{
    assert_tag_debug_untracked_jul_11_2011(405, m_window_size>0);
    return static_cast<float>(m_window_total_values) / static_cast<float>(m_window_size);
}

/* ---------- private code */
