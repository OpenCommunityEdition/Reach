#pragma once
#ifndef __NETWORK_STATISTICS_H__
#define __NETWORK_STATISTICS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_network_time_statistics
{
public:
    static long const k_network_statistics_interval_count = 20;

    c_network_time_statistics(void);
    ~c_network_time_statistics(void);

    void initialize(long period_duration_msec);
    void reset(void);
    void add_event(long value);
    unsigned __int64 total_events(void) const;
    unsigned __int64 total_values(void) const;
    float average_events_per_second(void);
    float average_values_per_second(void);
    float average_value(void);
    long most_recent_value(void);

protected:
    struct s_statistics_interval
    {
        long events;
        long total_values;
    };

    void check_interval_rollover(void);

    long m_most_recent_value;                          // 0x00
    float m_approximate_variance;                      // 0x04
    unsigned __int64 m_total_events;                   // 0x08
    unsigned __int64 m_total_values;                   // 0x10
    unsigned long m_current_interval_start_timestamp;  // 0x18
    s_statistics_interval m_current_interval;          // 0x1C
    long m_period_duration_msec;                       // 0x24
    long m_interval_duration_msec;                     // 0x28
    float m_period_inverse_seconds;                    // 0x2C
    long m_next_interval_index;                        // 0x30
    s_statistics_interval m_stored_intervals[k_network_statistics_interval_count]; // 0x34
    s_statistics_interval m_stored_total;              // 0xD4
};

class c_network_time_variance_statistics : public c_network_time_statistics
{
public:
    void add_event(long value);
    float approximate_variance(void);
};

class c_network_accumulator_statistics
{
public:
    void reset(void);
    void add_event(long value);
    unsigned __int64 total_events(void) const;
    unsigned __int64 total_values(void) const;
    float average_value(void) const;
    long most_recent_value(void) const;
    float approximate_variance(void) const;

private:
    long m_most_recent_value;          // 0x00
    float m_approximate_variance;      // 0x04
    unsigned __int64 m_total_events;   // 0x08
    unsigned __int64 m_total_values;   // 0x10
};

class c_network_window_statistics
{
public:
    static long const k_network_statistics_maximum_window_size = 32;

    c_network_window_statistics(void);
    ~c_network_window_statistics(void);
    void initialize(long window_size);
    void reset(void);
    void add_event(long value);
    long window_size(void) const;
    long window_aperture_msec(void) const;
    float average_values_in_window(void) const;

private:
    struct s_statistics_window_entry
    {
        unsigned long timestamp;
        long value;
    };

    long m_window_size;                                                       // 0x00
    long m_window_next_entry;                                                 // 0x04
    s_statistics_window_entry m_window_entries[k_network_statistics_maximum_window_size]; // 0x08
    long m_window_total_values;                                               // 0x108
    long m_window_aperture_msec;                                              // 0x10C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_network_time_statistics::c_network_time_statistics(void) :
    m_period_duration_msec(0),
    m_interval_duration_msec(0),
    m_period_inverse_seconds(0.0f)
{
}

inline c_network_time_statistics::~c_network_time_statistics(void)
{
}

#endif // __NETWORK_STATISTICS_H__
