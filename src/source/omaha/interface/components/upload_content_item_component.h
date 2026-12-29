#pragma once
#ifndef __UPLOAD_CONTENT_ITEM_COMPONENT_H__
#define __UPLOAD_CONTENT_ITEM_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\networking\online\online_guide.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_item_full_data_component;
class c_cui_update_context;
class c_event_component;
class c_file_browser_pipe_component;

class c_upload_content_item_component :
    public c_event_handler_component
{
public:
    c_upload_content_item_component(void);
    c_upload_content_item_component(c_upload_content_item_component const & other);
    virtual ~c_upload_content_item_component(void);

    c_content_item_full_data_component * get_content_item_full_data(void) const
    {
        return m_content_item_full_data;
    }

    void set_content_item_full_data(c_content_item_full_data_component * content_item_full_data)
    {
        m_content_item_full_data = content_item_full_data;
    }

    long get_item_index(void) const
    {
        return m_item_index;
    }

    void set_item_index(long item_index)
    {
        m_item_index = item_index;
    }

    c_file_browser_pipe_component * get_pipe_component(void) const
    {
        return m_pipe_component;
    }

    void set_pipe_component(c_file_browser_pipe_component * pipe_component)
    {
        m_pipe_component = pipe_component;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_content_item_full_data_component * m_content_item_full_data;
    long m_item_index;
    e_controller_index m_controller_index;
    c_file_browser_pipe_component * m_pipe_component;
    c_online_file_transfer m_file_transfer;
    c_cui_in_progress_reference m_in_progress_reference;
    c_verify_strings_task<4, 128> m_verify_strings_task;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __UPLOAD_CONTENT_ITEM_COMPONENT_H__

