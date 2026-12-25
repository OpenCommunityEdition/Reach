#pragma once
#ifndef __CONTENT_H__
#define __CONTENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct s_opened_content_item;
struct s_file_reference;

struct _XCONTENT_DATA;

struct s_content_item_platform_handle
{
    c_opaque_data<_XCONTENT_DATA, 308, 4> content_data;
};

/* ---------- prototypes */

extern void content_build_filename(
    s_content_item_platform_handle const * platform_handle,
    s_static_string<256> const *const filename,
    s_static_string<256> * out_filename);

extern void content_build_file_reference(
    s_opened_content_item const *const opened_content_item,
    s_static_string<256> const *const filename,
    s_file_reference * out_file_reference);

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_H__
