/* ---------- headers */

#include "omaha\interface\cui\properties\cui_long_property.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\interface\cui\cui_property_editor.h"

#include <stdlib.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\properties\\cui_long_property.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool long_property_can_convert_from(e_cui_property_type source_type);
bool long_property_convert_from(s_cui_property_value const * source_value, s_cui_property_value * dest_value);
bool long_property_to_string(s_cui_property_value const * property_value, wchar_t * buffer, unsigned int buffer_size);

/* ---------- globals */

s_cui_property_editor const g_long_property_editor =
{
    _cui_property_type_long,
    long_property_can_convert_from,
    long_property_convert_from,
    long_property_to_string,
};

/* ---------- public code */

c_cui_property_enum_table::c_cui_property_enum_table(unsigned int entry_count) :
    m_entry_count(entry_count)
{
}

c_cui_long_property_enum_table::c_cui_long_property_enum_table(
    s_entry const * entries,
    unsigned int entry_count) :
    c_cui_property_enum_table(entry_count),
    m_entries(entries)
{
    assert_tag_debug_untracked_jul_11_2011(36, entries);
}

bool c_cui_long_property_enum_table::get_entry(
    unsigned int entry_index,
    s_cui_property_value * out_value,
    c_static_string<128> * out_name,
    char const ** out_display_name,
    char const ** out_display_description) const
{
    assert_tag_debug_untracked_jul_11_2011(46, VALID_INDEX(entry_index, get_entry_count()));
    assert_tag_debug_untracked_jul_11_2011(47, out_name);
    assert_tag_debug_untracked_jul_11_2011(48, out_display_name);
    assert_tag_debug_untracked_jul_11_2011(49, out_display_description);

    s_entry const * entry = &m_entries[entry_index];
    cui_property_value_set_long(out_value, entry->value);
    out_name->clear();
    *out_display_name = "";
    *out_display_description = "";
    return true;
}

/* ---------- private code */

bool long_property_can_convert_from(e_cui_property_type source_type)
{
    bool can_convert = false;
    switch (source_type)
    {
    case _cui_property_type_bool:
    case _cui_property_type_real:
    case _cui_property_type_string_id:
        can_convert = true;
        break;
    }
    return can_convert;
}

bool long_property_convert_from(
    s_cui_property_value const * source_value,
    s_cui_property_value * dest_value)
{
    bool converted = false;
    switch (source_value->type)
    {
    case _cui_property_type_bool:
        cui_property_value_set_long(dest_value, source_value->bool_value != false);
        converted = true;
        break;
    case _cui_property_type_real:
        cui_property_value_set_long(dest_value, static_cast<long>(source_value->real_value));
        converted = true;
        break;
    case _cui_property_type_string_id:
        cui_property_value_set_long(dest_value, source_value->string_id_value);
        converted = true;
        break;
    }
    return converted;
}

bool long_property_to_string(
    s_cui_property_value const * property_value,
    wchar_t * buffer,
    unsigned int buffer_size)
{
    errno_t result = _itow_s(property_value->long_value, buffer, buffer_size, 10);
    return result == 0;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
