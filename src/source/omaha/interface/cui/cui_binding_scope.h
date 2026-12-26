#ifndef __CUI_BINDING_SCOPE_H__
#define __CUI_BINDING_SCOPE_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cui_binding_context;
class c_cui_component;
class c_cui_update_context;

class c_cui_binding_scope
{
public:
    c_cui_binding_scope();
    c_cui_binding_scope(c_cui_binding_scope const & other);
    ~c_cui_binding_scope();

    void begin_update();
    void end_update(c_cui_update_context * update_context);

    c_cui_component * get_replicator() const;
    void set_replicator(c_cui_component * replicator);
    c_cui_component * get_root() const;
    void set_root(c_cui_component * root);
    c_cui_binding_context * get_binding_context() const;
    void set_binding_context(c_cui_binding_context * binding_context);
    long get_component_index() const;
    void set_component_index(long component_index);

private:
    c_cui_component * m_replicator;
    c_cui_component * m_root;
    c_cui_binding_context * m_binding_context;
    long m_component_index;
};

/* ---------- prototypes */

long cui_binding_scope_compare(c_cui_binding_scope const * a, c_cui_binding_scope const * b);

bool cui_binding_scope_compare_sort(c_cui_binding_scope const * scope_a, c_cui_binding_scope const * scope_b);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_BINDING_SCOPE_H__

