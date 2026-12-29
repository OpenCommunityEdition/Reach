#ifndef __UPLOAD_USER_IMAGE_COMPONENT_H__
#define __UPLOAD_USER_IMAGE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"
#include "omaha\interface\widgets\user_image_widget.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\files_windows.h"

/* ---------- constants */

/* ---------- definitions */

#pragma pack(push, 1)
struct s_user_image_chunk
{
    static long const k_chunk_type = 'auiu';
    static long const k_version_major = 1;
    static long const k_version_minor = 2;

    s_user_image_chunk(unsigned short format_value, unsigned short width_value, unsigned short height_value);

    s_blf_header header; // 0x0
    unsigned short format; // 0xC
    unsigned short width; // 0xE
    unsigned short height; // 0x10
    unsigned short unused; // 0x12
    unsigned long data_size; // 0x14
}; // 0x18
#pragma pack(pop)

class c_upload_user_image_component :
    public c_event_handler_component
{
public:
    class c_write_file_async
    {
    public:
        static long const k_async_priority = 6;
        static long const k_async_category = 5;

        c_write_file_async(void);
        static bool submit(
            c_write_file_async * self,
            s_file_reference * file_reference,
            c_custom_bitmap_ptr const * image,
            c_synchronized_int32 * cancel_flag,
            c_async_task<e_async_pending_bool> * out_task);
        e_async_pending_bool update(
            s_file_reference * file_reference,
            c_custom_bitmap_ptr const * image,
            c_synchronized_int32 * cancel_flag);

    private:
        enum e_state
        {
            _state_create_or_open = 0,
            _state_write_start = 1,
            _state_write_block = 2,
            _state_write_end = 3,
            _state_close_and_delete = 4,
            _state_flush_and_close = 5,
            k_state_count = 6
        };

        void switch_state(e_state state);
        e_async_pending_bool create_or_open(s_file_reference * file_reference);
        void write_start(c_custom_bitmap_ptr const * image);
        void write_block(c_custom_bitmap_ptr const * image);
        void write_end(void);
        void close_and_delete(s_file_reference * file_reference);
        void flush_and_close(s_file_reference * file_reference);

        e_state m_state; // 0x0
        c_aligned_stored_buffered_file_writer<4096> m_file_writer; // 0x4
        unsigned long m_remaining_bytes; // 0x1014
    }; // 0x1018

    c_upload_user_image_component(void);
    c_upload_user_image_component(c_upload_user_image_component const & other);
    virtual ~c_upload_user_image_component(void);

    c_user_image_widget * get_user_image_widget(void) const;
    void set_user_image_widget(c_user_image_widget * user_image_widget);
    bool get_result_event_component(c_input_event_component ** out_result_event_component) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    static unsigned int const k_max_image_data_size = 0x1000;

    c_user_image_widget * m_user_image_widget; // 0x54
    c_custom_bitmap_ptr m_image; // 0x58
    e_controller_index m_controller_index; // 0x5C
    unsigned __int64 m_player_xuid; // 0x60
    c_static_string<256> m_file_path; // 0x68
    s_file_reference m_file_reference; // 0x168
    c_synchronized_int32 m_cancel_flag; // 0x278
    c_write_file_async m_write_file_async; // 0x27C
    c_async_task<e_async_pending_bool> m_write_file_task; // 0x1294
    c_cui_in_progress_reference m_in_progress_reference; // 0x12A4
    c_input_event_component m_result_event_component; // 0x12AC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/upload_user_image_component.h"

inline c_user_image_widget * c_upload_user_image_component::get_user_image_widget(void) const
{
    return m_user_image_widget;
}

inline void c_upload_user_image_component::set_user_image_widget(c_user_image_widget * user_image_widget)
{
    m_user_image_widget = user_image_widget;
}

inline bool c_upload_user_image_component::get_result_event_component(c_input_event_component ** out_result_event_component) const
{
    assert_tag_debug_untracked_jul_11_2011(145, out_result_event_component);
    return (m_result_event_component.get_event_name() != k_string_id_invalid)
        ? (*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component), 1)
        : 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __UPLOAD_USER_IMAGE_COMPONENT_H__


