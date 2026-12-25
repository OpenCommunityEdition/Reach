#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\files\\file_synchronous_io.cpp"

/* ---------- headers */

#include "foundation\baselib\files\file_synchronous_io.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

unsigned int file_get_position(s_file_accessor * file)
{
    assert_tag_debug_untracked_jul_11_2011(19, file_valid(file));
    return file->position;
}

bool file_read_from_position(s_file_accessor * file, unsigned int position, unsigned int size, e_file_error_mode error_mode, void * buffer)
{
    return file_set_position(file, position, error_mode) && file_read(file, size, error_mode, buffer);
}

bool file_write_to_position(s_file_accessor * file, unsigned int position, unsigned int size, e_file_error_mode error_mode, void const * buffer)
{
    return file_set_position(file, position, error_mode) && file_write(file, size, error_mode, buffer);
}

void file_print(s_file_accessor * file, char const * string)
{
    unsigned int length = strlen_debug(string);

    if (length > 0)
    {
        file_write(file, length, _file_error_normal, string);
    }
}

void file_printf(s_file_accessor * file, char const * format, ...)
{
    va_list arglist;

    assert_tag_debug_untracked_jul_11_2011(65, format);
    va_start(arglist, format);
    file_vprintf(file, format, arglist);
    va_end(arglist);
}

void file_vprintf(s_file_accessor * file, char const * format, char * arglist)
{
    s_static_string<1024> buffer;

    buffer.print_va(format, arglist);
    file_print(file, buffer.get_string());
}

/* ---------- private code */
