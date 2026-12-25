#ifndef __CACHE_FILE_BUILDER_H__
#define __CACHE_FILE_BUILDER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_cache_file_global_tag_registry
{
public:
    virtual long create_global_tag(unsigned long group_tag) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CACHE_FILE_BUILDER_H__

