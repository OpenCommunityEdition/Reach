#pragma once
#ifndef __THREAD_MANIPULATION_XENON_H__
#define __THREAD_MANIPULATION_XENON_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_thread_xenon_processor
{
    _thread_xenon_processor_0 = 0,
    _thread_xenon_processor_1,
    _thread_xenon_processor_2,
    _thread_xenon_processor_3,
    _thread_xenon_processor_4,
    _thread_xenon_processor_5,
    k_thread_xenon_processor_count,
};

/* ---------- prototypes */

extern e_thread_xenon_processor thread_get_current_thread_xenon_processor(void);

/* ---------- globals */

/* ---------- public code */

#endif // __THREAD_MANIPULATION_XENON_H__

