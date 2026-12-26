#ifndef __CUI_SCREEN_WIDGET_H__
#define __CUI_SCREEN_WIDGET_H__
#pragma once

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_component;

class c_cui_screen_widget :
    public c_cui_widget
{
public:
    c_cui_screen_widget(long tag_index, long resolution, long theme);
    void set_screen_name(long name);
    bool on_load_complete();
    bool evaluate_string(c_cui_component const * component, long string_id, wchar_t * buffer, unsigned int buffer_size);
    void set_controller_index_input(e_controller_index controller_index, bool value);
    void transition_in(void);

private:
    unsigned char m_screen_data[0xE8 - sizeof(c_cui_widget)];
    long m_screen_name;
    unsigned char m_screen_state[0x160 - 0xEC];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_WIDGET_H__
