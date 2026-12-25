#pragma once
#ifndef __TAG_RESOURCE_HANDLE_PERSIST_H__
#define __TAG_RESOURCE_HANDLE_PERSIST_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\toolbox\chunk_persist_stream_helpers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool save_or_load_resource_handle_datum(c_basic_buffer<void> datum, s_tag_persistent_identifier * identifier, c_persist_stream * persist_stream, e_chunk_archive_action action);
extern bool save_resource_handle_datum(c_basic_buffer<void const> datum, s_tag_resource_definition const * resource_definition, c_persist_stream * persist_stream);
extern bool load_resource_handle_datum(c_basic_buffer<void> datum, s_tag_resource_definition const ** out_resource_definition, c_tag_resource_definition_dictionary * definition_dictionary, c_persist_stream * persist_stream);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_HANDLE_PERSIST_H__

