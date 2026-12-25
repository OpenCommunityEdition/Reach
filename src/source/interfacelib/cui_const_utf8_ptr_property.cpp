#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_const_utf8_ptr_property.cpp"

/* ---------- headers */

#include "interfacelib\cui_const_utf8_ptr_property.h"
#include "interfacelib\cui_const_wchar_ptr_property.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool const_utf8_ptr_property_can_convert_from(enum e_cui_property_type type)
{
    return false;
}

bool const_utf8_ptr_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    return false;
}

bool const_utf8_ptr_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    if (value->const_utf8_ptr_value && buffer)
    {
        utf8_string_to_wchar_string(value->const_utf8_ptr_value, buffer, buffer_length, NULL);
        return true;
    }

    return false;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_cui_property_editor const g_const_utf8_ptr_property_editor; // "?g_const_utf8_ptr_property_editor@@3Us_cui_property_editor@@B"

