#pragma once
#ifndef __CL_ENGINE_H__
#define __CL_ENGINE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct command_script_datum
{
    unsigned short identifier;
    unsigned char pad_02[0x1EC - 0x02];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CL_ENGINE_H__

