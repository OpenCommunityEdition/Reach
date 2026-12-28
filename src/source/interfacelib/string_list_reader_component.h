#pragma once
#ifndef __STRING_LIST_READER_COMPONENT_H__
#define __STRING_LIST_READER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_string_list_reader_component :
    public c_cui_object_component
{
public:
    c_string_list_reader_component(void);
    c_string_list_reader_component(c_string_list_reader_component const & other);

    s_tag_reference const & get_tag_reference(void) const;
    bool set_tag_reference(s_tag_reference const & tag_reference);

    c_cui_string_id get_text_id(void) const;
    void set_text_id(c_cui_string_id text_id);

    wchar_t const * get_text(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    s_tag_reference m_tag_reference;
    long m_text_id;
    c_static_wchar_string<1024> m_text;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __STRING_LIST_READER_COMPONENT_H__


