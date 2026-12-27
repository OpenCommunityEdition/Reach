/* ---------- headers */

#include "omaha\interface\cui\properties\cui_string_id_property.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\unicode.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\properties\\cui_string_id_property.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

bool string_id_property_can_convert_from(e_cui_property_type source_type);
bool string_id_property_convert_from(s_cui_property_value const * source_value, s_cui_property_value * dest_value);

/* ---------- globals */

s_cui_property_editor const g_string_id_property_editor =
{
    _cui_property_type_string_id,
    string_id_property_can_convert_from,
    string_id_property_convert_from,
    cui_string_id_property_to_string,
};

/* ---------- public code */

c_cui_string_id_property_enum_table::c_cui_string_id_property_enum_table(
    s_entry const * entries,
    unsigned int entry_count) :
    c_cui_property_enum_table(entry_count),
    m_entries(entries)
{
    assert_tag_debug_untracked_jul_11_2011(34, entries);
}

bool c_cui_string_id_property_enum_table::get_entry(
    unsigned int entry_index,
    s_cui_property_value * out_value,
    c_static_string<128> * out_name,
    char const ** out_display_name,
    char const ** out_display_description) const
{
    assert_tag_debug_untracked_jul_11_2011(44, VALID_INDEX(entry_index, get_entry_count()));
    assert_tag_debug_untracked_jul_11_2011(45, out_name);
    assert_tag_debug_untracked_jul_11_2011(46, out_display_name);
    assert_tag_debug_untracked_jul_11_2011(47, out_display_description);

    s_entry const * entry = &m_entries[entry_index];
    cui_property_value_set_string_id(out_value, entry->string_id);
    out_name->clear();
    *out_display_name = "";
    *out_display_description = "";
    return true;
}

bool cui_string_id_property_to_string(
    s_cui_property_value const * property_value,
    wchar_t * buffer,
    unsigned int buffer_size)
{
    long id = cui_property_value_get_string_id(property_value);
    char const * string = string_id_get_string_const(id);
    if (string)
    {
        ascii_string_to_wchar_string(string, buffer, buffer_size, NULL);
    }
    return string != NULL;
}

bool cui_string_id_property_from_string(
    wchar_t const * string,
    unsigned int length,
    s_cui_property_value * out_value)
{
    long id = k_string_id_invalid;
    char buffer[128];
    wchar_string_to_ascii_string(string, buffer, NUMBEROF(buffer), NULL);
    id = string_id_retrieve(buffer);
    cui_property_value_set_string_id(out_value, id);
    return id != k_string_id_invalid;
}

/* ---------- private code */

bool string_id_property_can_convert_from(e_cui_property_type source_type)
{
    bool can_convert = false;
    switch (source_type)
    {
    case _cui_property_type_long:
    case _cui_property_type_real:
        can_convert = true;
        break;
    }
    return can_convert;
}

bool string_id_property_convert_from(
    s_cui_property_value const * source_value,
    s_cui_property_value * dest_value)
{
    bool converted = false;
    switch (source_value->type)
    {
    case _cui_property_type_long:
        cui_property_value_set_string_id(dest_value, source_value->long_value);
        converted = true;
        break;
    case _cui_property_type_real:
        cui_property_value_set_string_id(dest_value, static_cast<long>(source_value->real_value));
        converted = true;
        break;
    }
    return converted;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
