#pragma once
#ifndef __BOOT_BETRAYER_COMPONENT_H__
#define __BOOT_BETRAYER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\cui_dialog.h"

/* ---------- constants */

/* ---------- definitions */

class c_boot_betrayer_component : public c_event_handler_component
{
public:
    c_boot_betrayer_component(void);
    c_boot_betrayer_component(c_boot_betrayer_component const & other);
    virtual ~c_boot_betrayer_component(void);

    s_player_identifier get_player_identifier(void) const;
    void set_player_identifier(s_player_identifier player_identifier);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    e_controller_index m_booting_controller_index;
    s_player_identifier m_player_identifier;
    c_cui_dialog_reference m_dialog_reference;
    bool m_boot_attempted;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __BOOT_BETRAYER_COMPONENT_H__

