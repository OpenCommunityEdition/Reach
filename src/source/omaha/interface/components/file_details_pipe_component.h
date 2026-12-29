#ifndef __FILE_DETAILS_PIPE_COMPONENT_H__
#define __FILE_DETAILS_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_details_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;

class c_file_details_pipe :
    public c_cui_screen_pipe
{
public:
    c_file_details_pipe(void);
    c_file_details_pipe(s_content_item_metadata const & metadata);

    void set_metadata(s_content_item_metadata const * metadata)
    {
        assert_tag_debug_untracked_jul_11_2011(52, metadata);
        m_metadata = *metadata;
    }

    void set_file_count(long file_count)
    {
        m_file_count = file_count;
    }

    void set_file_index(long file_index)
    {
        m_file_index = file_index;
    }

    void set_busy(bool busy)
    {
        m_busy = busy;
    }

    void set_corrupt(bool corrupt)
    {
        m_corrupt = corrupt;
    }

private:
    c_content_item_metadata m_metadata;
    c_cui_input_event m_input_event;
    long m_event_name;
    c_cui_input_event m_auxiliary_input_event;
    long m_auxiliary_event_name;
    long m_file_count;
    long m_file_index;
    bool m_busy;
    bool m_corrupt;
    unsigned long m_share_quota_slot_count;
    unsigned long m_share_file_count;
    unsigned long m_share_quota_byte_count;
    unsigned long m_share_byte_count;
    bool m_built_in;
};

class c_file_details_pipe_component :
    public c_screen_pipe_component
{
public:
    c_file_details_pipe * get_pipe(void) const
    {
        return static_cast<c_file_details_pipe *>(c_screen_pipe_component::get_pipe());
    }

protected:
    c_file_details_pipe_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

class c_file_details_pipe_client_component :
    public c_screen_pipe_client_component
{
public:
    c_file_details_pipe * get_pipe(void) const
    {
        c_file_details_pipe_component * pipe_component = cui_dynamic_cast<c_file_details_pipe_component *>(get_pipe_component());
        return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    }

protected:
    c_file_details_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

class c_file_details_pipe_writer_component :
    public c_file_details_pipe_client_component
{
protected:
    c_file_details_pipe_writer_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    virtual void do_update(c_cui_update_context * update_context);

    e_controller_index m_controller_index;
    c_file_browser_pipe_component * m_file_browser_pipe_component;
};

class c_file_details_pipe_reader_component :
    public c_file_details_pipe_client_component
{
protected:
    c_file_details_pipe_reader_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    virtual void do_update(c_cui_update_context * update_context);

    c_input_event_component m_input_event_component;
    c_input_event_component m_auxiliary_input_event_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __FILE_DETAILS_PIPE_COMPONENT_H__
