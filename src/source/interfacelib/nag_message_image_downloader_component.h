#pragma once
#ifndef __NAG_MESSAGE_IMAGE_DOWNLOADER_COMPONENT_H__
#define __NAG_MESSAGE_IMAGE_DOWNLOADER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\image_downloader_component_base.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_nag_message_image_downloader_component :
    public c_image_downloader_component_base
{
public:
    c_nag_message_image_downloader_component(void);
    c_nag_message_image_downloader_component(c_nag_message_image_downloader_component const & other);

    virtual bool get_image_data(char const ** out_image_data, long * out_image_size);

    long get_nag_message_id(void) const
    {
        return m_nag_message_id;
    }
    void set_nag_message_id(long nag_message_id)
    {
        m_nag_message_id = nag_message_id;
    }
    bool get_is_global_nag_message(void) const
    {
        return m_is_global_nag_message;
    }
    void set_is_global_nag_message(bool is_global_nag_message)
    {
        m_is_global_nag_message = is_global_nag_message;
    }

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

private:
    static long const k_maximum_nag_message_image_size = 102400;

    c_http_stored_buffer_downloader<k_maximum_nag_message_image_size> m_downloader;
    bool m_is_global_nag_message;
    long m_nag_message_id;
    bool m_download_started;
    bool m_download_complete;
    bool m_download_succeeded;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NAG_MESSAGE_IMAGE_DOWNLOADER_COMPONENT_H__

