#pragma once
#ifndef __NOTIFY_NEW_USER_BONUSES_COMPONENT_H__
#define __NOTIFY_NEW_USER_BONUSES_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_notify_new_user_bonuses_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, k_no_controller, 255> t_controller_index_enum;

    c_notify_new_user_bonuses_component(void);
    c_notify_new_user_bonuses_component(c_notify_new_user_bonuses_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum driving_controller_index);

    c_cui_string_id get_initial_credits_message_string_id(void) const;
    void set_initial_credits_message_string_id(c_cui_string_id string_id);

    c_cui_string_id get_loyalty_credits_message_string_id(void) const;
    void set_loyalty_credits_message_string_id(c_cui_string_id string_id);

    c_cui_string_id get_generic_credits_message_string_id(void) const;
    void set_generic_credits_message_string_id(c_cui_string_id string_id);

    long get_initial_credits_amount(void) const { return m_initial_credits_amount; }
    long get_loyalty_credits_amount(void) const { return m_loyalty_credits_amount; }
    long get_generic_credits_amount(void) const { return m_generic_credits_amount; }

private:
    virtual void do_update(c_cui_update_context * update_context);
    void update(c_cui_update_context * update_context);

    e_controller_index m_driving_controller_index;
    long m_next_toast_time;
    long m_initial_credits_amount;
    long m_loyalty_credits_amount;
    long m_generic_credits_amount;
    long m_initial_credits_message_string_id;
    long m_loyalty_credits_message_string_id;
    long m_generic_credits_message_string_id;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NOTIFY_NEW_USER_BONUSES_COMPONENT_H__

