#ifndef __FILE_MANAGER_LISTING_COMPONENT_H__
#define __FILE_MANAGER_LISTING_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_listing_component :
    public c_cui_object_component
{
public:
    virtual ~c_file_manager_listing_component(void);
    virtual unsigned __int64 get_owner_id(void) const = 0;
    virtual unsigned __int64 get_share_id(void) const = 0;
    virtual bool file_share_is_owned_by_current_user(void) const = 0;
    virtual long get_page_item_count(void) const = 0;
    virtual long get_page_count(void) const;

protected:
    c_file_manager_listing_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    c_static_wchar_string<256> m_status_message;
    long m_page_index;
    long m_item_count;
};

/* ---------- prototypes */

extern bool file_manager_listing_get_xuid_and_share_id(
    c_file_manager_listing_component const * listing,
    unsigned __int64 * out_xuid,
    unsigned __int64 * out_share_id);

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_LISTING_COMPONENT_H__

