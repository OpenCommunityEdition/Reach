#pragma once
#ifndef __RENDER_SSAO_H__
#define __RENDER_SSAO_H__

/* ---------- headers */
#include "omaha\tag_files\tag_groups.h"


/* ---------- constants */

/* ---------- definitions */
struct s_ssao_definition
{
    static s_ssao_definition const * get(long tag_index)
    {
        return static_cast<s_ssao_definition const *>(tag_get('ssao', tag_index));
    }
};

class c_render_ssao
{
public:
    static void render_ssao(s_ssao_definition const * definition);
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_SSAO_H__

