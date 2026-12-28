#pragma once
#ifndef __CUSTOM_ANIMATION_COMPONENT_H__
#define __CUSTOM_ANIMATION_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_widget;

class c_custom_animation_component :
    public c_cui_object_component
{
public:
    enum e_trigger_action
    {
        _trigger_action_start = 0,
        _trigger_action_restart,
        _trigger_action_start_or_restart,
        _trigger_action_finish,

        k_trigger_action_count
    };

    typedef c_enum<e_trigger_action, char, _trigger_action_start, k_trigger_action_count> t_trigger_action;

    c_custom_animation_component(void);
    c_custom_animation_component(c_custom_animation_component const & other);

    c_cui_widget * get_component(void) const;
    void set_component(c_cui_widget * component);

    t_trigger_action get_trigger_on_action(void) const;
    void set_trigger_on_action(t_trigger_action action);
    c_cui_string_id get_trigger_on_animation_name(void) const;
    void set_trigger_on_animation_name(c_cui_string_id animation_name);
    bool get_trigger_on_allow_looping(void) const;
    void set_trigger_on_allow_looping(bool allow_looping);
    bool get_trigger_on_finish_on_stop(void) const;
    void set_trigger_on_finish_on_stop(bool finish_on_stop);
    bool get_trigger_on_auto_stop(void) const;
    void set_trigger_on_auto_stop(bool auto_stop);

    t_trigger_action get_trigger_off_action(void) const;
    void set_trigger_off_action(t_trigger_action action);
    c_cui_string_id get_trigger_off_animation_name(void) const;
    void set_trigger_off_animation_name(c_cui_string_id animation_name);
    bool get_trigger_off_allow_looping(void) const;
    void set_trigger_off_allow_looping(bool allow_looping);
    bool get_trigger_off_finish_on_stop(void) const;
    void set_trigger_off_finish_on_stop(bool finish_on_stop);
    bool get_trigger_off_auto_stop(void) const;
    void set_trigger_off_auto_stop(bool auto_stop);

    bool get_trigger(void) const;
    void set_trigger(bool trigger);

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum e_flags
    {
        _flag_trigger_on_allow_looping = 0,
        _flag_trigger_on_auto_stop,
        _flag_trigger_on_finish_on_stop,
        _flag_trigger_off_allow_looping,
        _flag_trigger_off_auto_stop,
        _flag_trigger_off_finish_on_stop,
        _flag_trigger,
        _flag_trigger_changed,

        k_flags_count
    };

    bool test_flag(e_flags flag) const;
    void set_flag(e_flags flag, bool value);
    bool get_trigger_changed(void) const;
    void set_trigger_changed(bool changed);
    void execute_play_action(e_trigger_action action, long animation_name, bool allow_looping, bool auto_stop);
    void execute_stop_action(long animation_name, bool finish_on_stop);
    void update_animation_state(void);

    c_cui_widget * m_component;
    c_flags<e_flags, unsigned char, k_flags_count> m_flags;
    e_trigger_action m_trigger_on_action;
    e_trigger_action m_trigger_off_action;
    long m_trigger_on_animation_name;
    long m_trigger_off_animation_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUSTOM_ANIMATION_COMPONENT_H__

