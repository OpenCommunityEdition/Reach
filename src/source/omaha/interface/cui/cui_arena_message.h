#pragma once
#ifndef __CUI_ARENA_MESSAGE_H__
#define __CUI_ARENA_MESSAGE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_arena_message_screen_reference :
    public c_cui_screen_reference
{
private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ARENA_MESSAGE_H__

