#pragma once
#ifndef __MATCHMAKING_HISTOGRAM_BITMAP_WIDGET_H__
#define __MATCHMAKING_HISTOGRAM_BITMAP_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\widgets\buffered_custom_bitmap_widget.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

/* ---------- definitions */

class c_matchmaking_histogram_bitmap_widget :
    public c_buffered_custom_bitmap_widget
{
public:
    static unsigned int const k_buffer_size = 102400;

    c_matchmaking_histogram_bitmap_widget(void);
    c_matchmaking_histogram_bitmap_widget(c_matchmaking_histogram_bitmap_widget const & other);

    unsigned short get_id(void) const;
    void set_id(unsigned short id);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    unsigned short m_id;
    bool m_needs_load;
    c_http_stored_buffer_downloader<k_buffer_size> m_downloader;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MATCHMAKING_HISTOGRAM_BITMAP_WIDGET_H__
