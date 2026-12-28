#pragma once
#ifndef __ENTER_LOBBY_COMPONENT_H__
#define __ENTER_LOBBY_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_enter_lobby_component : public c_event_handler_component
{
public:
    c_enter_lobby_component(void);
    c_enter_lobby_component(c_enter_lobby_component const & other);

    c_cui_string_id get_lobby_name(void) const;
    void set_lobby_name(c_cui_string_id lobby_name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    void enter_lobby(void);

    long m_lobby_name;
    c_cui_dialog_reference m_dialog_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ENTER_LOBBY_COMPONENT_H__


