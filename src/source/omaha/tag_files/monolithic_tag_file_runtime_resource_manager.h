#pragma once
#ifndef __MONOLITHIC_TAG_FILE_RUNTIME_RESOURCE_MANAGER_H__
#define __MONOLITHIC_TAG_FILE_RUNTIME_RESOURCE_MANAGER_H__

/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\tag_files\tag_resource_runtime.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_allocator
{
public:
    c_tag_allocator(void);
    virtual long string_id_new(char const * string) = 0;
    virtual char const * string_id_get_string_const(long string_id) = 0;
    virtual void string_id_release(long string_id) = 0;
    virtual char const * add_tracked_string(char const * string) = 0;
    virtual void remove_tracked_string(char const * string) = 0;
    virtual void * allocate(long size, long alignment_bits, char const * name, unsigned long flags) = 0;
    virtual void deallocate(void * ptr, long alignment_bits, unsigned long flags) = 0;
    virtual void * allocate_temporary(long size, long alignment_bits, char const * name) = 0;
    virtual void deallocate_temporary(void * ptr, long alignment_bits) = 0;
};

class c_tag_allocator_wrapper_to_allocation_base : public c_allocation_interface
{
public:
    c_tag_allocator_wrapper_to_allocation_base(void);
    void set_allocator(c_tag_allocator * actual_allocator);
    virtual void * allocate(unsigned int size, char const * file, long line, char const * group, char const * type, char const * name);
    virtual void deallocate(void * ptr, char const * file, long line);

private:
    c_tag_allocator * m_actual_allocator;
};

class c_monolithic_tag_file_single_zone_set_resource_set : public c_tag_resource_runtime_active_set
{
public:
    void initialize(c_tag_resource_runtime_listener * runtime_listener);
    virtual bool any_resources_active(void) const;
    virtual bool is_resource_required(long resource_owner, long external_resource_handle) const;
    virtual bool is_resource_deferred(long resource_owner, long external_resource_handle) const;

private:
    c_tag_resource_runtime_listener * m_runtime_listener;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MONOLITHIC_TAG_FILE_RUNTIME_RESOURCE_MANAGER_H__
