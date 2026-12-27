#pragma once
#ifndef __AUTOSAVE_QUEUE_FILE_DETAILS_PIPE_WRITER_COMPONENT_H__
#define __AUTOSAVE_QUEUE_FILE_DETAILS_PIPE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\file_details_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_autosave_queue_data_component;

class c_autosave_queue_file_details_pipe_writer_component :
    public c_file_details_pipe_writer_component
{
public:
    c_autosave_queue_file_details_pipe_writer_component(void);

    c_autosave_queue_data_component * get_autosave_queue_data(void) const
    {
        return m_autosave_queue_data;
    }

    void set_autosave_queue_data(c_autosave_queue_data_component * autosave_queue_data)
    {
        m_autosave_queue_data = autosave_queue_data;
    }

    long get_item_index(void) const
    {
        return m_item_index;
    }

    void set_item_index(long item_index)
    {
        m_item_index = item_index;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_autosave_queue_data_component * m_autosave_queue_data;
    long m_item_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __AUTOSAVE_QUEUE_FILE_DETAILS_PIPE_WRITER_COMPONENT_H__
