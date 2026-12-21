#pragma once
#ifndef __TAG_RESOURCE_CACHE_INTERFACES_H__
#define __TAG_RESOURCE_CACHE_INTERFACES_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\tag_files\tag_group_series.h"

/* ---------- constants */

enum e_tag_resource_fixup_type
{
    _tag_resource_fixup_type_invalid = 0,
    _tag_resource_fixup_type_control,
    _tag_resource_fixup_type_pageable,
    _tag_resource_fixup_type_optional,
    k_number_of_tag_resource_fixup_types
};

enum e_tag_resource_memory_type
{
    _tag_resource_memory_type_control = 0,
    _tag_resource_memory_type_pageable,
    _tag_resource_memory_type_optional,
    _tag_resource_memory_type_pageable_fallback,
    k_number_of_tag_resource_memory_types
};

enum e_tag_memory_type
{
    _tag_memory_type_none = 0,
};

/* ---------- definitions */

template<long k_bit_count, long k_flag_offset>
class c_long_designator
{
public:
    c_long_designator(void) {}
    void set_raw_designator(long value);
    long get_primary_index(void) const;
    long get_secondary_index(void) const;
    void set_primary_index(long index);
    void set_secondary_index(long index);

protected:
    long m_value;
};

class c_tag_resource_fixup : public c_long_designator<2, 0>
{
public:
    c_tag_resource_fixup(void);
    unsigned long get_fixup_value(void) const;
    e_tag_resource_fixup_type get_type(void) const;
    void set_fixup_value(unsigned long value);
    void set_type(e_tag_resource_fixup_type type);
    void clear(void);
};

struct s_tag_resource_fixup_location
{
    unsigned long block_offset;
    c_tag_resource_fixup fixup;
};

struct s_tag_resource_interop_location
{
    c_tag_resource_fixup fixup;
    long type_index;
};

template<typename t_type>
class c_checkpoint_output_stream
{
public:
    virtual void write(t_type const & entry) = 0;
    virtual unsigned long checkpoint(void) = 0;
    virtual void revert(unsigned long checkpoint_value) = 0;
};

/* ---------- prototypes */

extern long cache_file_tag_interop_get_type_index(s_tag_persistent_identifier const & type_identifier);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_CACHE_INTERFACES_H__
