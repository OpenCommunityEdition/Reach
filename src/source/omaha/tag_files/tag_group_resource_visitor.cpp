#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_resource_visitor.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_group_resource_visitor.h"
#include "blamlib\tag_marker.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_tag_resource_visit_redirector * get_redirector(long tag_index, s_tag_resource_visit_context const * context, c_tag_resource_visit_redirector * parent_redirector)
{
    c_tag_resource_visit_redirector * redirector = context->redirect_directory ? context->redirect_directory->lookup_redirector(tag_index) : parent_redirector;
    if (!redirector)
    {
        redirector = parent_redirector;
    }
    return redirector;
}

void tag_visit_resources_recursive(long tag_index, c_tag_marker const * previously_visited_tags, c_tag_resource_visitor * visitor, c_tag_resource_visit_itinerary * itinerary)
{
    if (itinerary->should_visit_tag(tag_index))
    {
        c_tag_marker visited_tags;
        s_tag_resource_visit_context visit_context;
        if (previously_visited_tags)
        {
            visited_tags = *previously_visited_tags;
        }
        visit_context.previously_visited_tags = previously_visited_tags;
        visit_context.visited_tags = &visited_tags;
        visit_context.visitor = visitor;
        visit_context.itinerary = itinerary;
        visit_context.redirect_directory = NULL;
        tag_visit_resources_recursive_internal(tag_index, &visit_context);
    }
}

void tag_visit_resources_recursive_internal(long tag_index, s_tag_resource_visit_context const * context)
{
    if (context->itinerary->should_visit_tag(tag_index))
    {
        c_tag_recursive_resource_visitor visitor(tag_index, context, NULL, NULL);
        visitor.visit_tag_block(tag_get_root_block(tag_index));
    }
}

c_tag_recursive_resource_visitor::c_tag_recursive_resource_visitor(long tag_index, s_tag_resource_visit_context const * context, s_tag_resource_traversal_location const * parent_location, c_tag_resource_visit_redirector * parent_redirector)
{
    m_tag_index = tag_index;
    m_context = context;
    m_visit_individual_resources = m_context->itinerary->should_visit_individual_resources(tag_index);
    m_parent_location = parent_location;
    m_redirector = get_redirector(tag_index, context, parent_redirector);
}

void c_tag_recursive_resource_visitor::initialize_tag_scanner(c_tag_field_scanner * scanner)
{
    scanner->add_scan_type(_field_block);
    scanner->add_scan_type(_field_tag_reference);
    if (m_visit_individual_resources)
    {
        scanner->add_scan_type(_field_resource);
    }
}

bool c_tag_recursive_resource_visitor::visit_field(s_tag_field const * field, c_basic_buffer<void> & data)
{
    bool success = visit_field_default(field, data);
    assert_tag_debug_untracked_jul_11_2011(130, success);
    switch (field->type)
    {
    case _field_resource:
        m_context->visitor->visit_tag_resource(m_tag_index, data.checked_cast(), get_scope_string());
        break;
    case _field_tag_reference:
        if (is_tag_reference_resource_dependency(field))
        {
            s_tag_reference * reference = data.checked_cast();
            if (reference->index != NONE && m_context->visited_tags->mark_tag(reference->index))
            {
                generate_event(_event_status, "tags:resources:register:traversal: VISITING through %s.%s:%s => %s.%s",
                    tag_get_name(m_tag_index),
                    tag_group_get_name(tag_get_group_tag(m_tag_index)),
                    get_scope_string(),
                    reference->name,
                    tag_group_get_name(reference->group_tag));
                bool should_visit = true;
                s_tag_resource_traversal_location visit_location;
                visit_location.parent = m_parent_location;
                visit_location.tag_index = m_tag_index;
                visit_location.reference = reference;
                if (m_redirector)
                {
                    c_tag_resource_visitor_recursive_visit recursive_visit(m_context);
                    long redirect_count = m_redirector->redirect_visit(&visit_location);
                    should_visit = redirect_count == 0;
                }
                if (should_visit)
                {
                    if (!m_context->previously_visited_tags || !m_context->previously_visited_tags->tag_is_marked(reference->index))
                    {
                        m_context->visitor->add_traversal_link(m_tag_index, reference->index);
                    }
                    m_context->visitor->visit_tag_resource_owner(reference->index);
                    if (reference->index != NONE && m_context->itinerary->should_visit_tag(reference->index))
                    {
                        c_tag_recursive_resource_visitor child_visitor(reference->index, m_context, &visit_location, m_redirector);
                        child_visitor.visit_tag_block(tag_get_root_block(reference->index));
                    }
                }
            }
        }
        break;
    }
    return success;
}

bool is_tag_reference_resource_dependency(s_tag_field const * field)
{
    bool is_resource_dependency = false;
    s_tag_reference_definition const * reference_definition = get_field_definition<_field_tag_reference>(field);
    if (!TEST_BIT(reference_definition->flags, _tag_reference_definition_not_a_dependency_bit) && !TEST_BIT(reference_definition->flags, _tag_reference_definition_not_a_resource_dependency_bit))
    {
        is_resource_dependency = true;
    }
    return is_resource_dependency;
}

c_tag_resource_visitor_recursive_visit::c_tag_resource_visitor_recursive_visit(s_tag_resource_visit_context const * context)
{
    m_context = context;
}

void c_tag_resource_visitor_recursive_visit::visit_tag_resource_owner(long tag_index)
{
    tag_visit_resources_recursive_internal(tag_index, m_context);
}

void c_tag_resource_visitor_recursive_visit::visit_tag_resource(long tag_index, s_tag_resource const * resource, char const * scope_string)
{
    m_context->visitor->visit_tag_resource(tag_index, resource, scope_string);
}

void tag_visit_resources_with_redirect(long tag_index, c_tag_marker const * previously_visited_tags, c_tag_resource_visitor * visitor, c_tag_resource_visit_itinerary * itinerary, c_tag_resource_redirect_directory * redirect_directory)
{
    if (itinerary->should_visit_tag(tag_index))
    {
        c_tag_marker visited_tags;
        s_tag_resource_visit_context visit_context;
        if (previously_visited_tags)
        {
            visited_tags = *previously_visited_tags;
        }
        visit_context.previously_visited_tags = previously_visited_tags;
        visit_context.visited_tags = &visited_tags;
        visit_context.visitor = visitor;
        visit_context.itinerary = itinerary;
        visit_context.redirect_directory = redirect_directory;
        tag_visit_resources_recursive_internal(tag_index, &visit_context);
    }
}

/* ---------- private code */
