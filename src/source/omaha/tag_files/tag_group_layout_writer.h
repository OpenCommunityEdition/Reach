#pragma once
#ifndef __TAG_GROUP_LAYOUT_WRITER_H__
#define __TAG_GROUP_LAYOUT_WRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block_definition;
class c_persist_stream;

/* ---------- prototypes */

extern bool store_tag_block_persist_layout(s_tag_block_definition const * block_definition, c_persist_stream * stream);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LAYOUT_WRITER_H__

