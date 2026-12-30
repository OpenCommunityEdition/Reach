#ifndef __CONTENT_ITEM_FILE_DETAILS_PIPE_COMPONENT_H__
#define __CONTENT_ITEM_FILE_DETAILS_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\components\file_details_pipe_component.h"
#include "omaha\saved_games\content\content.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_file_details_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_item_full_data_component;

class c_content_item_file_details_pipe :
    public c_file_details_pipe
{
public:
    c_content_item_file_details_pipe(void);

    s_content_item_platform_handle const & get_platform_handle(void) const
    {
        return m_platform_handle;
    }

    void set_platform_handle(s_content_item_platform_handle const & platform_handle)
    {
        m_platform_handle = platform_handle;
    }

    bool is_metadata_valid(void) const
    {
        return m_metadata_valid;
    }

    void set_metadata_valid(bool metadata_valid)
    {
        m_metadata_valid = metadata_valid;
    }

private:
    s_content_item_platform_handle m_platform_handle;
    bool m_metadata_valid;
};

class c_content_item_file_details_pipe_component :
    public c_file_details_pipe_component
{
public:
    c_content_item_file_details_pipe_component(void);

    c_content_item_file_details_pipe * get_pipe(void) const
    {
        return static_cast<c_content_item_file_details_pipe *>(c_file_details_pipe_component::get_pipe());
    }

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

class c_content_item_file_details_pipe_writer_component :
    public c_file_details_pipe_writer_component
{
public:
    c_content_item_file_details_pipe_writer_component(void);

    c_content_item_full_data_component * get_content_item_data(void) const
    {
        return m_content_item_data;
    }

    void set_content_item_data(c_content_item_full_data_component * content_item_data)
    {
        m_content_item_data = content_item_data;
    }

    long get_item_index(void) const
    {
        return m_item_index;
    }

    void set_item_index(long item_index)
    {
        m_item_index = item_index;
    }

    c_content_item_file_details_pipe * get_pipe(void) const
    {
        c_content_item_file_details_pipe_component * pipe_component =
            cui_dynamic_cast<c_content_item_file_details_pipe_component *>(get_pipe_component());
        return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static unsigned long const k_busy_millisecond_delay;

    c_content_item_full_data_component * m_content_item_data;
    long m_item_index;
    bool m_waiting_for_open;
    unsigned long m_busy_elapsed_milliseconds;
    s_content_item_platform_handle m_platform_handle;
};

class c_content_item_file_details_pipe_reader_component :
    public c_file_details_pipe_reader_component
{
public:
    c_content_item_file_details_pipe_reader_component(void);

    bool is_metadata_valid(bool * out_metadata_valid) const
    {
        assert_tag_debug_untracked_jul_11_2011(133, out_metadata_valid);

        c_content_item_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_metadata_valid = pipe->is_metadata_valid(), true);
    }

    c_content_item_file_details_pipe * get_pipe(void) const
    {
        c_content_item_file_details_pipe_component * pipe_component =
            cui_dynamic_cast<c_content_item_file_details_pipe_component *>(get_pipe_component());
        return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_content_item_file_details_pipe_component ** out_content_item_file_details_pipe_component)
{
    assert_tag_debug_untracked_jul_11_2011(145, property_value);
    assert_tag_debug_untracked_jul_11_2011(146, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(147, out_content_item_file_details_pipe_component);
    *out_content_item_file_details_pipe_component = cui_dynamic_cast<c_content_item_file_details_pipe_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_content_item_file_details_pipe_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(158, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CONTENT_ITEM_FILE_DETAILS_PIPE_COMPONENT_H__


