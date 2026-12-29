#pragma once
#ifndef __ONLINE_FILE_THUMBNAIL_WIDGET_H__
#define __ONLINE_FILE_THUMBNAIL_WIDGET_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\widgets\buffered_custom_bitmap_widget.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_file_manager_listing_component;
class c_online_file_details_pipe_component;

class c_online_file_thumbnail_widget :
    public c_buffered_custom_bitmap_widget
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;

    c_online_file_thumbnail_widget(void);
    c_online_file_thumbnail_widget(c_online_file_thumbnail_widget const & other);

    t_controller_index_enum get_controller_index(void) const;
    void set_controller_index(t_controller_index_enum controller_index);

    c_file_manager_listing_component * get_file_manager_listing(void) const;
    void set_file_manager_listing(c_file_manager_listing_component * file_manager_listing);

    long get_file_manager_listing_item_index(void) const;
    void set_file_manager_listing_item_index(long file_manager_listing_item_index);

    c_file_browser_pipe_component * get_file_browser_pipe(void) const;
    void set_file_browser_pipe(c_file_browser_pipe_component * file_browser_pipe);

    c_online_file_details_pipe_component * get_file_details_pipe(void) const;
    void set_file_details_pipe(c_online_file_details_pipe_component * file_details_pipe);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static unsigned int const k_buffer_size = 20480;

    e_controller_index m_controller_index;
    c_file_manager_listing_component * m_file_manager_listing;
    long m_file_manager_listing_item_index;
    c_online_file_details_pipe_component * m_file_details_pipe;
    c_file_browser_pipe_component * m_file_browser_pipe;
    unsigned __int64 m_id;
    bool m_needs_load;
    unsigned char m_buffer[k_buffer_size];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_THUMBNAIL_WIDGET_H__

