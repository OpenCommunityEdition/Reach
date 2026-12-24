#ifndef __CUI_LIST_H__
#define __CUI_LIST_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<typename t_element>
class c_cui_list
{
public:
    c_cui_list(void);
    t_element *get_head(void) const;
    t_element *get_tail(void) const;
    long get_size(void) const;
    void append(t_element *element);
    void remove(t_element *element);
    bool contains(t_element const *element) const;

protected:
    t_element *m_head;
    t_element *m_tail;
    long m_size;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_LIST_H__
