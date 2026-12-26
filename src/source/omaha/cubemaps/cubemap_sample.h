#pragma once
#ifndef __CUBEMAP_SAMPLE_H__
#define __CUBEMAP_SAMPLE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_dynamic_cubemap_sample
{
public:
    void set_defaults(void);

private:
    unsigned char m_data[0x14];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUBEMAP_SAMPLE_H__

