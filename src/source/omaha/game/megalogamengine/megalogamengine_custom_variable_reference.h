#pragma once
#ifndef __MEGALOGAMENGINE_CUSTOM_VARIABLE_REFERENCE_H__
#define __MEGALOGAMENGINE_CUSTOM_VARIABLE_REFERENCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

class c_custom_variable_reference
{
public:
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    unsigned char m_data[0x03];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_CUSTOM_VARIABLE_REFERENCE_H__
