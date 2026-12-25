#pragma once
#ifndef __CSERIES_SECURITY_XENON_H__
#define __CSERIES_SECURITY_XENON_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_security_title_hash
{
    unsigned char data[20];
};

/* ---------- prototypes */

extern void security_generate_title_hash(void * buffer, long size, bool a3, s_security_title_hash * out_hash);

/* ---------- globals */

/* ---------- public code */

#endif // __CSERIES_SECURITY_XENON_H__
