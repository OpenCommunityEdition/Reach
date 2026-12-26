#pragma once
#ifndef __MEGALOGAMENGINE_OBJECT_TYPE_REFERENCE_H__
#define __MEGALOGAMENGINE_OBJECT_TYPE_REFERENCE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

class c_object_type_reference
{
public:
    long get_object_definition_index(void) const;
    void initialize(void);
    void encode(c_bitstream * bitstream) const;
    void decode(c_bitstream * bitstream);

private:
    long m_object_type_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALOGAMENGINE_OBJECT_TYPE_REFERENCE_H__
