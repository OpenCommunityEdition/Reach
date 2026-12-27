#pragma once
#ifndef __ON_DEMAND_BITMAP_WIDGET_H__
#define __ON_DEMAND_BITMAP_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\components\bitmap_widget.h"
#include "omaha\interface\user_interface_predict_resources.h"

/* ---------- constants */

/* ---------- definitions */

class c_on_demand_bitmap_widget :
    public c_bitmap_widget
{
public:
    class c_predicted_resource :
        public c_ui_predicted_resource
    {
    public:
        explicit c_predicted_resource(c_ui_predicted_resource::t_urgency_flags urgency_mask);

        void set_widget(c_on_demand_bitmap_widget * widget);

    private:
        virtual void do_predict(c_user_interface_bitmap_collector * collector);

        c_on_demand_bitmap_widget * m_widget;
    };

    c_on_demand_bitmap_widget(void);
    c_on_demand_bitmap_widget(c_on_demand_bitmap_widget const & other);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_predicted_resource m_predicted_resource;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ON_DEMAND_BITMAP_WIDGET_H__

