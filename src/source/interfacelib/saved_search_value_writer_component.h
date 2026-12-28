#pragma once
#ifndef __SAVED_SEARCH_VALUE_WRITER_COMPONENT_H__
#define __SAVED_SEARCH_VALUE_WRITER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\saved_search_options_list_data_component.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;

class c_saved_search_value_writer_component :
    public c_cui_object_component
{
public:
    typedef c_enum<c_saved_search_options_list_data_component::e_field, unsigned char, c_saved_search_options_list_data_component::_field_file_type, c_saved_search_options_list_data_component::k_field_count> t_search_field;

    c_saved_search_value_writer_component(void);
    c_saved_search_value_writer_component(c_saved_search_value_writer_component const & other);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

    t_search_field get_search_field(void) const;
    void set_search_field(t_search_field search_field);

    long get_current_field_value(void) const;
    void set_current_field_value(long current_field_value);

    wchar_t const * get_current_gamertag_string(void) const;
    void set_current_gamertag_string(wchar_t const * current_gamertag_string);

    wchar_t const * get_current_tag_string(void) const;
    void set_current_tag_string(wchar_t const * current_tag_string);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_value(void);

    c_file_browser_pipe_component * m_pipe_component;
    long m_search_field;
    long m_current_field_value;
    c_static_wchar_string<16> m_current_gamertag_string;
    c_static_wchar_string<24> m_current_tag_string;
    bool m_gamertag_dirty;
    bool m_tag_dirty;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_VALUE_WRITER_COMPONENT_H__


