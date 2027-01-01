#pragma once
#ifndef __PLAYER_MODEL_PIECE_LIST_DATA_COMPONENT_H__
#define __PLAYER_MODEL_PIECE_LIST_DATA_COMPONENT_H__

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

class c_player_model_piece_list_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_item_count = 20
    };

    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
    typedef c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> t_purchase_category_enum;

    struct s_item
    {
        long family_item_index;
        long name;
        long description;
        s_tag_reference bitmap_reference;
        long bitmap_frame;
        long cost;
        bool purchased;
        bool locked;
        bool is_new;
        bool worn;
        s_tag_reference sound_reference;
    };

    c_player_model_piece_list_data_component(void);
    c_player_model_piece_list_data_component(c_player_model_piece_list_data_component const & other);
    virtual ~c_player_model_piece_list_data_component(void);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum driving_controller_index);

    t_purchase_category_enum get_current_purchase_category(void) const;
    void set_current_purchase_category(t_purchase_category_enum current_purchase_category);

    long get_current_base(void) const;
    void set_current_base(long current_base);

    long get_item_count(void) const;
    long get_item_family_item_index(long index) const;
    long get_item_family_display_item_index(long index) const;
    c_cui_string_id get_item_name(long index) const;
    c_cui_string_id get_item_description(long index) const;
    void get_item_bitmap_reference(long index, s_tag_reference * out_bitmap_reference) const;
    long get_item_bitmap_frame(long index) const;
    long get_item_cost(long index) const;
    bool get_item_locked(long index) const;
    bool get_item_purchased(long index) const;
    bool get_item_new(long index) const;
    bool get_item_worn(long index) const;
    s_tag_reference get_item_sound_reference(long index) const;
    bool get_initial_item_index(long & out_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(void);
    void clear_items(void);
    void add_item(
        long family_item_index,
        long name,
        long description,
        s_tag_reference const * bitmap_reference,
        long bitmap_frame,
        long cost,
        bool locked,
        bool purchased,
        bool is_new,
        bool worn,
        s_tag_reference const * sound_reference);

    long m_item_count;
    s_item m_items[k_maximum_item_count];
    e_controller_index m_driving_controller_index;
    s_player_configuration m_player_configuration;
    e_purchase_category m_current_purchase_category;
    long m_current_base;
    long m_initial_item_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_player_model_piece_list_data_component::get_item_bitmap_reference(
    long index,
    s_tag_reference * out_bitmap_reference) const
{
    assert_decomp(out_bitmap_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/player_model_piece_list_data_component.h", 113);
    *out_bitmap_reference = m_items[index].bitmap_reference;
}

#endif // __PLAYER_MODEL_PIECE_LIST_DATA_COMPONENT_H__

