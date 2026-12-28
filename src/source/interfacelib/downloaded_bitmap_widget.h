#pragma once
#ifndef __DOWNLOADED_BITMAP_WIDGET_H__
#define __DOWNLOADED_BITMAP_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\widgets\buffered_custom_bitmap_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_image_downloader_component_base;

class c_downloaded_bitmap_widget :
    public c_buffered_custom_bitmap_widget
{
public:
    c_downloaded_bitmap_widget(void);
    c_downloaded_bitmap_widget(c_downloaded_bitmap_widget const & other);

    c_image_downloader_component_base * get_image_downloader_component(void) const;
    void set_image_downloader_component(c_image_downloader_component_base * image_downloader_component);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_image_downloader_component_base * m_image_downloader_component;
    bool m_image_loaded;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DOWNLOADED_BITMAP_WIDGET_H__

