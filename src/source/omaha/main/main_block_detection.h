#pragma once
#ifndef __MAIN_BLOCK_DETECTION_H__
#define __MAIN_BLOCK_DETECTION_H__

/* ---------- headers */

/* ---------- constants */

enum e_block_detection_type
{
    _block_detection_type_0 = 0,
    _block_detection_type_1 = 1,
    k_block_detection_type_count = 2
};

/* ---------- definitions */

class c_block_detection_suspend_scope
{
public:
    c_block_detection_suspend_scope(e_block_detection_type type);
    ~c_block_detection_suspend_scope(void);

private:
    e_block_detection_type m_type;
};

/* ---------- prototypes */

extern void block_detection_suspend(e_block_detection_type type);
extern void block_detection_resume(e_block_detection_type type);

extern long block_detection_notify_unblocked(e_block_detection_type type);
extern void block_detection_configure(e_block_detection_type type, bool enabled, bool break_on_block, long threshold);

/* ---------- globals */

/* ---------- public code */

#endif // __MAIN_BLOCK_DETECTION_H__

