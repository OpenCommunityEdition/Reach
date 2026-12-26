#ifndef __CUI_COMPONENT_H__
#define __CUI_COMPONENT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_binding_scope;
class c_cui_update_context;
struct s_cui_component_screen_definition;

class c_cui_component
{
public:
    virtual ~c_cui_component(void);

    void initialize(c_cui_update_context * update_context);
    void pre_update(c_cui_update_context * update_context);
    void update(c_cui_update_context * update_context);
    long get_name() const;
    s_cui_component_screen_definition const * get_screen_definition() const;
    c_cui_binding_scope * get_binding_scope();

protected:
    c_cui_component * m_parent;
    c_cui_component * m_prev_sibling;
    c_cui_component * m_next_sibling;
    long m_name;
    void * m_description;
    void * m_component_context;
    void * m_children;
    long m_mode;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_COMPONENT_H__
