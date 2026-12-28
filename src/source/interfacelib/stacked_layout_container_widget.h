#pragma once
#ifndef __STACKED_LAYOUT_CONTAINER_WIDGET_H__
#define __STACKED_LAYOUT_CONTAINER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_stacked_layout_container_widget :
    public c_cui_container_widget
{
public:
    enum e_orientation
    {
        _orientation_vertical = 0,
        _orientation_horizontal,

        k_orientation_count
    };

    c_stacked_layout_container_widget(void);
    c_stacked_layout_container_widget(c_stacked_layout_container_widget const & other);
    virtual ~c_stacked_layout_container_widget(void);

    void set_orientation(e_orientation orientation);
    bool is_vertical(void) const;
    bool is_horizontal(void) const;
    void set_horizontal(bool horizontal);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_bounds(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STACKED_LAYOUT_CONTAINER_WIDGET_H__


