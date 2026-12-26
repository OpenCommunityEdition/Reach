/* ---------- headers */

#include "omaha\interface\cui\properties\cui_tag_reference_property.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool tag_reference_property_can_convert_from(e_cui_property_type type);
bool tag_reference_property_convert_from(s_cui_property_value const * source_value, s_cui_property_value * out_value);

/* ---------- globals */

s_cui_property_editor const g_tag_reference_property_editor =
{
    _cui_property_type_tag_reference,
    tag_reference_property_can_convert_from,
    tag_reference_property_convert_from,
    cui_tag_reference_property_to_string,
};

/* ---------- public code */

bool cui_tag_reference_property_to_string(
    s_cui_property_value const * property_value,
    wchar_t * buffer,
    unsigned int buffer_size)
{
    bool result = false;
    s_tag_reference tag_reference;
    tag_reference_initialize(&tag_reference);
    cui_property_value_get_tag_reference(property_value, &tag_reference);
    if (reference_is_valid(&tag_reference))
    {
        c_static_string<260> tag_name;
        tag_name.set(tag_reference.name);
        tag_name.append(".");
        tag_name.append(tag_group_get_name(tag_reference.group_tag));
        ascii_string_to_wchar_string(tag_name.get_string(), buffer, buffer_size, 0);
        result = true;
    }
    return result;
}

bool cui_tag_reference_property_from_string(
    wchar_t const * string,
    unsigned int length,
    s_cui_property_value * out_value)
{
    bool result = false;
    c_static_string<260> input_string;
    input_string.set_wchar(string);
    long pos = input_string.index_of(".");
    if (pos != -1)
    {
        c_static_string<260> tag_path;
        c_static_string<260> group_name;
        input_string.substring(0, pos, &tag_path);
        input_string.substring(pos + 1, input_string.length() - (pos + 1), &group_name);
        unsigned long group_tag = group_name_to_group_tag(group_name.get_string());
        s_tag_reference parsed_reference;
        tag_reference_initialize(&parsed_reference);
        tag_reference_set(&parsed_reference, group_tag, tag_path.get_string());
        cui_property_value_set_tag_reference(out_value, &parsed_reference);
        result = true;
    }
    return result;
}

bool cui_tag_reference_property_valid(
    long name,
    char const * context,
    s_tag_reference const * tag_reference,
    unsigned long expected_group_tag)
{
    assert_decomp(tag_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\properties\\cui_tag_reference_property.cpp", 102);

    bool result = true;
    if (tag_reference->index != NONE)
    {
        unsigned long actual_group_tag = tag_get_group_tag(tag_reference->index);
        result = actual_group_tag == expected_group_tag;
        if (!result)
        {
            generate_event(
                _event_error,
                "cui: %s (%s): invalid tag supplied to reference: found %s, expected %s",
                context,
                string_id_get_string_const(name),
                tag_group_get_name(actual_group_tag),
                tag_group_get_name(expected_group_tag));
        }
    }
    return result;
}

bool cui_tag_reference_one_of(
    long name,
    char const * context,
    s_tag_reference const * tag_reference,
    unsigned long const * expected_tags,
    unsigned int expected_tag_count)
{
    assert_decomp(tag_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\properties\\cui_tag_reference_property.cpp", 133);
    assert_decomp(expected_tags, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\properties\\cui_tag_reference_property.cpp", 134);
    assert_decomp(expected_tag_count, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\properties\\cui_tag_reference_property.cpp", 135);

    bool result = false;
    if (tag_reference->index != NONE)
    {
        unsigned long actual_group_tag = tag_get_group_tag(tag_reference->index);
        for (unsigned int tag_index = 0; tag_index < expected_tag_count; tag_index++)
        {
            if (actual_group_tag == expected_tags[tag_index])
            {
                result = true;
                break;
            }
        }
        if (!result)
        {
            generate_event(
                _event_error,
                "cui: %s (%s): invalid tag supplied to reference: found %s, expected something else",
                context,
                string_id_get_string_const(name),
                tag_group_get_name(actual_group_tag));
        }
    }
    return result;
}

/* ---------- private code */

bool tag_reference_property_can_convert_from(e_cui_property_type type)
{
    return false;
}

bool tag_reference_property_convert_from(s_cui_property_value const * source_value, s_cui_property_value * out_value)
{
    return false;
}
