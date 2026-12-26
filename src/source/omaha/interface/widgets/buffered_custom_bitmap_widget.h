#pragma once
#ifndef __BUFFERED_CUSTOM_BITMAP_WIDGET_H__
#define __BUFFERED_CUSTOM_BITMAP_WIDGET_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __BUFFERED_CUSTOM_BITMAP_WIDGET_DEFINED_FORWARD_SLASH__
#endif

#include "baselib\synchronized_value_windows.h"
#include "interfacelib\custom_bitmap_widget.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_tasks.h"

#ifdef __BUFFERED_CUSTOM_BITMAP_WIDGET_DEFINED_FORWARD_SLASH__
#undef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#undef __BUFFERED_CUSTOM_BITMAP_WIDGET_DEFINED_FORWARD_SLASH__
#endif

/* ---------- constants */

/* ---------- definitions */

class c_buffered_custom_bitmap_widget :
    public c_custom_bitmap_widget
{
public:
    virtual ~c_buffered_custom_bitmap_widget(void);

protected:
    c_buffered_custom_bitmap_widget(
        s_cui_component_description const * description,
        c_cui_object_property_table * property_table,
        unsigned long flags);
    c_buffered_custom_bitmap_widget(c_buffered_custom_bitmap_widget const & other);

    bool load(void const * buffer, unsigned int buffer_size, c_custom_bitmap_key const & key);
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_synchronized_int32 m_cancel;
    __declspec(align(16)) c_typed_opaque_data<c_load_jpeg_from_buffer_async, 2704, 16> m_loader;
    __declspec(align(16)) c_async_task<e_async_pending_bool> m_task;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BUFFERED_CUSTOM_BITMAP_WIDGET_H__
