#pragma once
#ifndef __INDIVIDUAL_FIELD_PREVIEW_DATA_H__
#define __INDIVIDUAL_FIELD_PREVIEW_DATA_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_individual_field_preview_data
{
public:
    c_individual_field_preview_data(void);
    ~c_individual_field_preview_data(void);

    void serialize_into_buffer(unsigned char * buffer);
    long deserialize_from_buffer(unsigned char * buffer, bool byte_swap);
    static long get_serialized_size(long name_length, long data_size);

    char const * m_name;
    unsigned __int64 m_field_id;
    long m_use_block_context;
    unsigned long m_data_size;
    void const * m_data;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __INDIVIDUAL_FIELD_PREVIEW_DATA_H__

