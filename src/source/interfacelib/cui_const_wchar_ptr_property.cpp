#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_const_wchar_ptr_property.cpp"

/* ---------- headers */

#include "interfacelib\cui_const_wchar_ptr_property.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool const_wchar_ptr_property_can_convert_from(enum e_cui_property_type type)
{
    return false;
}

bool const_wchar_ptr_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    return false;
}

bool const_wchar_ptr_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    if (value->const_wchar_ptr_value)
    {
        ustrnzcpy(buffer, value->const_wchar_ptr_value, buffer_length);
    }
    else
    {
        ustrnzcpy(buffer, L"", buffer_length);
    }

    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_cui_property_editor const g_const_wchar_ptr_property_editor; // "?g_const_wchar_ptr_property_editor@@3Us_cui_property_editor@@B"
