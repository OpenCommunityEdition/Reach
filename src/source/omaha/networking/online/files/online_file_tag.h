#ifndef __ONLINE_FILE_TAG_H__
#define __ONLINE_FILE_TAG_H__
#pragma once

/* ---------- headers */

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

#endif // __ONLINE_FILE_TAG_H__

