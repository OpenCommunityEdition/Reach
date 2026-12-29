#ifndef __FILM_SCREENSHOT_STORAGE_COMPONENT_H__
#define __FILM_SCREENSHOT_STORAGE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\cache\security_functions.h"
#include "omaha\game\players.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\jpeg\jpeg_argb_image.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\networking\tools\network_blf.h"
#include "omaha\render\render_cameras.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"
#include "omaha\saved_games\saved_film_scratch_memory.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

enum e_controller_index;

enum e_sign_result
{
    _sign_result_none = 0,
    _sign_result_pending = 1,
    _sign_result_succeeded = 2,
    _sign_result_failed = 5,
};

struct s_server_signature
{
    unsigned char bytes[40];
};

class c_signable
{
public:
    c_signable(void);
    virtual unsigned char const * get_input_data(void) = 0;
    virtual long get_input_data_bytes(void) = 0;

    void submit(e_controller_index controller_index);
    void cancel(void);
    e_sign_result get_result(void) const;
    s_server_signature const * get_signature(void) const;

protected:
    unsigned char m_base_data[0x38 - 4];
};

template<typename t_hash>
class c_signable_generic : public c_signable
{
public:
    c_signable_generic(void) :
        c_signable()
    {
    }

    virtual unsigned char const * get_input_data(void)
    {
        return reinterpret_cast<unsigned char const *>(&m_hash);
    }

    virtual long get_input_data_bytes(void)
    {
        return sizeof(t_hash);
    }

    t_hash m_hash;
};

struct s_saved_camera
{
    render_camera camera; // 0x00
    unsigned char m_camera_metadata[0x98 - sizeof(render_camera)]; // 0x88
    render_projection projection; // 0x98
}; // 0x15C

struct s_screenshot_player_entry
{
    bool valid; // 0x00
    unsigned char m_alignment_01[7]; // 0x01
    s_player_configuration configuration; // 0x08 (0xE8 bytes)
    real_point3d origin; // 0xF0
    real_point3d head_position; // 0xFC
    real_point2d origin_screen_position; // 0x108
    real_point2d head_screen_position; // 0x110
    bool origin_has_line_of_sight; // 0x118
    bool head_has_line_of_sight; // 0x119
    unsigned char m_alignment_11A[6]; // 0x11A
}; // 0x120

struct s_screenshot_player_info
{
    s_screenshot_player_info(void);
    s_screenshot_player_entry players[16]; // 0x0000 (0x1200 bytes)
};

#pragma pack(push, 1)
struct s_blf_saved_screenshot
{
    s_blf_saved_screenshot(void);

    s_blf_chunk_start_of_file start_of_file; // 0x0000 (0x30 bytes)
    unsigned char m_header_padding[0x40 - 0x30]; // 0x0030
    s_content_item_metadata metadata; // 0x0040 (0x2B0 bytes)
    unsigned char m_metadata_padding[0x2FC - 0x2F0]; // 0x02F0
    s_saved_camera saved_camera; // 0x02FC (0x15C bytes)
    long game_time; // 0x0458
    long film_tick; // 0x045C
    s_screenshot_player_info player_info; // 0x0460 (0x1200 bytes)
    unsigned char m_data_chunk_header[4]; // 0x1660
    long data_chunk_size; // 0x1664
    unsigned char m_data_chunk_version[4]; // 0x1668
    long jpeg_size; // 0x166C
}; // 0x1670

struct s_blf_chunk_server_signature
{
    s_blf_chunk_server_signature(void);

    s_blf_header header; // 0x00
    s_server_signature signature; // 0x0C (40 bytes)
    long input_data_bytes; // 0x34
}; // 0x38
#pragma pack(pop)

class c_screenshot_memory
{
public:
    static bool acquire(unsigned int width, unsigned int height, c_screenshot_memory * out_screenshot_memory);
    c_screenshot_memory(void);
    ~c_screenshot_memory(void);

    void swap(c_screenshot_memory & other);
    operator unsigned int c_screenshot_memory::*(void) const;
    bool is_valid(void) const;
    unsigned char * get_texture_buffer(void) const;
    unsigned int get_texture_buffer_size(void) const;
    unsigned int get_texture_buffer_pitch(void) const;
    unsigned char * get_blf_buffer(void) const;
    unsigned char * get_compressed_jpeg_buffer(void) const;
    unsigned int get_compressed_jpeg_buffer_maximum_size(void) const;
    unsigned int get_blf_buffer_size(void) const;

private:
    c_screenshot_memory(
        c_saved_film_scratch_memory::s_system_data * scratch_memory,
        unsigned char * texture_buffer,
        unsigned int texture_buffer_size,
        unsigned int texture_buffer_pitch,
        unsigned char * blf_buffer,
        unsigned int blf_buffer_size);

    c_saved_film_scratch_memory::s_system_data * m_scratch_memory; // 0x00
    unsigned char * m_texture_buffer; // 0x04
    unsigned int m_texture_buffer_size; // 0x08
    unsigned int m_texture_buffer_pitch; // 0x0C
    unsigned char * m_blf_buffer; // 0x10
    unsigned int m_blf_buffer_size; // 0x14
}; // 0x18

extern bool network_server_sign_build_signable_http_request_hash(
    unsigned char const * data,
    long data_bytes,
    c_signable_generic<s_network_http_request_hash> * out_signable);

extern bool screenshot_to_memory(
    long width,
    long height,
    long output_width,
    long output_height,
    void * buffer,
    long buffer_size,
    s_saved_camera * out_camera,
    c_synchronized_int32 * out_fence);

class c_film_screenshot_storage_component : public c_cui_object_component
{
public:
    enum e_state
    {
        _state_idle = 2,
        _state_creating = 3,
        _state_compressing = 4,
        _state_signing = 5,
        _state_saving = 6,
        k_state_count = 7
    };

    c_film_screenshot_storage_component(void);
    virtual ~c_film_screenshot_storage_component(void);

    bool discard(void);
    bool save(e_controller_index controller_index, wchar_t const * name, wchar_t const * description);

    typedef c_enum<e_state, char, _state_idle, k_state_count> t_state_enum;

    t_state_enum get_state(void) const
    {
        return t_state_enum(m_state);
    }

    bool is_busy(void) const
    {
        return m_state != _state_idle;
    }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
        assert_decomp(out_result_event_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 175);
        return m_result_event_component.get_event_name() != k_string_id_invalid
            && ((*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component)), true);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    bool start(void);
    void finalize_blf(void);
    void update_create(void);
    void update_create_wait(void);
    void update_compress(void);
    void update_sign(void);
    void update_save(void);
    void update_verify(void);

    c_static_wchar_string<128> m_display_name; // 0x0038
    c_static_wchar_string<256> m_display_description; // 0x0138
    e_state m_state; // 0x0338
    c_typed_opaque_data<c_screenshot_memory, 24, 4> m_screenshot_memory; // 0x033C
    s_saved_camera m_saved_camera; // 0x0358
    long m_game_time; // 0x04B4
    long m_film_tick; // 0x04B8
    long m_reserved_04BC; // 0x04BC
    s_screenshot_player_info m_player_info; // 0x04C0
    c_synchronized_int32 m_screenshot_fence; // 0x16C0
    c_cui_in_progress_reference m_in_progress_reference; // 0x16C4
    c_jpeg_const_argb_image m_jpeg_image; // 0x16CC
    c_signable_generic<s_network_http_request_hash> m_signable; // 0x16DC
    c_static_string<128> m_comment; // 0x1728
    unsigned int m_compressed_jpeg_size; // 0x17A8
    c_async_task<bool> m_compress_task; // 0x17AC
    __declspec(align(8)) s_content_item_mini_metadata m_mini_metadata; // 0x17C0
    c_synchronized_int32 m_save_cancel; // 0x17F0
    __declspec(align(8)) c_typed_opaque_data<c_content_create_close_item_async<c_saved_game_file_save_buffer_to_content_item_async>, 5320, 8> m_save_task; // 0x17F8
    __declspec(align(8)) c_async_task<e_async_pending_bool> m_save_async_task; // 0x2CC8
    s_content_item_platform_handle m_platform_handle; // 0x2CD8
    c_verify_strings_task<2, 128> m_verify_strings_task; // 0x2E0C
    c_input_event_component m_result_event_component; // 0x3048
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_film_screenshot_storage_component ** out_film_screenshot_storage)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 187);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 188);
    assert_decomp(out_film_screenshot_storage, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 189);
    *out_film_screenshot_storage = cui_dynamic_cast<c_film_screenshot_storage_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_film_screenshot_storage_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 199);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __FILM_SCREENSHOT_STORAGE_COMPONENT_H__

