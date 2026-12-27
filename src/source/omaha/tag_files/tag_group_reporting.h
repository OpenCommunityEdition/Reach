#pragma once
#ifndef __TAG_GROUP_REPORTING_H__
#define __TAG_GROUP_REPORTING_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\array.h"

/* ---------- constants */

/* ---------- definitions */

class c_formatted_output;

class c_tag_group_reporter
{
public:
    virtual ~c_tag_group_reporter(void) {}
    virtual void add_name_value_pair(char const * name, long value) = 0;
    virtual void add_name_value_pair(char const * name, float value) = 0;
    virtual void add_name_value_pair(char const * name, char const * value) = 0;
    c_tag_group_reporter * add_grouping(char const * format, ...);

protected:
    virtual c_tag_group_reporter * add_grouping_internal(char const * name) = 0;
};

class c_simple_file_tag_group_reporter : public c_tag_group_reporter
{
public:
    struct s_report_grouping
    {
        c_static_string<256> name;
        c_simple_file_tag_group_reporter * reporter;
    };

    struct s_report_name_value_pairs
    {
        c_static_string<256> name;
        c_static_string<256> value;
    };

    virtual ~c_simple_file_tag_group_reporter(void);
    virtual void add_name_value_pair(char const * name, long value);
    virtual void add_name_value_pair(char const * name, float value);
    virtual void add_name_value_pair(char const * name, char const * value);
    void dump_output(c_formatted_output * output);

protected:
    virtual c_simple_file_tag_group_reporter * add_grouping_internal(char const * name);

private:
    void dump_output_internal(c_formatted_output * output, long indent_level);

    array_template<s_report_grouping> m_groupings;
    array_template<s_report_name_value_pairs> m_name_value_pairs;
};

/* ---------- prototypes */

void generate_simple_tag_report(long tag_index, c_formatted_output * output);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_REPORTING_H__

