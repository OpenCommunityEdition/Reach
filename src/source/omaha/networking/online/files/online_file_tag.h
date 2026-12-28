#ifndef __ONLINE_FILE_TAG_H__
#define __ONLINE_FILE_TAG_H__
#pragma once

/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

enum
{
    k_online_file_tag_length = 24
};

/* ---------- definitions */

struct s_online_file_tag
{
    char value[k_online_file_tag_length]; // 0x0
}; // 0x18

struct s_online_file_tag_set
{
    static unsigned int const k_max_tag_count = 1;

    s_online_file_tag tags[k_max_tag_count]; // 0x0
}; // 0x18

class c_online_file_tag :
    public s_online_file_tag
{
public:
    c_online_file_tag(void);
    c_online_file_tag(s_online_file_tag const & tag);

    c_online_file_tag & operator=(s_online_file_tag const & tag);
};

/* ---------- prototypes */

extern void online_file_tag_set_string(s_online_file_tag * tag, char const * tag_string);

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking/online/files/online_file_tag.h"

inline c_online_file_tag::c_online_file_tag(void)
{
    online_file_tag_set_string(this, "");
}

inline c_online_file_tag & c_online_file_tag::operator=(s_online_file_tag const & tag)
{
    *static_cast<s_online_file_tag *>(this) = tag;
    return *this;
}

inline void online_file_tag_set_string(s_online_file_tag * tag, char const * tag_string)
{
    assert_tag_debug_untracked_jul_11_2011(42, tag);
    assert_tag_debug_untracked_jul_11_2011(43, tag_string);
    csstrnzcpy(tag->value, tag_string, sizeof(tag->value));
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ONLINE_FILE_TAG_H__

