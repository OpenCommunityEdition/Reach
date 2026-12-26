#ifndef __SEND_GAME_INVITE_COMPONENT_H__
#define __SEND_GAME_INVITE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\networking\online\online_guide.h"

/* ---------- constants */

/* ---------- definitions */

class c_send_game_invite_component : public c_event_handler_component
{
public:
    c_send_game_invite_component(void);
    virtual ~c_send_game_invite_component(void);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);
    bool get_result_event_component(c_input_event_component ** out_result_event_component) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    c_invite_task m_invite_task;                         // +0x58
    c_input_event_component m_result_event_component;    // +0x280
    c_cui_in_progress_reference m_in_progress_reference; // +0x2D0
    s_player_configuration m_player_configuration;       // +0x2D8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool c_send_game_invite_component::get_result_event_component(c_input_event_component ** out_result_event_component) const
{
    assert_decomp(out_result_event_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/send_game_invite_component.h", 59);
    return (m_result_event_component.get_event_name() != -1)
        ? (*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component), 1)
        : 0;
}

#endif // __SEND_GAME_INVITE_COMPONENT_H__

