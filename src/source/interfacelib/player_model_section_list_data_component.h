#pragma once
#ifndef __PLAYER_MODEL_SECTION_LIST_DATA_COMPONENT_H__
#define __PLAYER_MODEL_SECTION_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_appearance.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_model_section_list_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_item_count = 13
    };

    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
    typedef c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> t_player_model_choice_enum;
    typedef c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> t_purchase_category_enum;

    struct s_item
    {
        long name;
        e_purchase_category purchase_category;
        bool is_new;
    };

    c_player_model_section_list_data_component(void);
    c_player_model_section_list_data_component(c_player_model_section_list_data_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum driving_controller_index);

    t_player_model_choice_enum get_current_model(void) const;
    void set_current_model(t_player_model_choice_enum current_model);

    bool get_has_new_supply_depot_items(void) const;

    long get_item_count(void) const;
    t_purchase_category_enum get_item_purchase_category(long index) const;
    c_cui_string_id get_item_name(long index) const;
    bool get_item_new(long index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(void);
    void clear_items(void);
    void add_item(long name, e_purchase_category purchase_category);

    long m_item_count;
    s_item m_items[k_maximum_item_count];
    e_controller_index m_driving_controller_index;
    t_player_model_choice_enum m_current_model;
    bool m_has_new_supply_depot_items;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_SECTION_LIST_DATA_COMPONENT_H__

