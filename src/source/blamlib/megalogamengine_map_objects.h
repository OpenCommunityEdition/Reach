#pragma once
#ifndef __MEGALOGAMENGINE_MAP_OBJECTS_H__
#define __MEGALOGAMENGINE_MAP_OBJECTS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

class c_object_filter
{
public:
    void encode(c_bitstream * packet) const;
    void decode(c_bitstream * packet);

private:
    unsigned char m_data[0x10];
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_MAP_OBJECTS_H__
