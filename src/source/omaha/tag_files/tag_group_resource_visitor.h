#pragma once
#ifndef __TAG_GROUP_RESOURCE_VISITOR_H__
#define __TAG_GROUP_RESOURCE_VISITOR_H__

/* ---------- headers */

#include "omaha\tag_files\tag_field_visitor.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_reference;
struct s_tag_resource;
class c_tag_marker;

struct s_tag_resource_traversal_location
{
    s_tag_resource_traversal_location const * parent;
    long tag_index;
    s_tag_reference const * reference;
};

class c_tag_resource_visitor
{
public:
    c_tag_resource_visitor(void);
    virtual void add_traversal_link(long parent_tag_index, long child_tag_index);
    virtual void visit_tag_resource_owner(long tag_index) = 0;
    virtual void visit_tag_resource(long tag_index, s_tag_resource const * resource, char const * scope_string) = 0;
};

class c_tag_resource_visit_itinerary
{
public:
    c_tag_resource_visit_itinerary(void);
    virtual bool should_visit_individual_resources(long tag_index) = 0;
    virtual bool should_visit_tag(long tag_index) = 0;
};

class c_tag_resource_visit_redirector
{
public:
    virtual long redirect_visit(s_tag_resource_traversal_location const * location) = 0;
};

class c_tag_resource_redirect_directory
{
public:
    virtual c_tag_resource_visit_redirector * lookup_redirector(long tag_index) = 0;
};

struct s_tag_resource_visit_context
{
    c_tag_marker const * previously_visited_tags;
    c_tag_marker * visited_tags;
    c_tag_resource_visitor * visitor;
    c_tag_resource_visit_itinerary * itinerary;
    c_tag_resource_redirect_directory * redirect_directory;
};

class c_tag_recursive_resource_visitor :
    public c_tag_field_visitor
{
public:
    c_tag_recursive_resource_visitor(long tag_index, s_tag_resource_visit_context const * context, s_tag_resource_traversal_location const * parent_location, c_tag_resource_visit_redirector * parent_redirector);

private:
    virtual void initialize_tag_scanner(c_tag_field_scanner * scanner);
    virtual bool visit_field(s_tag_field const * field, c_basic_buffer<void> & data);

    long m_tag_index;
    s_tag_resource_visit_context const * m_context;
    bool m_visit_individual_resources;
    s_tag_resource_traversal_location const * m_parent_location;
    c_tag_resource_visit_redirector * m_redirector;
};

class c_tag_resource_visitor_recursive_visit :
    public c_tag_resource_visitor
{
public:
    c_tag_resource_visitor_recursive_visit(s_tag_resource_visit_context const * context);
    virtual void visit_tag_resource_owner(long tag_index);
    virtual void visit_tag_resource(long tag_index, s_tag_resource const * resource, char const * scope_string);

private:
    s_tag_resource_visit_context const * m_context;
};

/* ---------- prototypes */

extern c_tag_resource_visit_redirector * get_redirector(long tag_index, s_tag_resource_visit_context const * context, c_tag_resource_visit_redirector * parent_redirector);
extern void tag_visit_resources_recursive(long tag_index, c_tag_marker const * previously_visited_tags, c_tag_resource_visitor * visitor, c_tag_resource_visit_itinerary * itinerary);
extern void tag_visit_resources_recursive_internal(long tag_index, s_tag_resource_visit_context const * context);
extern bool is_tag_reference_resource_dependency(s_tag_field const * field);
extern void tag_visit_resources_with_redirect(long tag_index, c_tag_marker const * previously_visited_tags, c_tag_resource_visitor * visitor, c_tag_resource_visit_itinerary * itinerary, c_tag_resource_redirect_directory * redirect_directory);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_RESOURCE_VISITOR_H__

