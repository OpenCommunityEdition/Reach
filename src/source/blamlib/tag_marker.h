#pragma once
#ifndef __TAG_MARKER_H__
#define __TAG_MARKER_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_tag_marker
{
public:
    c_tag_marker(void);
    bool mark_tag(long tag_index);
    bool tag_is_marked(long tag_index) const;

private:
    c_big_flags<20000> m_marked_tags;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_MARKER_H__
