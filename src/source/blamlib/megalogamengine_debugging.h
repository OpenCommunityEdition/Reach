#pragma once
#ifndef __MEGALOGAMENGINE_DEBUGGING_H__
#define __MEGALOGAMENGINE_DEBUGGING_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\profiler\profiler_stopwatch.h"

#include "omaha\render\render_debug_graph.h"

/* ---------- constants */

enum
{
    k_megalogamengine_profiling_frame_count = 60,
    k_megalogamengine_maximum_trigger_count = 320,
};

/* ---------- definitions */

struct s_trigger_profiling_info
{
    float m_time_elapsed_ms;
    long m_execution_count;
};

struct s_frame_info
{
    s_trigger_profiling_info m_triggers[k_megalogamengine_maximum_trigger_count];
};

struct s_megalogamengine_profiling_state
{
    s_static_array<s_frame_info, k_megalogamengine_profiling_frame_count> m_frames;
    long m_max_execution_count;
    float m_max_time_elapsed_ms;
    long m_current_frame_index;
    long m_previous_frame_index;
};

class c_megalogamengine_profiling_info_iterator : public c_render_debug_graph_iterator
{
public:
    c_megalogamengine_profiling_info_iterator(void);
    virtual void begin_all_series(void);
    virtual bool next_series(c_static_string<256> * out_name);
    virtual bool next_data_point_in_series(real_point2d * out_point);

private:
    long m_current_trigger_index;
    long m_current_frame_index;
};

class megalogamengine_log_trigger_execution :
    public c_stop_watch
{
public:
    megalogamengine_log_trigger_execution(long trigger_index);
    ~megalogamengine_log_trigger_execution(void);

private:
    long m_trigger_index; // 0x18
};

/* ---------- prototypes */

extern void megalogamengine_debugging_initialize(void);
extern void megalogamengine_debugging_update_before_engine(void);

extern void megalogamengine_render_debug_profiling_info(void);

/* ---------- globals */

extern bool g_debug_megalo_tracing;

/* ---------- public code */

#endif // __MEGALOGAMENGINE_DEBUGGING_H__

