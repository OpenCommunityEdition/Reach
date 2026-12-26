/* ---------- headers */

#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\user_interface.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\interface\cui\cui_screen_loader.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_binding_compiler.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\cui\cui_component_collection.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\tag_files\string_ids.h"

#include "omaha\interface\components\expression_component.h"
#include "omaha\interface\components\static_data_local_component.h"
#include "omaha\interface\components\static_data_reference_component.h"

/* ---------- constants */

static long const k_screen_component_id = 0x20050;
static unsigned long const k_component_screen_group = 'cusc';

/* ---------- globals */

static c_static_string<16> g_screen_name_override_prefix;

/* ---------- prototypes */

c_cui_screen_widget * load_screen(long tag_index, long resolution, long theme, c_cui_load_error_collection * errors, e_cui_component_mode mode);

/* ---------- public code */

c_cui_load_error::c_cui_load_error() :
    m_type(_type_none),
    m_screen_tag_index(NONE),
    m_screen_definition(NULL),
    m_component_definition(NULL),
    m_overlay_definition(NULL),
    m_property_definition(NULL),
    m_property_binding_definition(NULL)
{
}

c_cui_load_error::e_type c_cui_load_error::get_type() const
{
    return m_type;
}

void c_cui_load_error::set_type(e_type type)
{
    m_type = type;
}

long c_cui_load_error::get_screen_tag_index() const
{
    return m_screen_tag_index;
}

void c_cui_load_error::set_screen_tag_index(long screen_tag_index)
{
    m_screen_tag_index = screen_tag_index;
}

s_cui_component_screen_definition const * c_cui_load_error::get_screen_definition() const
{
    return m_screen_definition;
}

void c_cui_load_error::set_screen_definition(s_cui_component_screen_definition const * screen_definition)
{
    m_screen_definition = screen_definition;
}

s_cui_component_definition const * c_cui_load_error::get_component_definition() const
{
    return m_component_definition;
}

void c_cui_load_error::set_component_definition(s_cui_component_definition const * component_definition)
{
    m_component_definition = component_definition;
}

s_cui_overlay_definition const * c_cui_load_error::get_overlay_definition() const
{
    return m_overlay_definition;
}

void c_cui_load_error::set_overlay_definition(s_cui_overlay_definition const * overlay_definition)
{
    m_overlay_definition = overlay_definition;
}

s_cui_property_definition const * c_cui_load_error::get_property_definition() const
{
    return m_property_definition;
}

void c_cui_load_error::set_property_definition(s_cui_property_definition const * property_definition)
{
    m_property_definition = property_definition;
}

s_cui_property_binding_definition const * c_cui_load_error::get_property_binding_definition() const
{
    return m_property_binding_definition;
}

void c_cui_load_error::set_property_binding_definition(s_cui_property_binding_definition const * property_binding_definition)
{
    m_property_binding_definition = property_binding_definition;
}

c_cui_load_error_collection::c_cui_load_error_collection(c_cui_load_error * errors, unsigned int capacity) :
    m_errors(errors),
    m_capacity(capacity),
    m_count(0)
{
    if (m_capacity)
    {
        assert_decomp(m_errors, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_load.h", 130);
    }
}

unsigned int c_cui_load_error_collection::get_count() const
{
    return m_count;
}

c_cui_load_error * c_cui_load_error_collection::get(unsigned int index)
{
    assert_decomp(VALID_INDEX(index, m_count), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_load.h", 106);
    return &m_errors[index];
}

bool c_cui_load_error_collection::add(c_cui_load_error::e_type type)
{
    bool result = false;
    if (m_count < m_capacity)
    {
        m_errors[m_count].set_type(type);
        m_errors[m_count].set_screen_definition(NULL);
        m_errors[m_count].set_component_definition(NULL);
        m_errors[m_count].set_overlay_definition(NULL);
        m_errors[m_count].set_property_definition(NULL);
        m_errors[m_count].set_property_binding_definition(NULL);
        ++m_count;
        result = true;
    }
    return result;
}

bool c_cui_load_error_collection::add(c_cui_load_error::e_type type, s_cui_component_definition const * component_definition)
{
    bool result = false;
    if (m_count < m_capacity)
    {
        m_errors[m_count].set_type(type);
        m_errors[m_count].set_screen_definition(NULL);
        m_errors[m_count].set_component_definition(component_definition);
        m_errors[m_count].set_overlay_definition(NULL);
        m_errors[m_count].set_property_definition(NULL);
        m_errors[m_count].set_property_binding_definition(NULL);
        ++m_count;
        result = true;
    }
    return result;
}

bool c_cui_load_error_collection::add(c_cui_load_error::e_type type, s_cui_property_binding_definition const * property_binding_definition)
{
    bool result = false;
    if (m_count < m_capacity)
    {
        m_errors[m_count].set_type(type);
        m_errors[m_count].set_screen_definition(NULL);
        m_errors[m_count].set_component_definition(NULL);
        m_errors[m_count].set_overlay_definition(NULL);
        m_errors[m_count].set_property_definition(NULL);
        m_errors[m_count].set_property_binding_definition(property_binding_definition);
        ++m_count;
        result = true;
    }
    return result;
}

c_cui_load_error_scope::c_cui_load_error_scope(c_cui_load_error_collection * errors) :
    m_errors(errors),
    m_first(0)
{
    assert_decomp(m_errors, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 123);
    m_first = m_errors->get_count();
}

c_cui_load_error_screen_scope::c_cui_load_error_screen_scope(c_cui_load_error_collection * errors, long screen_tag_index, s_cui_component_screen_definition const * definition) :
    c_cui_load_error_scope(errors),
    m_screen_tag_index(screen_tag_index),
    m_definition(definition)
{
}

c_cui_load_error_screen_scope::~c_cui_load_error_screen_scope()
{
    for (unsigned int index = m_first; index < m_errors->get_count(); ++index)
    {
        c_cui_load_error * error = m_errors->get(index);
        if (error->get_screen_tag_index() == NONE && !error->get_screen_definition())
        {
            error->set_screen_tag_index(m_screen_tag_index);
            error->set_screen_definition(m_definition);
        }
    }
}

c_cui_load_error_component_scope::c_cui_load_error_component_scope(c_cui_load_error_collection * errors, s_cui_component_definition const * definition) :
    c_cui_load_error_scope(errors),
    m_definition(definition)
{
}

c_cui_load_error_component_scope::~c_cui_load_error_component_scope()
{
    for (unsigned int index = m_first; index < m_errors->get_count(); ++index)
    {
        c_cui_load_error * error = m_errors->get(index);
        if (!error->get_component_definition())
        {
            error->set_component_definition(m_definition);
        }
    }
}

c_cui_load_error_overlay_scope::c_cui_load_error_overlay_scope(c_cui_load_error_collection * errors, s_cui_overlay_definition const * definition) :
    c_cui_load_error_scope(errors),
    m_definition(definition)
{
}

c_cui_load_error_overlay_scope::~c_cui_load_error_overlay_scope()
{
    for (unsigned int index = m_first; index < m_errors->get_count(); ++index)
    {
        c_cui_load_error * error = m_errors->get(index);
        if (!error->get_overlay_definition())
        {
            error->set_overlay_definition(m_definition);
        }
    }
}

c_cui_load_error_property_scope::c_cui_load_error_property_scope(c_cui_load_error_collection * errors, s_cui_property_definition const * definition) :
    c_cui_load_error_scope(errors),
    m_definition(definition)
{
}

c_cui_load_error_property_scope::~c_cui_load_error_property_scope()
{
    for (unsigned int index = m_first; index < m_errors->get_count(); ++index)
    {
        c_cui_load_error * error = m_errors->get(index);
        if (!error->get_property_definition())
        {
            error->set_property_definition(m_definition);
        }
    }
}

c_cui_screen_widget * cui_load_screen_by_name(long name, long resolution, long theme)
{
    c_cui_load_error errors[64];
    c_cui_load_error_collection load_errors(errors, 64);
    c_cui_screen_widget * screen = cui_load_screen_by_name(name, resolution, theme, &load_errors, _cui_component_mode_running);
    if (load_errors.get_count())
    {
        cui_load_emit_error_events(&load_errors);
    }
    return screen;
}

c_cui_screen_widget * cui_load_screen_by_tag_index(long tag_index, long resolution, long theme)
{
    assert_decomp(tag_index != NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 533);
    c_cui_load_error errors[64];
    c_cui_load_error_collection load_errors(errors, 64);
    c_cui_screen_widget * screen = load_screen(tag_index, resolution, theme, &load_errors, _cui_component_mode_running);
    if (load_errors.get_count())
    {
        cui_load_emit_error_events(&load_errors);
    }
    return screen;
}

c_cui_screen_widget * cui_load_screen_by_tag_index(long tag_index, long resolution, long theme, c_cui_load_error_collection * out_load_errors, e_cui_component_mode mode)
{
    assert_decomp(out_load_errors, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 558);
    return load_screen(tag_index, resolution, theme, out_load_errors, mode);
}

void c_cui_component::set_screen_definition(s_cui_component_screen_definition const * screen_definition)
{
    m_screen_definition = screen_definition;
}

bool c_cui_component::remove_child(c_cui_component * child)
{
    assert_decomp(child, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 229);
    assert_decomp(child->get_parent() == this, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 230);
    return do_remove_child(child);
}

bool c_cui_component::set_property(long property_index, s_cui_property_value const * property_value)
{
    assert_decomp(property_index >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 369);
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/cui_component.h", 370);
    return do_set_property(property_index, 0, property_value);
}

void c_cui_screen_widget::set_screen_name(long name)
{
    m_screen_name = name;
}

void cui_load_set_screen_name_override_prefix(char const * prefix)
{
    if (prefix)
    {
        g_screen_name_override_prefix.set(prefix);
        if (g_screen_name_override_prefix.length())
        {
            g_screen_name_override_prefix.append("_");
        }
    }
    else
    {
        g_screen_name_override_prefix.clear();
    }
}

long get_screen_name_override(long name)
{
    char const * string = string_id_get_string_const(name);
    if (string)
    {
        c_static_string<128> override_name(g_screen_name_override_prefix.get_string());
        override_name.append(string);
        name = string_id_retrieve(override_name.get_string());
    }
    return name;
}

s_cui_component_screen_definition const * cui_load_find_screen_definition(s_tag_block const * screen_references_block, long name, long * out_tag_index)
{
    assert_decomp(screen_references_block, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 431);
    s_cui_component_screen_definition const * result = NULL;
    for (long index = 0; index < screen_references_block->count; ++index)
    {
        s_cui_screen_reference_definition const * reference = static_cast<s_cui_screen_reference_definition const *>(tag_block_get_element_with_size(screen_references_block, index, sizeof(s_cui_screen_reference_definition)));
        if (reference->screen.index != NONE && reference->name == name)
        {
            result = static_cast<s_cui_component_screen_definition const *>(tag_get(k_component_screen_group, reference->screen.index));
            if (out_tag_index)
            {
                *out_tag_index = reference->screen.index;
            }
            break;
        }
    }
    return result;
}

c_cui_screen_widget * cui_load_screen_by_name(long name, long resolution, long theme, c_cui_load_error_collection * out_load_errors, e_cui_component_mode mode)
{
    assert_decomp(out_load_errors, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 489);
    s_user_interface_tag_globals const * globals = user_interface_tag_globals_try_and_get();
    c_cui_screen_widget * screen = NULL;
    if (globals)
    {
        long tag_index = NONE;
        long override_name = get_screen_name_override(name);
        cui_load_find_screen_definition(&globals->unused_blocks[4], override_name, &tag_index);
        if (tag_index == NONE)
        {
            cui_load_find_screen_definition(&globals->unused_blocks[4], name, &tag_index);
        }
        if (tag_index != NONE)
        {
            screen = load_screen(tag_index, resolution, theme, out_load_errors, mode);
            if (screen)
            {
                screen->set_screen_name(name);
            }
        }
    }
    return screen;
}

c_cui_screen_loader::c_cui_screen_loader(c_cui_load_error_collection * load_errors, long resolution, long theme) :
    m_load_errors(load_errors),
    m_resolution(resolution),
    m_theme(theme)
{
    assert_decomp(m_load_errors, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 573);
}

c_cui_screen_widget * c_cui_screen_loader::load(long screen_tag_index)
{
    assert_decomp(screen_tag_index != NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 579);
    s_cui_component_screen_definition const * screen_definition = static_cast<s_cui_component_screen_definition const *>(tag_get(k_component_screen_group, screen_tag_index));
    m_screen = NULL;
    if (screen_definition)
    {
        m_screen = new ("C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 588, _ui_allocation_marker) c_cui_screen_widget(screen_tag_index, m_resolution, m_theme);
        if (m_screen)
        {
            m_screen->set_screen_definition(screen_definition);
            load(screen_tag_index, screen_definition);
            load_component_properties(screen_definition, k_screen_component_id, m_screen, m_components.begin());
            build_binding_scopes(m_screen, NULL, m_screen);
            c_cui_binding_compiler compiler(&m_components, &m_bindings);
            compiler.compile(NULL, NULL);
            build_binding_scope_contexts();
            initialize_binding_scope_contexts(m_screen, NULL);
        }
    }
    return m_screen;
}

c_cui_screen_widget * load_screen(long tag_index, long resolution, long theme, c_cui_load_error_collection * errors, e_cui_component_mode mode)
{
    c_cui_screen_loader loader(errors, resolution, theme);
    generate_event(_event_message, "cui:load: loading screen \"%s\" (r: %s, t: %s)", tag_get_name(tag_index), string_id_get_string_const(resolution), string_id_get_string_const(theme));
    user_interface_memory_set_aggressive(false);
    c_cui_screen_widget * screen = loader.load(tag_index);
    if (screen)
    {
        screen->on_load_complete();
        if (!screen->initialize_mode(mode))
        {
            generate_event(_event_error, "cui:load: screen \"%s\" failed mode initialization", tag_get_name(tag_index));
        }
    }
    user_interface_memory_set_aggressive(true);
    return screen;
}

void c_cui_screen_loader::build_binding_scopes(c_cui_component * component, c_cui_component * replicator, c_cui_component * root)
{
    c_cui_binding_scope * scope = component->get_binding_scope();
    scope->set_replicator(replicator);
    scope->set_root(root);
    for (c_cui_component * child = component->get_first_child(); child; child = component->get_next_child(child))
    {
        c_cui_component * child_replicator = replicator;
        c_cui_component * child_root = root;
        if (component->replicates_descendant(child))
        {
            child_replicator = component;
            child_root = child;
        }
        build_binding_scopes(child, child_replicator, child_root);
    }
}

void c_cui_screen_loader::build_binding_scope_contexts()
{
    cui_component_collection_sort_by_binding_scope(m_components.begin(), m_components.end());
    cui_binding_sequence_sort_by_scope(m_bindings.begin(), m_bindings.end());
    c_cui_component ** component = m_components.begin();
    c_cui_component ** last_component = m_components.end();
    s_cui_property_binding * binding = m_bindings.begin();
    s_cui_property_binding * binding_end = m_bindings.end();
    for (s_cui_property_binding * first_binding; component != last_component; )
    {
        c_cui_component ** component_begin = component;
        first_binding = binding;
        c_cui_binding_scope * component_scope = (*component)->get_binding_scope();
        do
        {
            ++component;
        }
        while (component != last_component && cui_binding_scope_compare((*component)->get_binding_scope(), component_scope) == 0);
        while (binding != binding_end && cui_binding_scope_compare(binding->target_component->get_binding_scope(), component_scope) == 0)
        {
            ++binding;
        }
        c_cui_binding_context * local_context = c_cui_binding_context::create(component - component_begin, binding - first_binding);
        if (local_context)
        {
            c_cui_binding_context::t_components * components = local_context->get_components();
            c_cui_binding_context::t_sequence * sequence = local_context->get_sequence();
            components->assign(component_begin, component);
            sequence->assign(first_binding, binding);
            component_scope->get_root()->get_binding_scope()->set_binding_context(local_context);
        }
    }
}

void c_cui_screen_loader::initialize_binding_scope_contexts(c_cui_component * component, c_cui_binding_context * parent)
{
    c_cui_binding_context * context = component->get_binding_scope()->get_binding_context();
    if (context)
    {
        context->set_parent(parent);
        context->initialize();
        parent = context;
    }
    for (c_cui_component * child = component->get_first_child(); child; child = component->get_next_child(child))
    {
        initialize_binding_scope_contexts(child, parent);
    }
}

void c_cui_screen_loader::load_templates(s_cui_component_screen_definition const * screen_definition)
{
    for (long index = 0; index < screen_definition->templates.count; ++index)
    {
        s_tag_reference const * template_tag = static_cast<s_tag_reference const *>(tag_block_get_element_with_size(&screen_definition->templates, index, sizeof(s_tag_reference)));
        long screen_tag_index = template_tag->index;
        if (screen_tag_index != NONE)
        {
            s_cui_component_screen_definition const * template_definition = static_cast<s_cui_component_screen_definition const *>(tag_get(k_component_screen_group, screen_tag_index));
            if (template_definition)
            {
                c_cui_component ** first = m_components.end();
                load(screen_tag_index, template_definition);
                for (long component_index = 0; component_index < screen_definition->components.count; ++component_index)
                {
                    s_cui_component_definition const * definition = static_cast<s_cui_component_definition const *>(tag_block_get_element_with_size(&screen_definition->components, component_index, sizeof(s_cui_component_definition)));
                    if (definition->template_index == index)
                    {
                        c_cui_component ** found = cui_component_collection_find_by_id(first, m_components.end(), template_definition, definition->type);
                        if (found != m_components.end())
                        {
                            c_cui_component * component = *found;
                            for (c_cui_component ** position = found; position > first; --position)
                            {
                                *position = position[-1];
                            }
                            *first = component;
                            ++first;
                            component->set_screen_definition(screen_definition);
                            component->set_name(definition->name);
                        }
                    }
                }
            }
        }
    }
}

void c_cui_screen_loader::create_components(s_cui_component_screen_definition const * screen_definition)
{
    for (long index = 0; index < screen_definition->components.count; ++index)
    {
        s_cui_component_definition const * definition = static_cast<s_cui_component_definition const *>(tag_block_get_element_with_size(&screen_definition->components, index, sizeof(s_cui_component_definition)));
        if (definition->template_index == NONE)
        {
            if (!m_components.full())
            {
                c_cui_component * component = cui_component_description_create_component(definition->type);
                if (component)
                {
                    component->set_screen_definition(screen_definition);
                    component->set_name(definition->name);
                    m_components.push_back(component);
                }
                else
                {
                    m_load_errors->add(c_cui_load_error::_type_create_component_failed, definition);
                }
            }
            else
            {
                m_load_errors->add(c_cui_load_error::_type_component_collection_full, definition);
                break;
            }
        }
    }
}

void c_cui_screen_loader::parent_components(s_cui_component_screen_definition const * screen_definition, c_cui_component ** first)
{
    c_cui_component ** last = m_components.end();
    for (long index = 0; index < screen_definition->components.count; ++index)
    {
        s_cui_component_definition const * component_definition = static_cast<s_cui_component_definition const *>(tag_block_get_element_with_size(&screen_definition->components, index, sizeof(s_cui_component_definition)));
        c_cui_component ** child = cui_component_collection_find_by_id(first, last, screen_definition, component_definition->name);
        c_cui_component * parent_component = NULL;
        if (component_definition->parent == 0)
        {
            parent_component = m_screen;
        }
        else
        {
            c_cui_component ** found = cui_component_collection_find_by_id(first, last, screen_definition, component_definition->parent);
            if (found != last)
            {
                parent_component = *found;
            }
        }
        if (child == last)
        {
            m_load_errors->add(c_cui_load_error::_type_child_missing, component_definition);
        }
        if (!parent_component)
        {
            m_load_errors->add(c_cui_load_error::_type_parent_missing, component_definition);
            parent_component = m_screen;
        }
        if (child != last)
        {
            c_cui_component * old_parent = (*child)->get_parent();
            if (old_parent && old_parent != parent_component)
            {
                old_parent->remove_child(*child);
                old_parent = NULL;
            }
            if (!old_parent)
            {
                bool added = parent_component->add_child(*child);
                assert_decomp(added && "add_child failure has just caused a leak (i.e. add_child should not fail!)", "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 774);
            }
        }
    }
}

void c_cui_screen_loader::build_bindings(s_cui_component_screen_definition const * screen_definition, c_cui_component ** first, s_cui_property_binding * first_binding)
{
    c_cui_component ** last = m_components.end();
    s_cui_property_binding * last_binding = m_bindings.end();
    for (long index = 0; index < screen_definition->bindings.count; ++index)
    {
        s_cui_property_binding_definition const * binding_definition = static_cast<s_cui_property_binding_definition const *>(tag_block_get_element_with_size(&screen_definition->bindings, index, sizeof(s_cui_property_binding_definition)));
        c_cui_component * source_component = NULL;
        bool success = true;
        if (!binding_definition->definition_flags.test(_cui_property_binding_definition_source_is_in_external_screen))
        {
            if (binding_definition->source_component_name == k_screen_component_id)
            {
                source_component = m_screen;
            }
            else
            {
                c_cui_component ** found = cui_component_collection_find_by_id(first, last, screen_definition, binding_definition->source_component_name);
                if (found != last)
                {
                    source_component = *found;
                }
                else
                {
                    m_load_errors->add(c_cui_load_error::_type_binding_source_component_missing, binding_definition);
                    success = false;
                }
            }
        }
        if (success)
        {
            s_cui_property_binding * binding = cui_binding_sequence_find_by_target(first_binding, last_binding, screen_definition, binding_definition->target_component_name, binding_definition->target_property_name, NULL);
            if (binding != last_binding)
            {
                binding->definition = binding_definition;
                binding->source_component = source_component;
            }
            else
            {
                c_cui_component ** target = cui_component_collection_find_by_id(first, last, screen_definition, binding_definition->target_component_name);
                if (target != last)
                {
                    s_cui_property_binding new_binding;
                    new_binding.definition = binding_definition;
                    new_binding.source_component = source_component;
                    new_binding.source_property_index = NONE;
                    new_binding.screen_definition = screen_definition;
                    new_binding.target_component = *target;
                    new_binding.target_property_index = NONE;
                    new_binding.update_sequence = NONE;
                    new_binding.binding_flags.clear();
                    new_binding.reserved = NONE;
                    if (!cui_static_vector_push_back(m_bindings, new_binding))
                    {
                        m_load_errors->add(c_cui_load_error::_type_binding_sequence_full, binding_definition);
                    }
                }
                else
                {
                    m_load_errors->add(c_cui_load_error::_type_binding_target_component_missing, binding_definition);
                }
            }
        }
    }
}

void cui_property_value_set_bool(s_cui_property_value * property_value, bool value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_bool_property.h", 57);
    property_value->type = _cui_property_type_bool;
    property_value->bool_value = value;
}

void cui_property_value_set_long(s_cui_property_value * property_value, long value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_long_property.h", 367);
    property_value->type = _cui_property_type_long;
    property_value->long_value = value;
}

void cui_property_value_set_real(s_cui_property_value * property_value, float value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_real_property.h", 58);
    property_value->type = _cui_property_type_real;
    property_value->real_value = value;
}

void cui_property_value_set_string_id(s_cui_property_value * property_value, long value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_string_id_property.h", 137);
    property_value->type = _cui_property_type_string_id;
    property_value->string_id_value = value;
}

void cui_property_value_set_tag_reference(s_cui_property_value * property_value, s_tag_reference const * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_tag_reference_property.h", 144);
    assert_decomp(value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_tag_reference_property.h", 145);
    property_value->type = _cui_property_type_tag_reference;
    tag_reference_initialize(&property_value->tag_reference_value);
    tag_reference_copy(value, &property_value->tag_reference_value);
}

void cui_property_value_set_argb_color(s_cui_property_value * property_value, argb_color const * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_argb_color_property.h", 63);
    property_value->type = _cui_property_type_argb_color;
    property_value->argb_color_value = *value;
}

void c_cui_screen_loader::load_component_long_and_bool_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property)
{
    for (long index = 0; index < block->count; ++index)
    {
        typedef s_cui_typed_property_definition<long> t_definition;
        t_definition const * property_definition = static_cast<t_definition const *>(tag_block_get_element_with_size(block, index, sizeof(t_definition)));
        c_cui_load_error_property_scope property_scope(m_load_errors, property_definition);
        long property_index = component->get_property_index(property_definition->name);
        if (property_index == NONE)
        {
            generate_event(_event_message, "cui:load: property %s not found", string_id_get(property_definition->name));
        }
        else if (property_index >= first_property && property_index <= last_property)
        {
            s_cui_load_property_description description;
            if (component->get_property_description(property_index, &description))
            {
                bool can_set = false;
                s_cui_property_value property_value;
                switch (description.type)
                {
                case _cui_property_type_bool:
                    cui_property_value_set_bool(&property_value, property_definition->value != 0);
                    can_set = true;
                    break;
                case _cui_property_type_long:
                    cui_property_value_set_long(&property_value, property_definition->value);
                    can_set = true;
                    break;
                default:
                    m_load_errors->add(c_cui_load_error::_type_property_types_incompatible);
                    can_set = false;
                }
                if (can_set && !component->set_property(property_index, &property_value))
                {
                    m_load_errors->add(c_cui_load_error::_type_set_property_failed);
                }
            }
            else
            {
                m_load_errors->add(c_cui_load_error::_type_get_property_description_failed);
            }
        }
    }
}

void c_cui_screen_loader::load_component_real_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property)
{
    for (long index = 0; index < block->count; ++index)
    {
        typedef s_cui_typed_property_definition<float> t_definition;
        t_definition const * property_definition = static_cast<t_definition const *>(tag_block_get_element_with_size(block, index, sizeof(t_definition)));
        c_cui_load_error_property_scope property_scope(m_load_errors, property_definition);
        long property_index = component->get_property_index(property_definition->name);
        if (property_index == NONE)
        {
            generate_event(_event_message, "cui:load: property %s not found", string_id_get(property_definition->name));
        }
        else if (property_index >= first_property && property_index <= last_property)
        {
            s_cui_load_property_description description;
            if (component->get_property_description(property_index, &description))
            {
                if (description.type == _cui_property_type_real)
                {
                    s_cui_property_value value;
                    cui_property_value_set_real(&value, property_definition->value);
                    if (!component->set_property(property_index, &value))
                    {
                        m_load_errors->add(c_cui_load_error::_type_set_property_failed);
                    }
                }
                else
                {
                    m_load_errors->add(c_cui_load_error::_type_property_types_incompatible);
                }
            }
            else
            {
                m_load_errors->add(c_cui_load_error::_type_get_property_description_failed);
            }
        }
    }
}

void c_cui_screen_loader::load_component_string_id_and_component_ptr_properties(s_cui_component_screen_definition const * screen_definition, s_tag_block const * block, c_cui_component * component, c_cui_component ** first, long first_property, long last_property)
{
    for (long index = 0; index < block->count; ++index)
    {
        typedef s_cui_typed_property_definition<long> t_definition;
        t_definition const * property_definition = static_cast<t_definition const *>(tag_block_get_element_with_size(block, index, sizeof(t_definition)));
        c_cui_load_error_property_scope property_scope(m_load_errors, property_definition);
        long property_index = component->get_property_index(property_definition->name);
        if (property_index == NONE)
        {
            generate_event(_event_message, "cui:load: property %s not found", string_id_get(property_definition->name));
        }
        else if (property_index >= first_property && property_index <= last_property)
        {
            s_cui_load_property_description description;
            if (component->get_property_description(property_index, &description))
            {
                bool can_set = false;
                s_cui_property_value property_value;
                switch (description.type)
                {
                case _cui_property_type_string_id:
                    cui_property_value_set_string_id(&property_value, property_definition->value);
                    can_set = true;
                    break;
                case _cui_property_type_component_ptr:
                    property_value.type = _cui_property_type_component_ptr;
                    if (property_definition->value != -1 && property_definition->value != 0)
                    {
                        if (property_definition->value == k_screen_component_id)
                        {
                            property_value.component_ptr_value = m_screen;
                        }
                        else
                        {
                            c_cui_component ** last = m_components.end();
                            c_cui_component ** found = cui_component_collection_find_by_id(first, last, screen_definition, property_definition->value);
                            property_value.component_ptr_value = found != last ? *found : NULL;
                        }
                        if (!property_value.component_ptr_value)
                        {
                            m_load_errors->add(c_cui_load_error::_type_component_missing);
                        }
                    }
                    else
                    {
                        property_value.component_ptr_value = NULL;
                    }
                    can_set = true;
                    break;
                default:
                    m_load_errors->add(c_cui_load_error::_type_property_types_incompatible);
                    can_set = false;
                }
                if (can_set && !component->set_property(property_index, &property_value))
                {
                    m_load_errors->add(c_cui_load_error::_type_set_property_failed);
                }
            }
            else
            {
                m_load_errors->add(c_cui_load_error::_type_get_property_description_failed);
            }
        }
    }
}

void c_cui_screen_loader::load_component_tag_reference_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property)
{
    for (long index = 0; index < block->count; ++index)
    {
        typedef s_cui_typed_property_definition<s_tag_reference> t_definition;
        t_definition const * property_definition = static_cast<t_definition const *>(tag_block_get_element_with_size(block, index, sizeof(t_definition)));
        c_cui_load_error_property_scope property_scope(m_load_errors, property_definition);
        long property_index = component->get_property_index(property_definition->name);
        if (property_index == NONE)
        {
            generate_event(_event_message, "cui:load: property %s not found", string_id_get(property_definition->name));
        }
        else if (property_index >= first_property && property_index <= last_property)
        {
            s_cui_load_property_description description;
            if (component->get_property_description(property_index, &description))
            {
                if (description.type == _cui_property_type_tag_reference)
                {
                    s_cui_property_value property_value;
                    cui_property_value_set_tag_reference(&property_value, &property_definition->value);
                    if (!component->set_property(property_index, &property_value))
                    {
                        m_load_errors->add(c_cui_load_error::_type_set_property_failed);
                    }
                }
                else
                {
                    m_load_errors->add(c_cui_load_error::_type_property_types_incompatible);
                }
            }
            else
            {
                m_load_errors->add(c_cui_load_error::_type_get_property_description_failed);
            }
        }
    }
}

void c_cui_screen_loader::load_component_argb_color_properties(s_tag_block const * block, c_cui_component * component, long first_property, long last_property)
{
    for (long index = 0; index < block->count; ++index)
    {
        typedef s_cui_typed_property_definition<argb_color> t_definition;
        t_definition const * property_definition = static_cast<t_definition const *>(tag_block_get_element_with_size(block, index, sizeof(t_definition)));
        c_cui_load_error_property_scope property_scope(m_load_errors, property_definition);
        long property_index = component->get_property_index(property_definition->name);
        if (property_index == NONE)
        {
            generate_event(_event_message, "cui:load: property %s not found", string_id_get(property_definition->name));
        }
        else if (property_index >= first_property && property_index <= last_property)
        {
            s_cui_load_property_description description;
            if (component->get_property_description(property_index, &description))
            {
                if (description.type == _cui_property_type_argb_color)
                {
                    s_cui_property_value property_value;
                    cui_property_value_set_argb_color(&property_value, &property_definition->value);
                    if (!component->set_property(property_index, &property_value))
                    {
                        m_load_errors->add(c_cui_load_error::_type_set_property_failed);
                    }
                }
                else
                {
                    m_load_errors->add(c_cui_load_error::_type_property_types_incompatible);
                }
            }
            else
            {
                m_load_errors->add(c_cui_load_error::_type_get_property_description_failed);
            }
        }
    }
}

void c_cui_screen_loader::load_component_overlay_properties(s_cui_component_screen_definition const * screen_definition, s_cui_properties_definition const * properties, c_cui_component * component, c_cui_component ** first)
{
    long count = component->get_property_count();
    long first_property = 0;
    while (first_property < count)
    {
        load_component_long_and_bool_properties(&properties->long_properties, component, first_property, count - 1);
        load_component_real_properties(&properties->real_properties, component, first_property, count - 1);
        load_component_string_id_and_component_ptr_properties(screen_definition, &properties->string_id_properties, component, first, first_property, count - 1);
        load_component_tag_reference_properties(&properties->tag_reference_properties, component, first_property, count - 1);
        load_component_argb_color_properties(&properties->argb_color_properties, component, first_property, count - 1);
        first_property = count;
        count = component->get_property_count();
    }
}

void c_cui_screen_loader::load_component_overlay_properties(s_cui_component_screen_definition const * screen_definition, long resolution, long theme, long name, c_cui_component * component, c_cui_component ** first)
{
    s_cui_overlay_definition const * overlay = cui_definitions_find_overlay(&screen_definition->overlays, resolution, theme);
    if (overlay)
    {
        s_cui_component_properties_definition const * definition = cui_definitions_find_component_properties(&overlay->component_properties, name);
        if (definition)
        {
            c_cui_load_error_overlay_scope scope(m_load_errors, overlay);
            load_component_overlay_properties(screen_definition, &definition->properties, component, first);
        }
    }
}

void c_cui_screen_loader::load_component_properties(s_cui_component_screen_definition const * screen_definition, long name, c_cui_component * component, c_cui_component ** first)
{
    load_component_overlay_properties(screen_definition, k_cui_default_resolution, k_cui_default_theme, name, component, first);
    if (m_resolution != k_cui_default_resolution || m_theme != k_cui_default_theme)
    {
        load_component_overlay_properties(screen_definition, m_resolution, m_theme, name, component, first);
    }
}

void get_load_error_details_string(c_cui_load_error * error, c_static_string<256> * details)
{
    bool has_details = false;
    long screen_tag_index = error->get_screen_tag_index();
    s_cui_component_definition const * component_info = error->get_component_definition();
    s_cui_overlay_definition const * overlay = error->get_overlay_definition();
    s_cui_property_definition const * property_definition = error->get_property_definition();
    s_cui_property_binding_definition const * property_binding_definition = error->get_property_binding_definition();
    if (screen_tag_index != NONE)
    {
        details->append_print("\"%s\"", tag_get_name(screen_tag_index));
        has_details = true;
    }
    if (component_info)
    {
        if (has_details)
        {
            details->append(", ");
        }
        details->append_print("c: %s (%s)", string_id_get_string_const(component_info->name), string_id_get_string_const(component_info->type));
        has_details = true;
    }
    if (overlay)
    {
        if (has_details)
        {
            details->append(", ");
        }
        details->append_print("o: %s:%s", string_id_get_string_const(overlay->resolution), string_id_get_string_const(overlay->theme));
        has_details = true;
    }
    if (property_definition)
    {
        if (has_details)
        {
            details->append(", ");
        }
        details->append_print("p: %s", string_id_get_string_const(property_definition->name));
        has_details = true;
    }
    if (property_binding_definition)
    {
        if (has_details)
        {
            details->append(", ");
        }
        details->append_print("b: %s.%s -> %s.%s",
            string_id_get_string_const(property_binding_definition->source_component_name),
            string_id_get_string_const(property_binding_definition->source_property_name),
            string_id_get_string_const(property_binding_definition->target_component_name),
            string_id_get_string_const(property_binding_definition->target_property_name));
    }
}

void cui_load_emit_error_events(c_cui_load_error_collection * errors)
{
    assert_decomp(errors, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 303);
    static char const * error_messages[c_cui_load_error::k_type_count] =
    {
        "component collection full",
        "create component failed",
        "child missing",
        "parent missing",
        "property types incompatible",
        "get property description failed",
        "set property failed",
        "component missing",
        "binding source component missing",
        "binding target component missing",
        "binding sequence full"
    };
    for (unsigned int index = 0; index < errors->get_count(); ++index)
    {
        c_cui_load_error * error = errors->get(index);
        c_cui_load_error::e_type type = error->get_type();
        char const * error_message = VALID_INDEX(type, c_cui_load_error::k_type_count) ? error_messages[type] : "unknown";
        c_static_string<256> details_text;
        get_load_error_details_string(error, &details_text);
        generate_event(_event_error, "cui:load: %s [%s]", error_message, details_text.get_string());
    }
}

s_cui_static_data const * c_static_data_base_component::get_static_data_table() const
{
    return m_table;
}

c_cui_string_id c_static_data_base_component::get_static_data_table_name() const
{
    return m_table_name;
}

s_tag_reference const * c_static_data_reference_component::get_static_data_reference() const
{
    return &m_reference;
}

s_cui_expression_definition const * c_expression_component::get_expression_definition() const
{
    return m_expression_definition;
}

void c_expression_component::set_expression_definition(s_cui_expression_definition const * definition)
{
    m_expression_definition = definition;
}

c_cui_string_id c_expression_component::get_expression_name() const
{
    return m_expression_name;
}

void set_static_data_local_table(s_cui_component_screen_definition const * screen_definition, c_static_data_local_component * component)
{
    s_tag_block const * block = &screen_definition->static_data;
    component->set_static_data_table(NULL);
    for (long index = 0; index < block->count; ++index)
    {
        s_cui_static_data_definition const * definition = static_cast<s_cui_static_data_definition const *>(tag_block_get_element_with_size(block, index, sizeof(s_cui_static_data_definition)));
        if (definition->name == component->get_static_data_table_name())
        {
            component->set_static_data_table(&definition->table);
            break;
        }
    }
}

void set_static_data_reference_table(c_static_data_reference_component * component)
{
    long tag_index = component->get_static_data_reference()->index;
    component->set_static_data_table(NULL);
    if (tag_index != NONE)
    {
        s_cui_static_data const * table = static_cast<s_cui_static_data const *>(tag_get('cust', tag_index));
        if (table)
        {
            component->set_static_data_table(table);
        }
    }
}

void set_expression_definition(s_cui_component_screen_definition const * screen_definition, c_expression_component * component)
{
    s_tag_block const * block = &screen_definition->expressions;
    component->set_expression_definition(NULL);
    for (long index = 0; index < block->count; ++index)
    {
        s_cui_expression_definition const * definition = static_cast<s_cui_expression_definition const *>(tag_block_get_element_with_size(block, index, sizeof(s_cui_expression_definition)));
        if (definition->name == component->get_expression_name())
        {
            component->set_expression_definition(definition);
            break;
        }
    }
}

void cui_load_set_static_data_local_table(s_cui_component_screen_definition const * screen_definition, c_cui_component * component)
{
    assert_decomp(screen_definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 340);
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 341);
    c_static_data_local_component * target = cui_dynamic_cast<c_static_data_local_component *>(component);
    if (target)
    {
        set_static_data_local_table(screen_definition, target);
    }
}

void cui_load_set_static_data_reference_table(c_cui_component * component)
{
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 354);
    c_static_data_reference_component * target = cui_dynamic_cast<c_static_data_reference_component *>(component);
    if (target)
    {
        set_static_data_reference_table(target);
    }
}

void cui_load_set_expression_definition(s_cui_component_screen_definition const * screen_definition, c_cui_component * component)
{
    assert_decomp(screen_definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 370);
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 371);
    c_expression_component * target = cui_dynamic_cast<c_expression_component *>(component);
    if (target)
    {
        set_expression_definition(screen_definition, target);
    }
}

void cui_load_update_static_data_local_table(s_cui_component_screen_definition const * screen_definition, c_cui_component * component)
{
    assert_decomp(screen_definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 385);
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 386);
    c_static_data_local_component * target = cui_dynamic_cast<c_static_data_local_component *>(component);
    if (target && !target->get_static_data_table())
    {
        set_static_data_local_table(screen_definition, target);
    }
}

void cui_load_update_static_data_reference_table(c_cui_component * component)
{
    c_static_data_reference_component * target = cui_dynamic_cast<c_static_data_reference_component *>(component);
    if (target && !target->get_static_data_table())
    {
        set_static_data_reference_table(target);
    }
}

void cui_load_update_expression_definition(s_cui_component_screen_definition const * screen_definition, c_cui_component * component)
{
    assert_decomp(screen_definition, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 414);
    assert_decomp(component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_load.cpp", 415);
    c_expression_component * target = cui_dynamic_cast<c_expression_component *>(component);
    if (target && !target->get_expression_definition())
    {
        set_expression_definition(screen_definition, target);
    }
}

void c_cui_screen_loader::load(long tag_index, s_cui_component_screen_definition const * screen_definition)
{
    c_cui_load_error_screen_scope scope(m_load_errors, tag_index, screen_definition);
    c_cui_component ** first = m_components.end();
    s_cui_property_binding * first_binding = m_bindings.end();
    load_templates(screen_definition);
    create_components(screen_definition);
    cui_component_collection_sort_by_id(first, m_components.end());
    parent_components(screen_definition, first);
    for (long index = 0; index < screen_definition->components.count; ++index)
    {
        s_cui_component_definition const * definition = static_cast<s_cui_component_definition const *>(tag_block_get_element_with_size(&screen_definition->components, index, sizeof(s_cui_component_definition)));
        c_cui_component ** found = cui_component_collection_find_by_id(first, m_components.end(), screen_definition, definition->name);
        if (found != m_components.end())
        {
            c_cui_load_error_component_scope component_scope(m_load_errors, definition);
            load_component_properties(screen_definition, definition->name, *found, first);
        }
    }
    for (c_cui_component ** it = first; it != m_components.end(); ++it)
    {
        c_cui_component * component = *it;
        cui_load_set_static_data_reference_table(component);
        cui_load_update_static_data_local_table(screen_definition, component);
        cui_load_update_expression_definition(screen_definition, component);
    }
    cui_binding_sequence_sort_by_target(first_binding, m_bindings.end());
    build_bindings(screen_definition, first, first_binding);
}
