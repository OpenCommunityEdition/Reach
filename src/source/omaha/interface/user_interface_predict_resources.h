#ifndef __USER_INTERFACE_PREDICT_RESOURCES_H__
#define __USER_INTERFACE_PREDICT_RESOURCES_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_user_interface_bitmap_collector
{
public:
    virtual void add_bitmap(long bitmap_group_index, long bitmap_index) = 0;
};

class c_ui_predicted_resource
{
public:
    enum e_urgency
    {
        _urgency_immediate = 0,
        _urgency_pending = 1,
        k_urgency_count
    };

    typedef c_flags<e_urgency, unsigned char, k_urgency_count> t_urgency_flags;

    static t_urgency_flags const k_immediate_urgency_mask;

    c_ui_predicted_resource(void);
    explicit c_ui_predicted_resource(t_urgency_flags urgency_mask);
    virtual ~c_ui_predicted_resource(void);

private:
    virtual void do_predict(c_user_interface_bitmap_collector * collector) = 0;

    t_urgency_flags m_urgency_mask;
    c_ui_predicted_resource * m_prev;
    c_ui_predicted_resource * m_next;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_INTERFACE_PREDICT_RESOURCES_H__

