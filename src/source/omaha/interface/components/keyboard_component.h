#pragma once
#ifndef __KEYBOARD_COMPONENT_H__
#define __KEYBOARD_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum e_virtual_keyboard_character_flags
{
    _virtual_keyboard_character_flag_default = 0,
    _virtual_keyboard_character_flag_alphabet,
    _virtual_keyboard_character_flag_email,
    _virtual_keyboard_character_flag_password,
    _virtual_keyboard_character_flag_phone,
    _virtual_keyboard_character_flag_latin_alphabet,
    _virtual_keyboard_character_flag_alphabet_no_space,
    _virtual_keyboard_character_flag_numeric,
    _virtual_keyboard_character_flag_hex,
    _virtual_keyboard_character_flag_ip_address,
    _virtual_keyboard_character_flag_url,
    _virtual_keyboard_character_flag_alphabet_plus_symbols,
    _virtual_keyboard_character_flag_numeric_plus_symbols,
    _virtual_keyboard_character_flag_gamertag,
    _virtual_keyboard_character_flag_multi_line,
    _virtual_keyboard_character_flag_service_tag,
    _virtual_keyboard_character_flag_file_name,
    _virtual_keyboard_character_flag_search_string,
    _virtual_keyboard_character_flag_select_ok,
    _virtual_keyboard_character_flag_highlight_initial,
    k_virtual_keyboard_character_flag_count,
};

/* ---------- definitions */

class c_input_event_component;
class c_virtual_keyboard_task;

class c_keyboard_component : public c_event_handler_component
{
public:
    enum e_validation_type
    {
        _validation_type_none = 0,
        _validation_type_non_empty,
        _validation_type_non_whitespace,
        k_validation_type_count,
    };

    typedef c_enum<e_virtual_keyboard_character_flags, char, 0, k_virtual_keyboard_character_flag_count> t_keyboard_mode_enum;
    typedef c_enum<e_validation_type, unsigned char, 0, k_validation_type_count> t_validation_type_enum;

    c_keyboard_component(void);
    virtual ~c_keyboard_component(void);

    t_keyboard_mode_enum get_keyboard_mode(void) const;
    void set_keyboard_mode(t_keyboard_mode_enum keyboard_mode);

    long get_max_length(void) const;
    void set_max_length(long max_length);

    bool get_select_ok(void) const;
    void set_select_ok(bool select_ok);

    bool get_highlight_initial(void) const;
    void set_highlight_initial(bool highlight_initial);

    bool get_sanitized(void) const;
    void set_sanitized(bool sanitized);

    t_validation_type_enum get_validation_type(void) const;
    void set_validation_type(t_validation_type_enum validation_type);

    bool get_ready(void) const;
    wchar_t const * get_string(void) const;

    c_cui_string_id get_default_text_id(void) const;
    void set_default_text_id(c_cui_string_id default_text_id);
    wchar_t const * get_default_text(void) const;
    bool set_default_text(wchar_t const * default_text);

    c_cui_string_id get_title_id(void) const;
    void set_title_id(c_cui_string_id title_id);
    wchar_t const * get_title(void) const;
    bool set_title(wchar_t const * title);

    c_cui_string_id get_description_id(void) const;
    void set_description_id(c_cui_string_id description_id);
    wchar_t const * get_description(void) const;
    bool set_description(wchar_t const * description);

    c_cui_string_id get_temp_profile_alert_name(void) const;
    void set_temp_profile_alert_name(c_cui_string_id temp_profile_alert_name);

    c_input_event_component * get_completed_input_event(void) const;

    c_cui_string_id get_completed_input_event_name(void) const;
    void set_completed_input_event_name(c_cui_string_id completed_input_event_name);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);
    bool launch(c_cui_update_context * update_context, e_controller_index controller_index);

private:
    c_virtual_keyboard_task * m_keyboard_task;
    c_static_wchar_string<256> m_string;
    e_virtual_keyboard_character_flags m_keyboard_mode;
    long m_max_length;
    bool m_select_ok;
    bool m_highlight_initial;
    bool m_sanitized;
    bool m_ready;
    e_validation_type m_validation_type;
    bool m_pending_launch;
    e_controller_index m_controller_index;
    long m_default_text_id;
    long m_title_id;
    long m_description_id;
    c_static_wchar_string<256> m_default_text;
    c_static_wchar_string<256> m_title;
    c_static_wchar_string<256> m_description;
    long m_temp_profile_alert_name;
    c_input_event_component * m_completed_input_event;
    long m_completed_input_event_name;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __KEYBOARD_COMPONENT_H__

