#ifndef __FILE_BROWSER_PIPE_COMPONENT_H__
#define __FILE_BROWSER_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_screen_pipe.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_catalog_data;

class c_file_browser_pipe :
    public c_cui_screen_pipe
{
public:
    c_file_browser_catalog_data * get_catalog_data(void);
};

class c_file_browser_pipe_component :
    public c_screen_pipe_component
{
public:
    c_file_browser_pipe * get_pipe(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_BROWSER_PIPE_COMPONENT_H__

