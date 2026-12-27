#pragma once
#ifndef __EMBLEM_UPDATE_NEW_ITEM_RECORD_COMPONENT_H__
#define __EMBLEM_UPDATE_NEW_ITEM_RECORD_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_emblem_update_new_item_record_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;

    c_emblem_update_new_item_record_component(void);
    c_emblem_update_new_item_record_component(c_emblem_update_new_item_record_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const
    {
        return t_controller_index_enum(m_driving_controller_index);
    }

    void set_driving_controller_index(t_controller_index_enum driving_controller_index)
    {
        m_driving_controller_index = driving_controller_index;
    }

    long get_emblem_foreground_image_index(void) const
    {
        return m_emblem_foreground_image_index;
    }

    void set_emblem_foreground_image_index(long emblem_foreground_image_index);

    long get_emblem_background_image_index(void) const
    {
        return m_emblem_background_image_index;
    }

    void set_emblem_background_image_index(long emblem_background_image_index);

private:
    void mark_item_as_seen(t_controller_index_enum controller_index, long item_absolute_index);

    e_controller_index m_driving_controller_index;
    long m_emblem_foreground_image_index;
    long m_emblem_background_image_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EMBLEM_UPDATE_NEW_ITEM_RECORD_COMPONENT_H__

