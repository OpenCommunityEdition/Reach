#pragma once
#ifndef __RECOMMENDATION_LISTING_COMPONENT_H__
#define __RECOMMENDATION_LISTING_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\file_browser_recommendation_data.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\content\user_interface_transfer_enumerator.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;
class c_screen_pipe_component;

class c_recommendation_listing_component :
    public c_file_manager_listing_component
{
public:
    c_recommendation_listing_component(void);
    c_recommendation_listing_component(c_recommendation_listing_component const & other);

    virtual unsigned __int64 get_owner_id(void) const;
    virtual unsigned __int64 get_share_id(void) const;
    virtual bool file_share_is_owned_by_current_user(void) const;
    virtual long get_page_item_count(void) const;
    virtual long get_page_count(void) const;
    virtual c_enum<e_enumeration_state, unsigned char, 0, k_enumeration_state_count> get_enumeration_state(void) const;
    virtual long get_item_count(void) const;
    virtual bool get_item_is_new(long item_index) const;
    virtual s_online_file_metadata const * get_item_metadata(long element_index) const;
    virtual c_enum<e_transfer_state, unsigned char, 0, k_transfer_state_count> get_item_slot_type(long item_index) const;
    virtual e_content_item_type get_item_type(long item_index) const;
    virtual e_content_item_category get_item_file_category(long item_index) const;
    virtual wchar_t const * get_item_name(long item_index) const;
    virtual wchar_t const * get_item_description(long item_index) const;
    virtual char const * get_item_authored_by(long item_index) const;
    virtual char const * get_item_modified_by(long item_index) const;
    virtual char const * get_item_recommended_by(long item_index) const;
    virtual bool is_item_tag_busy(long item_index) const;
    virtual long get_item_tag_count(long item_index) const;
    virtual s_online_file_tag const * get_item_tag(long item_index, long tag_index) const;
    virtual c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> get_item_transfer_type(long item_index) const;
    virtual c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> get_item_transfer_status(long item_index) const;
    virtual float get_item_transfer_progress(long item_index) const;
    virtual long get_item_bungie_rating(long item_index) const;
    virtual long get_item_downloads(long item_index) const;
    virtual long get_item_size(long item_index) const;
    virtual long get_item_date(long item_index) const;
    virtual long get_item_length(long item_index) const;
    virtual long get_item_map_id(long item_index) const;

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> driving_controller_index);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    bool get_always_refresh(void) const;
    void set_always_refresh(bool always_refresh);

protected:
    virtual void do_update(c_cui_update_context * update_context);

    void initialize_internal(void);
    void update_internal(void);
    void update_user(void);
    void update_enumeration(void);
    void update_transfers(void);
    s_online_file_summary_listing_entry const * get_recommendation_summary_listing(void) const;
    s_online_file_recommendations_listing const * get_recommendation_listing(void) const;
    s_online_file_recommendations_listing const * get_recommendation_listing(long element_index) const;
    e_file_browser_result fetch_recommendation_summary_listing(
        unsigned __int64 user_xuid,
        s_online_file_summary_listing_entry const ** out_summary_listing);
    e_file_browser_result fetch_recommendation_listing(
        unsigned __int64 user_xuid,
        s_online_file_recommendations_listing const ** out_listing);

private:
    enum
    {
        k_page_item_count = c_online_file_recommendations_fetch::k_max_entry_count,
    };

    e_enumeration_state m_enumeration_state;
    e_controller_index m_driving_controller_index;
    unsigned __int64 m_user_xuid;
    bool m_always_refresh;
    bool m_refresh_requested;
    s_online_file_summary_listing_entry m_recommendation_summary_listing;
    bool m_recommendation_summary_listing_valid;
    bool m_recommendation_summary_listing_complete;
    __declspec(align(8)) s_online_file_recommendations_listing m_recommendation_listing;
    s_static_array<s_file_share_transfer_status, k_page_item_count> m_transfer_statuses;
    bool m_recommendation_listing_valid;
    bool m_recommendation_listing_complete;
    c_file_browser_pipe_component * m_pipe_component;
    __declspec(align(8)) c_ui_transfer_enumerator m_transfer_enumerator;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RECOMMENDATION_LISTING_COMPONENT_H__

