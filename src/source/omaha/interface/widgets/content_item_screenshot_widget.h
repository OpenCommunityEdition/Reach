#pragma once
#ifndef __CONTENT_ITEM_SCREENSHOT_WIDGET_H__
#define __CONTENT_ITEM_SCREENSHOT_WIDGET_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __CONTENT_ITEM_SCREENSHOT_WIDGET_DEFINED_FORWARD_SLASH__
#endif

#include "baselib\synchronized_value_windows.h"
#include "interfacelib\custom_bitmap_widget.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_tasks.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\saved_game_file_tasks.h"

#ifdef __CONTENT_ITEM_SCREENSHOT_WIDGET_DEFINED_FORWARD_SLASH__
#undef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#undef __CONTENT_ITEM_SCREENSHOT_WIDGET_DEFINED_FORWARD_SLASH__
#endif

/* ---------- constants */

/* ---------- definitions */

class c_content_item_full_data_component;
class c_content_item_file_details_pipe_component;

class c_content_item_screenshot_widget :
    public c_custom_bitmap_widget
{
public:
    c_content_item_screenshot_widget(void);
    c_content_item_screenshot_widget(c_content_item_screenshot_widget const & other);
    virtual ~c_content_item_screenshot_widget(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);

    c_content_item_full_data_component * get_full_data(void) const;
    void set_full_data(c_content_item_full_data_component * full_data);

    long get_full_data_item_index(void) const;
    void set_full_data_item_index(long full_data_item_index);

    c_content_item_file_details_pipe_component * get_file_details_pipe(void) const;
    void set_file_details_pipe(c_content_item_file_details_pipe_component * file_details_pipe);

    bool is_busy(void) const;
    bool is_corrupt(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void set_platform_handle(s_content_item_platform_handle const & platform_handle, bool corrupt);

    static unsigned int const k_max_task_count;
    static unsigned int g_task_count;

    e_controller_index m_controller_index;
    c_content_item_full_data_component * m_full_data;
    long m_full_data_item_index;
    c_content_item_file_details_pipe_component * m_file_details_pipe;
    s_content_item_platform_handle m_platform_handle;
    bool m_corrupt;
    bool m_load_needed;
    s_content_item_platform_handle m_task_platform_handle;
    __declspec(align(16)) c_typed_opaque_data<c_content_open_close_item_async<c_load_jpeg_from_content_item_blf_chunk_async>, 10432, 16> m_loader;
    __declspec(align(16)) c_synchronized_int32 m_cancel;
    c_async_task<e_async_pending_bool> m_task;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_ITEM_SCREENSHOT_WIDGET_H__

