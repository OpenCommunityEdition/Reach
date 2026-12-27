#pragma once
#ifndef __FILE_MANAGER_SUBSCRIBE_BNET_PRO_COMPONENT_H__
#define __FILE_MANAGER_SUBSCRIBE_BNET_PRO_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\c_player_marketplace.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_subscribe_bnet_pro_component : public c_event_handler_component
{
public:
    typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_controller_index;

    c_file_manager_subscribe_bnet_pro_component(void);
    c_file_manager_subscribe_bnet_pro_component(c_file_manager_subscribe_bnet_pro_component const & other);

    t_controller_index get_driving_controller_index(void) const
    {
        return t_controller_index(m_driving_controller_index);
    }

    void set_driving_controller_index(t_controller_index controller_index)
    {
        m_driving_controller_index = controller_index;
    }

    wchar_t const * get_button_text(void) const
    {
        return m_button_text.get_string();
    }

    wchar_t const * get_message_text(void) const
    {
        return m_message_text.get_string();
    }

    bool is_subscribed(void) const
    {
        return m_is_subscribed;
    }

    bool is_subscribed_renew(void) const
    {
        return m_is_subscribed_renew;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    e_controller_index m_driving_controller_index;
    bool m_is_subscribed;
    bool m_is_subscribed_renew;
    c_static_wchar_string<256> m_button_text;
    c_static_wchar_string<256> m_message_text;
};

/* ---------- prototypes */

bool get_bnet_pro_button_text(e_controller_index controller_index, c_static_wchar_string<256> & out_text);
bool get_bnet_pro_message_text(e_controller_index controller_index, c_static_wchar_string<256> & out_text);
c_player_marketplace::e_subscription_status get_bnet_pro_status(e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_MANAGER_SUBSCRIBE_BNET_PRO_COMPONENT_H__

