#pragma once
#ifndef __DATA_SIZE_FORMATTER_COMPONENT_H__
#define __DATA_SIZE_FORMATTER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_data_size_formatter_component :
    public c_cui_object_component
{
public:
    enum e_data_size_format
    {
        _data_size_format_auto = 0,
        _data_size_format_bytes,
        _data_size_format_kilobytes,
        _data_size_format_megabytes,
        _data_size_format_gigabytes,

        k_data_size_format_count
    };

    typedef c_enum<e_data_size_format, unsigned char, _data_size_format_auto, k_data_size_format_count> t_data_size_format;

    c_data_size_formatter_component(void);
    c_data_size_formatter_component(c_data_size_formatter_component const & other);

    long get_data_size(void) const
    {
        return m_data_size;
    }

    void set_data_size(long data_size)
    {
        m_data_size = data_size;
    }

    t_data_size_format get_data_size_format(void) const
    {
        return t_data_size_format(m_data_size_format);
    }

    void set_data_size_format(t_data_size_format data_size_format)
    {
        m_data_size_format = data_size_format;
    }

    wchar_t const * get_data_size_string(void) const
    {
        return m_data_size_string.get_string();
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    void format_number(c_cui_update_context * update_context, e_data_size_format format, long data_size);

private:
    long m_data_size;
    e_data_size_format m_data_size_format;
    c_static_wchar_string<256> m_data_size_string;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DATA_SIZE_FORMATTER_COMPONENT_H__


