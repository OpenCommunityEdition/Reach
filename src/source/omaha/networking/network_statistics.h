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

    void initialize(long period_msec);
    void reset(void);
    void add_event(long value);
    unsigned __int64 total_events(void) const;
    unsigned __int64 total_values(void) const;
    float average_events_per_second(void);
    float average_values_per_second(void);
    float average_value(void);
    long most_recent_value(void);

private:
    unsigned __int64 m_alignment_anchor;
    unsigned char m_data[0xE0 - 8];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_STATISTICS_H__
