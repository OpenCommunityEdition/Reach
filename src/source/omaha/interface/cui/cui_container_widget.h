#ifndef __CUI_CONTAINER_WIDGET_H__
#define __CUI_CONTAINER_WIDGET_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_list.h"
#include "omaha\interface\cui\cui_widget.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_container_widget :
    public c_cui_widget
{
public:
    static c_cui_component * create(void);
    static c_cui_component * clone(c_cui_component const * component);
    static void destroy(c_cui_component * component);

    c_cui_container_widget(void);
    virtual ~c_cui_container_widget(void);

    bool get_clip_children(long element_index, s_cui_property_value * value) const;
    bool set_clip_children(long element_index, s_cui_property_value const * value);

protected:
    c_cui_container_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_cui_container_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_cui_container_widget(c_cui_container_widget const & other);

    virtual bool do_initialize_mode(e_cui_component_mode mode);
    virtual bool do_add_child(c_cui_component * child);
    virtual bool do_insert_child(long index, c_cui_component * child);
    virtual bool do_remove_child(c_cui_component * child);
    virtual long do_get_child_count(void) const;
    virtual c_cui_component * do_get_first_child(void) const;
    virtual c_cui_component * do_get_last_child(void) const;

    void destroy_children(void);

    c_cui_list<c_cui_component> m_children;
};

/* ---------- prototypes */

c_cui_container_widget * cui_container_get_replicator(c_cui_component * component);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_CONTAINER_WIDGET_H__

