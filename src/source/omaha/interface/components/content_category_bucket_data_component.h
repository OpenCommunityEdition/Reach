#ifndef __CONTENT_CATEGORY_BUCKET_DATA_COMPONENT_H__
#define __CONTENT_CATEGORY_BUCKET_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\components\content_item_filter_component.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_category_bucket_data_component :
    public c_content_item_filter_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index;
    typedef c_enum<e_content_controller_state, char, 0, k_content_controller_state_count> t_controller_state;
    typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_item_category;

    c_content_category_bucket_data_component(void);
    virtual t_controller_index get_controller_index(void) const;
    virtual bool is_busy(void) const;

    void set_controller_index(t_controller_index controller_index);
    t_controller_state get_controller_content_state(void) const;
    long get_bucket_count(void) const;
    t_item_category get_bucket_category(long bucket_index) const;
    unsigned long get_bucket_item_count(long bucket_index) const;
    unsigned long get_screenshot_count(void) const;
    unsigned long get_film_count(void) const;
    unsigned long get_map_variant_count(void) const;
    unsigned long get_game_variant_count(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_content_category_bucket_data_component * data);
        bool operator()(s_content_enumeration_result const * enumeration_result);
        c_content_category_bucket_data_component * m_data;
    };

    class c_content_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_content_change_listener(void);
        void set_data(c_content_category_bucket_data_component * data);
        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    private:
        c_content_category_bucket_data_component * m_data;
    };

    void on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    static unsigned long c_content_category_bucket_data_component::* g_bucket_counts[4];

    e_controller_index m_controller_index;
    e_controller_index m_previous_controller_index;
    e_content_controller_state m_controller_content_state;
    unsigned long m_screenshot_count;
    unsigned long m_film_count;
    unsigned long m_map_variant_count;
    unsigned long m_game_variant_count;
    c_ui_content_enumerator m_enumerator;
    c_content_change_listener m_listener;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_CATEGORY_BUCKET_DATA_COMPONENT_H__

