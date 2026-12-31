#pragma once
#ifndef __MAP_BITMAP_WIDGET_H__
#define __MAP_BITMAP_WIDGET_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __MAP_BITMAP_WIDGET_DEFINED_FORWARD_SLASH__
#endif

#include "baselib\synchronized_value_windows.h"
#include "interfacelib\custom_bitmap_widget.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\cui\cui_memory.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_tasks.h"
#include "omaha\networking\online\online_url.h"

#ifdef __MAP_BITMAP_WIDGET_DEFINED_FORWARD_SLASH__
#undef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#undef __MAP_BITMAP_WIDGET_DEFINED_FORWARD_SLASH__
#endif

/* ---------- constants */

/* ---------- definitions */

class c_map_bitmap_widget :
    public c_custom_bitmap_widget
{
public:
    enum e_type
    {
        _type_large,
        _type_small,
        k_type_count
    };

    typedef c_enum<e_type, long, 0, k_type_count> t_image_type;

    c_map_bitmap_widget(void);
    c_map_bitmap_widget(c_map_bitmap_widget const & other);
    virtual ~c_map_bitmap_widget(void);

    long get_map_id(void) const { return m_map_id; }
    void set_map_id(long map_id);
    t_image_type get_image_type(void) const { return m_image_type; }
    void set_image_type(t_image_type image_type);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum e_state
    {
        _state_idle,
        _state_load_file,
        _state_load_content_item,
        _state_download
    };

    typedef c_content_open_close_item_async<c_load_jpeg_from_content_item_blf_chunk_async> t_content_loader;

    struct s_load_file_state
    {
        s_load_file_state(void);
        ~s_load_file_state(void);
        void cancel(void);

        c_synchronized_int32 cancel_flag;
        __declspec(align(16)) c_typed_opaque_data<c_load_jpeg_from_blf_chunk_async, 6832, 16> loader;
        __declspec(align(16)) c_async_task<e_async_pending_bool> task;
    };

    struct s_load_content_item_state
    {
        s_load_content_item_state(void);
        ~s_load_content_item_state(void);
        void cancel(void);

        c_synchronized_int32 cancel_flag;
        __declspec(align(16)) c_typed_opaque_data<t_content_loader, 10432, 16> loader;
        __declspec(align(16)) c_async_task<e_async_pending_bool> task;
    };

    struct s_download_state
    {
        s_download_state(void);
        ~s_download_state(void);
        void cancel(void);

        static unsigned int const k_buffer_size = 100 * 1024;
        c_cui_unique_ptr<unsigned char> buffer;
        c_http_buffer_downloader downloader;
        c_synchronized_int32 cancel_flag;
        __declspec(align(16)) c_typed_opaque_data<c_load_jpeg_from_buffer_async, 2704, 16> loader;
        __declspec(align(16)) c_async_task<e_async_pending_bool> task;
    };

    void exit_current_state(void);
    void enter_state(e_state state);
    void switch_state(e_state state);
    void cancel(void);
    void update_idle(void);
    void update_load_file(void);
    void update_load_content_item(void);
    void update_download(void);

    long m_map_id;
    e_type m_image_type;
    bool m_needs_load;
    e_state m_state;
    s_file_reference m_file_reference;
    e_controller_index m_controller;
    s_content_item_platform_handle m_handle;
    c_downloader_url m_url;
    __declspec(align(16)) union
    {
        c_opaque_data<s_load_file_state, 6880, 16> m_load_file;
        c_opaque_data<s_load_content_item_state, 10480, 16> m_load_content_item;
        c_opaque_data<s_download_state, 4432, 16> m_download;
    };
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MAP_BITMAP_WIDGET_H__

