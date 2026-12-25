#pragma once
#ifndef __TAG_COPY_PASTE_H__
#define __TAG_COPY_PASTE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_block;
class c_persist_stream;

/* ---------- prototypes */

extern bool tag_block_paste_from_stream(c_persist_stream * stream, s_tag_block * block);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_COPY_PASTE_H__

