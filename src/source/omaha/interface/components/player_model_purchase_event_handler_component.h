#pragma once
#ifndef __PLAYER_MODEL_PURCHASE_EVENT_HANDLER_COMPONENT_H__
#define __PLAYER_MODEL_PURCHASE_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"

/* ---------- constants */

enum
{
    k_cui_player_model_purchase_event_handler_id = 0x001000FB,
};

/* ---------- definitions */

typedef c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver> t_purchase_category_enum;
typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_controller_index_enum;

class c_player_model_purchase_event_handler_component :
    public c_dialog_event_handler_component
{
public:
    c_player_model_purchase_event_handler_component(void);
    c_player_model_purchase_event_handler_component(c_player_model_purchase_event_handler_component const & other);
    virtual ~c_player_model_purchase_event_handler_component(void);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);

    t_purchase_category_enum get_current_purchase_category(void) const;
    void set_current_purchase_category(t_purchase_category_enum purchase_category);

    long get_current_base(void) const;
    void set_current_base(long base);

    long get_current_piece(void) const;
    void set_current_piece(long piece);

    c_input_event_component * get_worn_event(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

    bool get_family_item_handle(s_purchasable_item_handle * out_item_handle);

private:
    e_controller_index m_driving_controller_index;
    e_purchase_category m_current_purchase_category;
    long m_current_base;
    long m_current_piece;
    s_player_configuration m_player_configuration;
    e_purchase_category m_worn_purchase_category;
    c_input_event_component * m_worn_event;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_PURCHASE_EVENT_HANDLER_COMPONENT_H__

