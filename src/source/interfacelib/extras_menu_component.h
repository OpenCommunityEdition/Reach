#pragma once
#ifndef __EXTRAS_MENU_COMPONENT_H__
#define __EXTRAS_MENU_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"

/* ---------- constants */

/* ---------- definitions */

class c_extras_menu_component : public c_event_handler_component
{
public:
    c_extras_menu_component(void);
    c_extras_menu_component(c_extras_menu_component const & other);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_cui_dialog_reference m_dialog_reference;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EXTRAS_MENU_COMPONENT_H__

