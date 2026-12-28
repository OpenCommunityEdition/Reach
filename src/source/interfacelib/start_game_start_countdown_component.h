#pragma once
#ifndef __START_GAME_START_COUNTDOWN_COMPONENT_H__
#define __START_GAME_START_COUNTDOWN_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_start_game_start_countdown_component :
    public c_event_handler_component
{
public:
    enum e_countdown_sound_type
    {
        _countdown_sound_type_none = 0,
        _countdown_sound_type_standard = 1,
        _countdown_sound_type_quiet = 2,
        k_countdown_sound_type_count = 3
    };

    typedef c_enum<e_countdown_sound_type, char, _countdown_sound_type_none, k_countdown_sound_type_count, s_default_enum_string_resolver> t_countdown_sound_type_enum;

    c_start_game_start_countdown_component(void);
    c_start_game_start_countdown_component(c_start_game_start_countdown_component const & other);

    t_countdown_sound_type_enum get_sound_type(void) const;
    void set_sound_type(t_countdown_sound_type_enum sound_type);
    long get_countdown_accelerate_limit(void) const;
    void set_countdown_accelerate_limit(long countdown_accelerate_limit);
    long get_sound_warn_time(void) const;
    void set_sound_warn_time(long sound_warn_time);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    e_countdown_sound_type m_sound_type; // 0x54
    long m_countdown_accelerate_limit; // 0x58
    long m_sound_warn_time; // 0x5C
    long m_last_warned_second; // 0x60
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_GAME_START_COUNTDOWN_COMPONENT_H__

