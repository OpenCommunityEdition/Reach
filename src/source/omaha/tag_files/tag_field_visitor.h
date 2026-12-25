#pragma once
#ifndef __TAG_FIELD_VISITOR_H__
#define __TAG_FIELD_VISITOR_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block;
struct s_tag_field;
struct s_tag_interop;
struct s_tag_resource;
struct s_tag_struct_definition;
class c_tag_field_scanner;

class c_tag_field_visitor
{
public:
    c_tag_field_visitor(void);
    bool visit_tag_block(s_tag_block * block);

protected:
    virtual void initialize_tag_scanner(c_tag_field_scanner * scanner) = 0;
    virtual bool visit_field(s_tag_field const * field, c_basic_buffer<void> & data);
    virtual bool visit_struct_head(s_tag_struct_definition const * struct_definition, c_basic_buffer<void> & data);
    virtual bool visit_struct_tail(s_tag_struct_definition const * struct_definition, c_basic_buffer<void> & data);
    virtual bool visit_block_element_head(s_tag_block const * block, long element_index);
    virtual bool visit_block_element_tail(s_tag_block const * block, long element_index);
    virtual bool visit_tag_resource_recursive(s_tag_resource * resource);
    virtual bool visit_tag_interop_recursive(s_tag_interop * interop);
    bool visit_field_default(s_tag_field const * field, c_basic_buffer<void> & data);
    char const * get_scope_string(void);
    __int64 get_field_locator(void);

private:
    __int64 m_location_storage[364];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_FIELD_VISITOR_H__

