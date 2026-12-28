#pragma once
#ifndef __PLAYER_MODEL_UPDATE_NEW_ITEM_RECORD_EVENT_HANDLER_COMPONENT_H__
#define __PLAYER_MODEL_UPDATE_NEW_ITEM_RECORD_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_model_update_new_item_record_event_handler_component : public c_event_handler_component
{
public:
    c_player_model_update_new_item_record_event_handler_component(void);
    c_player_model_update_new_item_record_event_handler_component(c_player_model_update_new_item_record_event_handler_component const & other);
    virtual ~c_player_model_update_new_item_record_event_handler_component(void);

    c_input_event_component * get_purchased_event(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

    void make_currently_viewed_flags(
        e_controller_index controller_index,
        c_big_flags<256> & currently_viewed_flags,
        c_big_flags<256> const & previously_viewed_flags,
        e_purchase_category * out_category);

private:
    c_input_event_component * m_purchased_event; // +0x54
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_UPDATE_NEW_ITEM_RECORD_EVENT_HANDLER_COMPONENT_H__


