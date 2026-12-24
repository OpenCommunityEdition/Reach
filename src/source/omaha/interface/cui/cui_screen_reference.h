#pragma once
#ifndef __CUI_SCREEN_REFERENCE_H__
#define __CUI_SCREEN_REFERENCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_reference
{
public:
    c_cui_screen_reference(void);
    ~c_cui_screen_reference(void);
    bool is_valid(void) const;
    void destroy(void);

private:
    void * m_vtable;
    long m_handle;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SCREEN_REFERENCE_H__
