#pragma once
#ifndef __PLAYER_BOOT_COMPONENT_H__
#define __PLAYER_BOOT_COMPONENT_H__

/* ---------- headers */

#include "interfacelib\dialog_event_handler_component.h"
#include "omaha\game\players.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_boot_component : public c_dialog_event_handler_component
{
public:
    c_player_boot_component(void);
    c_player_boot_component(c_player_boot_component const & other);

    s_player_identifier get_player_identifier(void) const;
    void set_player_identifier(s_player_identifier const & player_identifier);

protected:
    virtual void do_handle_dialog_result(c_cui_update_context * update_context, s_cui_dialog_result * dialog_result);

private:
    s_player_identifier m_player_identifier;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_BOOT_COMPONENT_H__

