#ifndef __PREPARE_GAME_FOR_CHALLENGE_EVENT_HANDLER_COMPONENT_H__
#define __PREPARE_GAME_FOR_CHALLENGE_EVENT_HANDLER_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\game\challenges\challenge_definitions.h"
#include "omaha\game\game_mode_definitions.h"
#include "omaha\interface\components\active_challenges_list_data_component.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_dialog.h"
#include "omaha\interface\cui\cui_in_progress.h"
#include "omaha\interface\gui_game_setup_storage.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/prepare_game_for_challenge_event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_game_type, char, _game_type_campaign, k_game_type_count> t_game_type_enum;
typedef c_enum<e_game_activity_type, char, _game_activity_type_custom_game, k_game_activity_type_count> t_game_activity_type_enum;

class c_prepare_game_for_challenge_event_handler_component :
    public c_event_handler_component
{
public:
    enum e_state
    {
        _state_idle = 0,
        _state_wait_for_campaign_save_enumeration = 1,
        _state_prompt_campaign_save_deletion = 2,
    };

    c_prepare_game_for_challenge_event_handler_component(void);
    c_prepare_game_for_challenge_event_handler_component(c_prepare_game_for_challenge_event_handler_component const & other);

    long get_selected_challenge_index(void) const
    {
        return m_selected_challenge_index;
    }

    void set_selected_challenge_index(long selected_challenge_index)
    {
        m_selected_challenge_index = selected_challenge_index;
    }

    c_active_challenges_list_data_component * get_challenge_list_component(void) const
    {
        return m_challenge_list_component;
    }

    void set_challenge_list_component(c_active_challenges_list_data_component * challenge_list_component)
    {
        m_challenge_list_component = challenge_list_component;
    }

    t_game_type_enum get_game_type(void) const
    {
        return t_game_type_enum(m_game_type);
    }

    t_game_activity_type_enum get_game_activity_type(void) const
    {
        return t_game_activity_type_enum(m_game_activity_type);
    }

    bool get_result_event_component(c_input_event_component ** out_result_event_component) const
    {
        assert_tag_debug_untracked_jul_11_2011(90, out_result_event_component);
        return m_result_event_component.get_event_name() != k_string_id_invalid
            ? (*out_result_event_component = const_cast<c_input_event_component *>(&m_result_event_component), 1)
            : 0;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    void wait_for_campaign_save_enumeration(c_cui_update_context * update_context);
    void prompt_campaign_save_deletion(c_cui_update_context * update_context);
    void update_wait_for_campaign_save_enumeration(c_cui_update_context * update_context);
    void update_prompt_campaign_save_deletion(c_cui_update_context * update_context);
    void prepare_campaign_challenge(void);
    void prepare_survival_challenge(void);
    void prepare_multiplayer_challenge(void);
    void prepare_matchmaking_challenge(void);

    e_state m_state;                                                    // +0x54
    long m_selected_challenge_index;                                    // +0x58
    c_active_challenges_list_data_component * m_challenge_list_component; // +0x5C
    s_challenge_definition m_challenge_definition;                      // +0x60 (0x50)
    e_game_type m_game_type;                                            // +0xB0
    e_game_activity_type m_game_activity_type;                          // +0xB4
    c_gui_single_game_setup_storage m_game_setup_storage;               // +0xB8 (0x1D430)
    c_cui_in_progress_reference m_in_progress_reference;                // +0x1D4E8 (0x08)
    c_cui_dialog_reference m_dialog_reference;                          // +0x1D4F0 (0x08)
    c_input_event_component m_result_event_component;                   // +0x1D4F8 (0x50)
}; // 0x1D548 (120136)

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __PREPARE_GAME_FOR_CHALLENGE_EVENT_HANDLER_COMPONENT_H__

