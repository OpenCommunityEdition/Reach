#ifndef __CUI_UPDATE_CONTEXT_H__
#define __CUI_UPDATE_CONTEXT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_manager;
class c_cui_screen_widget;

class c_cui_update_context
{
public:
    c_cui_update_context(unsigned long current_milliseconds, c_cui_screen_manager * screen_manager, c_cui_screen_widget * root_screen);

private:
    unsigned long m_current_milliseconds;
    c_cui_screen_manager * m_screen_manager;
    c_cui_screen_widget * m_root_screen;
    c_cui_screen_widget * m_screen;
    long m_flags;
    long m_reserved;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_UPDATE_CONTEXT_H__
