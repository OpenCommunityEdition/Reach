/* ---------- headers */

#include "omaha\interface\cui\cui_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\cui\cui_binding_scope.h"
#include "omaha\interface\cui\cui_binding_sequence.h"
#include "omaha\interface\cui\cui_component_collection.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

c_cui_component * replicate_component(
    c_cui_component const * component,
    c_cui_component * replicator,
    c_cui_component * root,
    c_cui_binding_context * parent_binding_context);

/* ---------- globals */

/* ---------- public code */

c_cui_component::c_cui_component(s_cui_component_description const * description) :
    m_description(description),
    m_name(k_string_id_invalid),
    m_screen_definition(0),
    m_component_context(0),
    m_mode(_cui_component_mode_none),
    m_initialized(false),
    m_parent(0),
    m_prev_sibling(0),
    m_next_sibling(0),
    m_binding_scope()
{
    assert_decomp(m_description, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 30);
}

c_cui_component::c_cui_component(c_cui_component const & other) :
    m_description(other.m_description),
    m_name(other.m_name),
    m_screen_definition(other.m_screen_definition),
    m_component_context(other.m_component_context),
    m_mode(other.m_mode),
    m_initialized(other.m_initialized),
    m_parent(0),
    m_prev_sibling(0),
    m_next_sibling(0),
    m_binding_scope(other.m_binding_scope)
{
}

c_cui_component::~c_cui_component()
{
}

bool c_cui_component::initialize_mode(e_cui_component_mode mode)
{
    bool success = true;
    if (mode != get_mode())
    {
        success = do_initialize_mode(mode);
        if (success)
        {
            m_mode = mode;
        }
    }
    return success;
}

c_cui_component * c_cui_component::get_first_child_of_type(long type) const
{
    c_cui_component * result = 0;
    for (c_cui_component * child = get_first_child(); child != 0; child = get_next_child(child))
    {
        if (cui_component_is_type(child, type))
        {
            result = child;
            break;
        }
    }
    return result;
}

c_cui_component * c_cui_component::get_last_child_of_type(long type) const
{
    c_cui_component * result = 0;
    for (c_cui_component * child = get_last_child(); child != 0; child = get_prev_child(child))
    {
        if (cui_component_is_type(child, type))
        {
            result = child;
            break;
        }
    }
    return result;
}

c_cui_component * c_cui_component::get_prev_child_of_type(c_cui_component const * child, long type) const
{
    assert_decomp(child, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 104);

    c_cui_component * result = 0;
    for (c_cui_component * current = get_prev_child(child); current != 0; current = get_prev_child(current))
    {
        if (cui_component_is_type(current, type))
        {
            result = current;
            break;
        }
    }
    return result;
}

c_cui_component * c_cui_component::get_next_child_of_type(c_cui_component const * child, long type) const
{
    assert_decomp(child, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 126);

    c_cui_component * result = 0;
    for (c_cui_component * current = get_next_child(child); current != 0; current = get_next_child(current))
    {
        if (cui_component_is_type(current, type))
        {
            result = current;
            break;
        }
    }
    return result;
}

bool c_cui_component::replicates_descendant(c_cui_component const * descendant) const
{
    assert_decomp(descendant, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 147);
    return do_replicates_descendant(descendant);
}

bool c_cui_component::do_initialize_mode(e_cui_component_mode mode)
{
    return true;
}

bool c_cui_component::do_add_child(c_cui_component * child)
{
    return false;
}

bool c_cui_component::do_insert_child(long index, c_cui_component * child)
{
    return false;
}

bool c_cui_component::do_remove_child(c_cui_component * child)
{
    return false;
}

long c_cui_component::do_get_child_count() const
{
    return 0;
}

c_cui_component * c_cui_component::do_get_first_child() const
{
    return 0;
}

c_cui_component * c_cui_component::do_get_last_child() const
{
    return 0;
}

bool c_cui_component::do_replicates_descendant(c_cui_component const * descendant) const
{
    return false;
}

c_cui_component * c_cui_component::do_replicate() const
{
    return cui_component_description_clone_component(this);
}

void c_cui_component::initialize_children(c_cui_update_context * update_context)
{
    for (c_cui_component * child = get_first_child(); child != 0; child = get_next_child(child))
    {
        child->initialize(update_context);
    }
}

void c_cui_component::pre_update_children(c_cui_update_context * update_context)
{
    for (c_cui_component * child = get_first_child(); child != 0; child = get_next_child(child))
    {
        child->pre_update(update_context);
    }
}

void c_cui_component::do_initialize(c_cui_update_context * update_context)
{
}

void c_cui_component::do_pre_update(c_cui_update_context * update_context)
{
}

void c_cui_component::update(c_cui_update_context * update_context)
{
    assert_decomp(update_context, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 238);

    m_binding_scope.begin_update();
    do_update(update_context);
    m_binding_scope.end_update(update_context);
}

void c_cui_component::do_update(c_cui_update_context * update_context)
{
}

c_cui_component * cui_component_get_root(c_cui_component const * component)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 255);

    c_cui_component * current = component->get_parent();
    while (current != 0 && current->get_parent() != 0)
    {
        current = current->get_parent();
    }
    return current;
}

c_cui_component * cui_component_get_ancestor_of_type(c_cui_component const * component, long type)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 271);

    c_cui_component * current = component->get_parent();
    while (current != 0)
    {
        if (cui_component_is_type(current, type))
        {
            break;
        }
        current = current->get_parent();
    }
    return current;
}

bool cui_component_is_descendant(c_cui_component const * component, c_cui_component const * ancestor)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 292);
    assert_decomp(ancestor, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 293);

    bool result = false;
    do
    {
        if (component == ancestor)
        {
            result = true;
            break;
        }
        component = component->get_parent();
    } while (component != 0);
    return result;
}

c_cui_component * cui_component_get_first_descendant_of_type(c_cui_component * component, long type)
{
    return cui_component_get_first_filtered_descendant_of_type(component, type, 0);
}

c_cui_component * cui_component_get_first_filtered_descendant_of_type(
    c_cui_component * component,
    long type,
    bool (* filter)(c_cui_component const *))
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 324);

    c_cui_component * result = 0;
    if (cui_component_is_type(component, type))
    {
        if (filter == 0 || filter(component))
        {
            result = component;
        }
    }
    else
    {
        for (c_cui_component * child = component->get_first_child(); child != 0; child = component->get_next_child(child))
        {
            result = cui_component_get_first_filtered_descendant_of_type(child, type, filter);
            if (result != 0)
            {
                break;
            }
        }
    }
    return result;
}

c_cui_component * cui_component_get_first_descendant(c_cui_component const * component, long name)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 357);

    c_cui_component * result = 0;
    for (c_cui_component * child = component->get_first_child(); child != 0; child = component->get_next_child(child))
    {
        if (child->get_name() == name)
        {
            result = child;
            break;
        }
        else
        {
            result = cui_component_get_first_descendant(child, name);
            if (result != 0)
            {
                break;
            }
        }
    }
    return result;
}

c_cui_component * cui_component_replicate(c_cui_component const * other)
{
    assert_decomp(other, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_component.cpp", 385);

    c_cui_binding_scope const * scope = other->get_binding_scope();
    c_cui_binding_context * parent_context = other->get_parent() ? cui_component_get_binding_context(other->get_parent()) : 0;
    c_cui_component * result = 0;
    if (parent_context != 0)
    {
        result = replicate_component(other, scope->get_replicator(), scope->get_root(), parent_context);
    }
    return result;
}

/* ---------- private code */

c_cui_component * replicate_component(
    c_cui_component const * component,
    c_cui_component * replicator,
    c_cui_component * root,
    c_cui_binding_context * parent_binding_context)
{
    c_cui_binding_scope const * component_scope = component->get_binding_scope();
    c_cui_binding_context const * binding_context = component_scope->get_binding_context();
    c_cui_binding_context * new_binding_context = 0;
    c_cui_component * clone_component = 0;

    if (binding_context != 0)
    {
        new_binding_context = c_cui_binding_context::create(
            binding_context->get_component_capacity(),
            binding_context->get_sequence_capacity());
        if (new_binding_context != 0)
        {
            new_binding_context->set_parent(parent_binding_context);
            c_cui_binding_context::t_components const * source_components = binding_context->get_components();
            c_cui_binding_context::t_components * new_components = new_binding_context->get_components();
            for (c_cui_component * const * it = source_components->begin(); it != source_components->end(); ++it)
            {
                c_cui_component * component_clone = cui_component_description_clone_component(*it);
                if (component_clone != 0)
                {
                    cui_vector_push_back(*new_components, component_clone);
                }
                else
                {
                    generate_event(
                        _event_error,
                        "cui:replication: error cloning context component %s",
                        string_id_get_string_const((*it)->get_name()));
                }
            }
            parent_binding_context = new_binding_context;
        }
        else
        {
            generate_event(
                _event_error,
                "cui:replication: error creating cloned binding context for components %s",
                string_id_get_string_const(component->get_name()));
        }
    }

    if ((binding_context != 0 && new_binding_context != 0) || binding_context == 0)
    {
        c_cui_binding_context::t_components * context_components = parent_binding_context->get_components();
        c_cui_component ** existing = cui_component_collection_find_by_id(
            context_components->begin(),
            context_components->end(),
            component->get_screen_definition(),
            component->get_name());
        clone_component = (existing != context_components->end()) ? *existing : cui_component_description_clone_component(component);
    }

    if (clone_component != 0)
    {
        c_cui_binding_scope * new_binding_scope = clone_component->get_binding_scope();
        new_binding_scope->set_replicator(replicator);
        if (component_scope->get_root() == component)
        {
            root = clone_component;
        }
        new_binding_scope->set_root(root);
        if (new_binding_context != 0)
        {
            new_binding_scope->set_binding_context(new_binding_context);
        }

        for (c_cui_component const * child = component->get_first_child(); child != 0; child = component->get_next_child(child))
        {
            c_cui_binding_scope const * child_binding_scope = child->get_binding_scope();
            c_cui_component * child_replicator = (child_binding_scope->get_replicator() == component) ? clone_component : replicator;
            c_cui_component * new_child = replicate_component(child, child_replicator, root, parent_binding_context);
            if (new_child != 0)
            {
                if (new_child->get_parent() != 0)
                {
                    generate_event(
                        _event_critical,
                        "cui:replication: cloned child %s already has parent (%d); can't be added to new parent %s!!",
                        string_id_get_string_const(new_child->get_name()),
                        string_id_get_string_const(new_child->get_parent()->get_name()),
                        string_id_get_string_const(clone_component->get_name()));
                }
                else if (!clone_component->add_child(new_child))
                {
                    generate_event(
                        _event_error,
                        "cui:replication: error adding cloned child %s to parent clone %s",
                        string_id_get_string_const(new_child->get_name()),
                        string_id_get_string_const(clone_component->get_name()));
                    cui_component_description_destroy_component(new_child);
                }
            }
            else
            {
                generate_event(
                    _event_error,
                    "cui:replication: recursive clone failed for child %s of component %s",
                    string_id_get_string_const(child->get_name()),
                    string_id_get_string_const(component->get_name()));
            }
        }
    }
    else
    {
        generate_event(
            _event_error,
            "cui:replication: cloned component %s not found or clone failed",
            string_id_get_string_const(component->get_name()));
    }

    if (new_binding_context != 0)
    {
        c_cui_binding_context::t_components * components = new_binding_context->get_components();
        if (clone_component != 0)
        {
            for (c_cui_component ** component_it = components->begin(); component_it != components->end(); )
            {
                c_cui_component * context_component = *component_it;
                if (context_component != clone_component && context_component->get_parent() == 0)
                {
                    cui_component_description_destroy_component(context_component);
                    component_it = components->erase(component_it);
                }
                else
                {
                    ++component_it;
                }
            }

            c_cui_binding_context::t_sequence const * src_sequence = binding_context->get_sequence();
            c_cui_binding_context::t_sequence * dst_sequence = new_binding_context->get_sequence();
            for (s_cui_property_binding const * binding = src_sequence->begin(); binding != src_sequence->end(); ++binding)
            {
                bool valid;
                {
                    s_cui_property_binding new_binding = *binding;
                    valid = true;
                    if (binding->source_component != 0)
                    {
                        new_binding.source_component = new_binding_context->find_component_by_id(
                            binding->source_component->get_screen_definition(),
                            binding->source_component->get_name());
                        if (new_binding.source_component == 0)
                        {
                            new_binding.source_component = binding->source_component;
                        }
                    }
                    new_binding.target_component = new_binding_context->find_component_by_id(
                        binding->target_component->get_screen_definition(),
                        binding->target_component->get_name());
                    valid &= (new_binding.target_component != 0);
                    if (valid)
                    {
                        if (!cui_vector_push_back(*dst_sequence, new_binding))
                        {
                            generate_event(
                                _event_error,
                                "cui:replication: error adding cloned binding to binding sequence (sc: %s, sp: %s, tc: %s, tp: %s)",
                                string_id_get_string_const(binding->definition->source_component_name),
                                string_id_get_string_const(binding->definition->source_property_name),
                                string_id_get_string_const(binding->definition->target_component_name),
                                string_id_get_string_const(binding->definition->target_property_name));
                        }
                    }
                    else
                    {
                        generate_event(
                            _event_error,
                            "cui:replication: could not clone binding (sc: %s (%s), sp: %s, tc: %s (%s), tp: %s)",
                            string_id_get_string_const(binding->definition->source_component_name),
                            new_binding.source_component ? "ok" : "null",
                            string_id_get_string_const(binding->definition->source_property_name),
                            string_id_get_string_const(binding->definition->target_component_name),
                            new_binding.target_component ? "ok" : "null",
                            string_id_get_string_const(binding->definition->target_property_name));
                    }
                }
            }
        }
        else
        {
            for (c_cui_component ** component_it = components->begin(); component_it != components->end(); ++component_it)
            {
                cui_component_description_destroy_component(*component_it);
            }
            ui_track_delete(new_binding_context);
        }
    }

    return clone_component;
}
