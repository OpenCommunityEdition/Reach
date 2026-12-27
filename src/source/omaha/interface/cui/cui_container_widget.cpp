/* ---------- headers */

#include "omaha\interface\cui\cui_container_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

static char const k_cui_container_widget_file[] =
    "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_container_widget.cpp";

enum
{
    k_cui_component_type_container_widget = 0x00100027,
    k_cui_property_clip_children = 0x000E00E9,
    k_cui_container_widget_type_flags = 0x0000001E,
    k_cui_container_widget_property_flags = 3,
};

#ifndef STRING_ID
#define STRING_ID(ns, name) k_cui_component_type_##name
#endif

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_cui_container_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_cui_widget>::get()),
    k_cui_component_type_container_widget,
    k_cui_container_widget_type_flags,
    &c_cui_container_widget::create,
    &c_cui_container_widget::clone,
    &c_cui_container_widget::destroy,
};

static s_cui_object_property_table_entry g_container_widget_properties[] =
{
    {
        {
            k_cui_property_clip_children,
            _cui_property_type_bool,
            k_cui_container_widget_property_flags,
            0,
        },
        0,
        cui_object_component_get_property<c_cui_container_widget, &c_cui_container_widget::get_clip_children>,
        cui_object_component_set_property<c_cui_container_widget, &c_cui_container_widget::set_clip_children>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_cui_container_widget>::g_instance(
    c_cui_class_property_table<c_cui_widget>::get_instance(),
    g_container_widget_properties,
    NUMBEROF(g_container_widget_properties));

/* ---------- public code */

c_cui_component * c_cui_container_widget::create(void)
{
    return new (k_cui_container_widget_file, 48, _ui_allocation_marker) c_cui_container_widget();
}

c_cui_component * c_cui_container_widget::clone(c_cui_component const * component)
{
    return new (k_cui_container_widget_file, 54, _ui_allocation_marker) c_cui_container_widget(
        *static_cast<c_cui_container_widget const *>(component));
}

void c_cui_container_widget::destroy(c_cui_component * component)
{
    ui_track_delete(component);
}

c_cui_container_widget::c_cui_container_widget(void) :
    c_cui_widget(
        c_cui_class_component_description<c_cui_container_widget>::get(),
        c_cui_class_property_table<c_cui_container_widget>::get_instance(),
        0x80),
    m_children()
{
}

c_cui_container_widget::c_cui_container_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_widget(description, property_table, 0x80),
    m_children()
{
}

c_cui_container_widget::c_cui_container_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_cui_widget(description, property_table, flags | 0x80),
    m_children()
{
}

c_cui_container_widget::c_cui_container_widget(c_cui_container_widget const & other) :
    c_cui_widget(other),
    m_children()
{
}

c_cui_container_widget::~c_cui_container_widget(void)
{
    destroy_children();
}

bool c_cui_container_widget::get_clip_children(long element_index, s_cui_property_value * value) const
{
    (void)element_index;
    cui_property_value_set_bool(value, test_flag(_cui_widget_flag_clip_children));
    return true;
}

bool c_cui_container_widget::set_clip_children(long element_index, s_cui_property_value const * value)
{
    (void)element_index;
    set_flag(_cui_widget_flag_clip_children, cui_property_value_get_bool(value));
    return true;
}

bool c_cui_container_widget::do_initialize_mode(e_cui_component_mode mode)
{
    bool initialized = c_cui_component::do_initialize_mode(mode);
    if (initialized)
    {
        for (c_cui_component * child = get_first_child(); child != 0; child = get_next_child(child))
        {
            child->initialize_mode(mode);
        }
    }
    return initialized;
}

bool c_cui_container_widget::do_add_child(c_cui_component * child)
{
    m_children.append(child);
    child->set_parent(this);
    return true;
}

bool c_cui_container_widget::do_insert_child(long index, c_cui_component * child)
{
    assert_decomp(index >= 0, k_cui_container_widget_file, 144);
    m_children.insert(index, child);
    child->set_parent(this);
    return true;
}

bool c_cui_container_widget::do_remove_child(c_cui_component * child)
{
    child->set_parent(0);
    m_children.remove(child);
    return true;
}

long c_cui_container_widget::do_get_child_count(void) const
{
    return m_children.get_size();
}

c_cui_component * c_cui_container_widget::do_get_first_child(void) const
{
    return m_children.get_head();
}

c_cui_component * c_cui_container_widget::do_get_last_child(void) const
{
    return m_children.get_tail();
}

void c_cui_container_widget::destroy_children(void)
{
    c_cui_component * child = get_first_child();
    while (child != 0)
    {
        remove_child(child);
        cui_component_description_destroy_component(child);
        child = get_first_child();
    }
}

c_cui_container_widget * cui_container_get_replicator(c_cui_component * component)
{
    struct s_cui_component_description_view
    {
        s_cui_component_description const * parent;
        long type_name;
        unsigned long type_flags;
        c_cui_component * (*create)(void);
        c_cui_component * (*clone)(c_cui_component const *);
        void (*destroy)(c_cui_component *);
    };

    assert_decomp(component, k_cui_container_widget_file, 197);

    while (true)
    {
        component = cui_component_get_ancestor_of_type(component, k_cui_component_type_container_widget);
        if (component == 0)
        {
            break;
        }
        else
        {
            s_cui_component_description_view const * component_description =
                reinterpret_cast<s_cui_component_description_view const *>(component->get_description());
            assert_decomp(component_description, k_cui_container_widget_file, 211);

            if (TEST_BIT(component_description->type_flags, _cui_component_type_flags_replicator_bit))
            {
                assert_decomp(TEST_BIT(component_description->type_flags, _cui_component_type_flags_container_bit), k_cui_container_widget_file, 215);
                assert_decomp(cui_component_is_type(component, STRING_ID(components, container_widget)), k_cui_container_widget_file, 216);
                break;
            }
        }
    }

    return static_cast<c_cui_container_widget *>(component);
}

/* ---------- private code */
