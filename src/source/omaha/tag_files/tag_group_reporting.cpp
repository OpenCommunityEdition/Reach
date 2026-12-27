#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\memory\array.h"
#include "omaha\cseries\formatted_output.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_reporting.h"

#include <stdarg.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_reporting.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_tag_group_reporter * c_tag_group_reporter::add_grouping(char const * format, ...)
{
    c_static_string<256> name;
    {
        va_list arglist;
        va_start(arglist, format);
        name.print_va(format, arglist);
        va_end(arglist);
    }
    {
        c_tag_group_reporter * new_grouping = add_grouping_internal(name);
        assert_tag_debug_untracked_jul_11_2011(27, new_grouping);
        return new_grouping;
    }
}

c_simple_file_tag_group_reporter::~c_simple_file_tag_group_reporter(void)
{
    for (long index = 0, count = m_groupings.size(); index < count; index++)
    {
        delete m_groupings[index].reporter;
        m_groupings[index].reporter = NULL;
    }
}

c_simple_file_tag_group_reporter * c_simple_file_tag_group_reporter::add_grouping_internal(char const * name)
{
    s_report_grouping & grouping = m_groupings.new_element();
    grouping.name = name;
    grouping.reporter = new c_simple_file_tag_group_reporter();
    return grouping.reporter;
}

void c_simple_file_tag_group_reporter::add_name_value_pair(char const * name, long value)
{
    s_report_name_value_pairs & pair = m_name_value_pairs.new_element();
    pair.name = name;
    pair.value.print("%d", value);
}

void c_simple_file_tag_group_reporter::add_name_value_pair(char const * name, float value)
{
    s_report_name_value_pairs & pair = m_name_value_pairs.new_element();
    pair.name = name;
    pair.value.print("%f", value);
}

void c_simple_file_tag_group_reporter::add_name_value_pair(char const * name, char const * value)
{
    s_report_name_value_pairs & pair = m_name_value_pairs.new_element();
    pair.name = name;
    pair.value = value;
}

void c_simple_file_tag_group_reporter::dump_output(c_formatted_output * output)
{
    dump_output_internal(output, 0);
}

void c_simple_file_tag_group_reporter::dump_output_internal(c_formatted_output * output, long indent_level)
{
    long index = 0;
    for (long count = m_name_value_pairs.size(); index < count; index++)
    {
        output->print_line(
            "%*s%s: %s",
            indent_level * 4,
            "",
            m_name_value_pairs[index].name.get_string(),
            m_name_value_pairs[index].value.get_string());
    }

    for (long index = 0, count = m_groupings.size(); index < count; index++)
    {
        output->print_line("%*s%s BEGIN", indent_level * 4, "", m_groupings[index].name.get_string());
        m_groupings[index].reporter->dump_output_internal(output, indent_level + 1);
        output->print_line("%*s%s END", indent_level * 4, "", m_groupings[index].name.get_string());
    }
}

void generate_simple_tag_report(long tag_index, c_formatted_output * output)
{
    s_tag_group const * group = tag_group_get(tag_get_group_tag(tag_index));
    if (group && group->vtable->has_generate_tag_report_proc())
    {
        c_simple_file_tag_group_reporter reporter;
        group->vtable->generate_tag_report_thunk(tag_index, &reporter);
        reporter.dump_output(output);
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
