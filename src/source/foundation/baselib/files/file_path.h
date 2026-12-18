#pragma once
#ifndef __FILE_PATH_H__
#define __FILE_PATH_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_path
{
public:
    void clear(void);
    void copy(c_file_path const * source);
    template<long k_maximum_count>
    char * get_full_path(s_static_string<k_maximum_count> * buffer) const;

private:
    unsigned char m_storage[264];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_PATH_H__

