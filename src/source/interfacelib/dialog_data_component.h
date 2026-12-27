#pragma once
#ifndef __DIALOG_DATA_COMPONENT_H__
#define __DIALOG_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\dialog_pipe_client_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_dialog_data_component :
    public c_dialog_pipe_client_component
{
public:
    c_dialog_data_component(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DIALOG_DATA_COMPONENT_H__

