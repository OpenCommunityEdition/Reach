#pragma once
#ifndef __RECOMMENDATION_SUMMARY_COMPONENT_H__
#define __RECOMMENDATION_SUMMARY_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\file_manager_summary_component.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\file_browser_catalog_data.h"
#include "omaha\networking\online\files\online_file_summary_listing.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;

class c_recommendation_summary_component :
    public c_file_manager_summary_component
{
public:
    c_recommendation_summary_component(void);
    c_recommendation_summary_component(c_recommendation_summary_component const & other);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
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
    s_online_file_summary_listing_entry const * get_recommendation_summary_listing(void) const;
    e_file_browser_result fetch_recommendation_summary_listing(unsigned __int64 user_xuid, s_online_file_summary_listing_entry const ** out_listing);

private:
    e_enumeration_state m_enumeration_state;
    e_controller_index m_driving_controller_index;
    unsigned __int64 m_current_user_xuid;
    bool m_enabled;
    bool m_always_refresh;
    bool m_refresh_requested;
    s_online_file_summary_listing_entry m_summary_listing;
    bool m_summary_listing_valid;
    bool m_summary_listing_complete;
    c_file_browser_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RECOMMENDATION_SUMMARY_COMPONENT_H__

