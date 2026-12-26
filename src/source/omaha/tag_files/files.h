#pragma once
#ifndef __FILES_H__
#define __FILES_H__

/* ---------- definitions */

struct s_find_file_data;
struct s_file_last_modification_date;

#pragma pack(push, 1)
struct s_file_reference
{
    union
    {
        char m_data[272];
        struct
        {
            unsigned long m_signature;
            unsigned short m_flags;
            short m_location;
            char m_path[256];
            long m_extra[2];
        };
    };
};
#pragma pack(pop)

struct s_find_file_data
{
    unsigned char m_data[904];
};

struct s_file_last_modification_date
{
    unsigned char m_data[8];
};

/* ---------- prototypes */

extern bool file_references_equal(s_file_reference const * first, s_file_reference const * second);
extern s_file_reference * file_reference_create(s_file_reference * reference, short location);
extern s_file_reference * file_reference_create_from_path(s_file_reference * reference, char const * path, bool is_directory);
extern s_file_reference * file_reference_add_directory(s_file_reference * reference, char const * directory);
extern s_file_reference * file_reference_set_name(s_file_reference * reference, char const * name);
extern s_file_reference * file_reference_remove_directory(s_file_reference * reference);
extern s_file_reference * file_reference_remove_name(s_file_reference * reference);
extern char * file_reference_get_filename(s_file_reference const * reference, char * filename, long maximum_length);
extern s_file_reference * file_reference_copy(s_file_reference * destination, s_file_reference const * source);
extern bool file_create(s_file_reference * reference);
extern bool file_open(s_file_reference * reference, unsigned long open_flags, unsigned long * error_code);
extern bool file_close(s_file_reference * reference);
extern bool file_exists(s_file_reference const * reference);
extern bool file_read(s_file_reference * reference, unsigned long size, bool print_error, void * buffer);
extern bool file_read_into_buffer(s_file_reference * reference, void * buffer, unsigned long buffer_size);
extern bool file_write(s_file_reference * reference, unsigned long size, void const * buffer);
extern void * file_read_into_memory(s_file_reference * reference, unsigned long * out_size);
extern bool file_get_last_modification_date(s_file_reference const * reference, s_file_last_modification_date * out_date);
extern bool file_get_size(s_file_reference const * reference, unsigned long * out_file_size);
extern void file_printf(s_file_reference * reference, char const * format, ...);
extern bool file_delete(s_file_reference * reference);
extern bool file_delete_and_remove_empty_directories(s_file_reference const * reference);
extern bool file_copy_to(s_file_reference const * source, s_file_reference const * destination, bool overwrite);
extern bool file_create_parent_directories_if_not_present(s_file_reference const * reference);
extern long find_files(unsigned long flags, s_file_reference const * directory, long maximum_count, s_file_reference * out_references);
extern void find_files_start(s_find_file_data * data, unsigned long flags, s_file_reference const * directory);
extern void find_files_start_with_search_spec(s_find_file_data * data, unsigned long flags, s_file_reference const * directory, char const * search_spec);
extern int file_compare_last_modification_dates(s_file_last_modification_date const * date0, s_file_last_modification_date const * date1);
extern void find_files_end(s_find_file_data * data);
extern bool find_files_next(s_find_file_data * data, s_file_reference * out_reference, s_file_last_modification_date * out_date);

extern void directory_create_or_delete_contents(char const * path);

extern char * file_reference_get_path(s_file_reference const * reference, char * path, long maximum_length);

template<long k_maximum_length>
char * file_reference_get_path(s_file_reference const * reference, char (&path)[k_maximum_length])
{
    return file_reference_get_path(reference, path, k_maximum_length);
}

extern char * file_reference_get_name(s_file_reference const * reference, unsigned long flags, char * name, long maximum_length);
extern char * file_reference_get_directory(s_file_reference const * reference, char * directory, long maximum_length);

template<long k_maximum_length>
char * file_reference_get_name(s_file_reference const * reference, unsigned long flags, char (&name)[k_maximum_length])
{
    return file_reference_get_name(reference, flags, name, k_maximum_length);
}

template<long k_maximum_length>
char * file_reference_get_directory(s_file_reference const * reference, char (&directory)[k_maximum_length])
{
    return file_reference_get_directory(reference, directory, k_maximum_length);
}

inline char * file_reference_get_directory(s_file_reference const * reference, char * directory, long maximum_length)
{
    return file_reference_get_name(reference, 1, directory, maximum_length);
}

#endif // __FILES_H__
