#pragma once
#ifndef __SAVED_SEARCH_SUMMARY_COMPONENT_H__
#define __SAVED_SEARCH_SUMMARY_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\file_manager_summary_component.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\networking\online\files\online_file_search.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_file_browser_pipe_component;
class c_screen_pipe_component;

class c_saved_search_summary_component :
    public c_file_manager_summary_component
{
public:
    c_saved_search_summary_component(void);
    c_saved_search_summary_component(c_saved_search_summary_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);

    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);

    long get_search_index(void) const;
    void set_search_index(long search_index);

    bool get_enabled(void) const;
    void set_enabled(bool enabled);

    bool get_always_refresh(void) const;
    void set_always_refresh(bool always_refresh);

    virtual t_enumeration_state_enum get_enumeration_state(void) const;
    virtual bool has_new_items(void) const;
    virtual long get_item_count(e_content_item_category category) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

    void initialize_internal(void);
    void update_internal(void);
    void update_user(void);
    void update_enumeration(void);

    s_online_file_search_query const * get_search_query(void) const;
    s_online_file_summary_listing_entry const * get_search_summary_listing(void) const;
    s_online_file_search_query const * fetch_search_query(unsigned __int64 user_xuid, unsigned __int64 * out_share_id, long search_index);
    e_file_browser_result fetch_search_summary_listing(unsigned __int64 user_xuid, unsigned __int64 share_id, s_online_file_search_query const * query, s_online_file_summary_listing_entry const ** out_listing);

private:
    e_enumeration_state m_enumeration_state; // 0x38
    e_controller_index m_driving_controller_index; // 0x3C
    unsigned __int64 m_current_user_xuid; // 0x40
    long m_search_index; // 0x48
    bool m_enabled; // 0x4C
    bool m_always_refresh; // 0x4D
    bool m_refresh_requested; // 0x4E
    long m_enumerated_search_index; // 0x50
    s_online_file_search_query m_search_query; // 0x54
    unsigned __int64 m_search_share_id; // 0x88
    bool m_search_query_valid; // 0x90
    s_online_file_summary_listing_entry m_summary_listing; // 0x94
    bool m_summary_listing_valid; // 0xB8
    bool m_summary_listing_complete; // 0xB9
    c_file_browser_pipe_component * m_pipe_component; // 0xBC
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_SEARCH_SUMMARY_COMPONENT_H__


