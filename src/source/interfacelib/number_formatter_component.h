#pragma once
#ifndef __NUMBER_FORMATTER_COMPONENT_H__
#define __NUMBER_FORMATTER_COMPONENT_H__

/* ---------- headers */

#include "omaha\text\static_wchar_string.h"
#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_number_formatter_component :
    public c_cui_object_component
{
public:
    c_number_formatter_component(void);
    c_number_formatter_component(c_number_formatter_component const & other);

    float get_number(void) const { return m_number; }
    void set_number(float number);

    bool get_leading_zeroes(void) const { return m_leading_zeroes; }
    void set_leading_zeroes(bool leading_zeroes) { m_leading_zeroes = leading_zeroes; }

    long get_digit_count(void) const { return m_digit_count; }
    void set_digit_count(long digit_count) { m_digit_count = digit_count; }

    long get_decimal_count(void) const { return m_decimal_count; }
    void set_decimal_count(long decimal_count) { m_decimal_count = decimal_count; }

    wchar_t const * get_number_string(void) const;

protected:
    void format_number(void);

private:
    float m_number;
    bool m_leading_zeroes;
    long m_digit_count;
    long m_decimal_count;
    c_static_wchar_string<256> m_number_string;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NUMBER_FORMATTER_COMPONENT_H__

