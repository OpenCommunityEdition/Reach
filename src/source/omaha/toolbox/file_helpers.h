#ifndef __FILE_HELPERS_H__
#define __FILE_HELPERS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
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

// permission bits for c_file_reference; files_windows.h needs c_aligned_buffered_file_writer above
#include "omaha\tag_files\files_windows.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox/file_helpers.h"

class c_file_reference :
    public s_file_reference
{
public:
    c_file_reference(s_file_reference const * file, unsigned long flags)
    {
        file_reference_create(this, -1);
        file_reference_copy(this, file);
        unsigned long error_code;
        m_is_open = find_or_create(flags) && file_open(this, flags, &error_code);
    }

    c_file_reference(char const * path, unsigned long flags)
    {
#line 20
        assert_tag_debug_untracked_jul_11_2011(20, path);
        file_reference_create_from_path(this, path, false);

        unsigned long error_code;
        m_is_open = find_or_create(flags) && file_open(this, flags, &error_code);
    }

    ~c_file_reference(void)
    {
        if (m_is_open)
        {
            file_close(this);
            m_is_open = false;
        }
    }

private:
    bool find_or_create(unsigned long flags)
    {
        bool success = false;
        if (file_exists(this))
        {
            success = true;
        }
        else if ((flags & _permission_write_bit) != 0)
        {
            file_create_parent_directories_if_not_present(this);
            success = file_create(this);
        }
        return success;
    }

    bool m_is_open; // 0x110
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

class c_transacted_file_reference
{
public:
    c_transacted_file_reference(s_file_reference const * file)
    {
        m_file_is_open = false;
        file_reference_create(&m_original_file, -1);
        file_reference_copy(&m_original_file, file);
    }

    bool begin(void)
    {
        bool success = true;
        m_file = m_original_file;
        file_create(&m_file);
        if (success)
        {
            m_file_is_open = true;
        }
        return success;
    }

    s_file_reference * get_file(void)
    {
        assert_decomp(m_file_is_open, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\file_helpers.h", 153);
        return &m_file;
    }

    bool commit(void)
    {
        bool success = false;
        success = true;
        return success;
    }

private:
    bool m_file_is_open;
    s_file_reference m_file;
    s_file_reference m_original_file;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_HELPERS_H__
