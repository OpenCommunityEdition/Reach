#pragma once
#ifndef __CHUD_SIMPLE_MESSAGING_H__
#define __CHUD_SIMPLE_MESSAGING_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

class c_chud_simple_messaging_message_parameters
{
public:
    c_chud_simple_messaging_message_parameters(void)
    {
        initialize();
    }

    ~c_chud_simple_messaging_message_parameters(void)
    {
        dispose();
    }

    float x; // 0x0
    float y; // 0x4
    float duration_seconds; // 0x8
    unsigned long color; // 0xC
    float scale; // 0x10
    float field_14; // 0x14

private:
    void initialize(void);
    void dispose(void);
};

/* ---------- prototypes */

extern void chud_simple_messaging_post(e_output_user_index user_index, c_static_string<256> const * message, c_chud_simple_messaging_message_parameters const * parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_SIMPLE_MESSAGING_H__

