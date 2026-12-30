#pragma once
#ifndef __PREDEFINED_SEARCH_SUMMARY_COMPONENT_H__
#define __PREDEFINED_SEARCH_SUMMARY_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\file_manager_summary_component.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\networking\online\files\online_file_predefined_search_queries.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;

class c_predefined_search_summary_component :
    public c_file_manager_summary_component
{
public:
    c_predefined_search_summary_component(void);
    c_predefined_search_summary_component(c_predefined_search_summary_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index);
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
    s_online_file_predefined_search_query const * get_search_query(void) const;
    s_online_file_summary_listing_entry const * get_search_summary_listing(void) const;
    e_file_browser_result fetch_search_query(unsigned __int64 user_xuid, long search_index, s_online_file_predefined_search_query const ** out_query);
    e_file_browser_result fetch_search_summary_listing(unsigned __int64 user_xuid, s_online_file_predefined_search_query const * query, s_online_file_summary_listing_entry const ** out_listing);

private:
    e_enumeration_state m_enumeration_state; // +0x38 (56)
    e_controller_index m_driving_controller_index; // +0x3C (60)
    unsigned __int64 m_current_user_xuid; // +0x40 (64)
    long m_search_index; // +0x48 (72)
    bool m_enabled; // +0x4C (76)
    bool m_always_refresh; // +0x4D (77)
    bool m_refresh_requested; // +0x4E (78)
    long m_enumerated_search_index; // +0x50 (80)
    s_online_file_predefined_search_query m_search_query; // +0x54 (84, 588B)
    bool m_search_query_valid; // +0x2A0 (672)
    s_online_file_summary_listing_entry m_summary_listing; // +0x2A4 (676, 36B)
    bool m_summary_listing_valid; // +0x2C8 (712)
    bool m_summary_listing_complete; // +0x2C9 (713)
    c_file_browser_pipe_component * m_pipe_component; // +0x2CC (716)
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PREDEFINED_SEARCH_SUMMARY_COMPONENT_H__

