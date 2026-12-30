#pragma once
#ifndef __PLAYER_MODEL_BASE_LIST_DATA_COMPONENT_H__
#define __PLAYER_MODEL_BASE_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_model_base_list_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_item_count = 30
    };

    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
    typedef c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> t_purchase_category_enum;

    struct s_item
    {
        long family_index;
        long name;
        long description;
        s_tag_reference bitmap_reference;
        long bitmap_frame;
        bool is_new;
        bool worn;
    };

    c_player_model_base_list_data_component(void);
    c_player_model_base_list_data_component(c_player_model_base_list_data_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum driving_controller_index);

    t_purchase_category_enum get_current_purchase_category(void) const;
    void set_current_purchase_category(t_purchase_category_enum current_purchase_category);

    long get_item_count(void) const;
    long get_item_family_index(long index) const;
    long get_item_display_family_index(long index) const;
    c_cui_string_id get_item_name(long index) const;
    c_cui_string_id get_item_description(long index) const;
    void get_item_bitmap_reference(long index, s_tag_reference * out_bitmap_reference) const;
    long get_item_bitmap_frame(long index) const;
    bool get_item_new(long index) const;
    bool get_item_worn(long index) const;
    bool get_initial_item_index(long & out_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(void);
    void clear_items(void);
    void add_item(
        long family_index,
        long name,
        long description,
        s_tag_reference const * bitmap_reference,
        long bitmap_frame,
        bool is_new,
        bool worn);

    long m_item_count;
    s_item m_items[k_maximum_item_count];
    e_controller_index m_driving_controller_index;
    s_player_configuration m_player_configuration;
    e_purchase_category m_current_purchase_category;
    long m_initial_item_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_player_model_base_list_data_component::get_item_bitmap_reference(
    long index,
    s_tag_reference * out_bitmap_reference) const
{
    assert_decomp(out_bitmap_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_model_base_list_data_component.h", 95);
    *out_bitmap_reference = m_items[index].bitmap_reference;
}

#endif // __PLAYER_MODEL_BASE_LIST_DATA_COMPONENT_H__

