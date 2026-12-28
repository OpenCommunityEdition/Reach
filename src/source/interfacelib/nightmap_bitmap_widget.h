#pragma once
#ifndef __NIGHTMAP_BITMAP_WIDGET_H__
#define __NIGHTMAP_BITMAP_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\widgets\buffered_custom_bitmap_widget.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"

/* ---------- constants */

/* ---------- definitions */

class c_nightmap_bitmap_widget :
    public c_buffered_custom_bitmap_widget
{
public:
    static unsigned int const k_max_jpeg_size = 102400;

    c_nightmap_bitmap_widget(void);
    c_nightmap_bitmap_widget(c_nightmap_bitmap_widget const & other);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_http_stored_buffer_downloader<k_max_jpeg_size> m_downloader;
    bool m_load_needed;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NIGHTMAP_BITMAP_WIDGET_H__
