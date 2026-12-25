#ifndef __FILE_HELPERS_H__
#define __FILE_HELPERS_H__
#pragma once

/* ---------- headers */

#include "omaha\tag_files\files.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_finder
{
public:
    c_file_finder(unsigned long flags, s_file_reference const * starting_directory);
    c_file_finder(unsigned long flags, s_file_reference const * starting_directory, char const * file_spec);
    ~c_file_finder(void);
    bool next(s_file_reference * out_file_reference, s_file_last_modification_date * out_modification_date);

private:
    s_find_file_data m_find_file_data;
};

class c_aligned_buffered_file_writer
{
public:
    c_aligned_buffered_file_writer(void);
    void initialize(s_file_reference * file, char * write_buffer, long write_buffer_size);
    bool write(char const * data, long count);
    bool flush(void);
    unsigned long get_position(void);
    bool set_position(unsigned long offset);

private:
    unsigned long get_physical_file_size(void);
    bool get_is_at_end_of_phyisical_file(void);
    bool read_current_block_into_buffer(void);

    s_file_reference * m_file;
    char * m_write_buffer;
    long m_write_buffer_size;
    long m_write_buffer_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_HELPERS_H__
