#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_const_char_ptr_property.cpp"

/* ---------- headers */

#include "interfacelib\cui_const_char_ptr_property.h"
#include "interfacelib\cui_const_wchar_ptr_property.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool const_char_ptr_property_can_convert_from(enum e_cui_property_type type)
{
    return false;
}

bool const_char_ptr_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    return false;
}

bool const_char_ptr_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    bool result = false;

    if (value->const_char_ptr_value && buffer)
    {
        char const * source = value->const_char_ptr_value;
        wchar_t * destination = buffer;
        wchar_t * destination_end = buffer + buffer_length - 1;

        while (*source && destination < destination_end)
        {
            *destination = (unsigned char)*source;
            destination++;
            source++;
        }

        *destination = 0;
        result = true;
    }

    return result;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_cui_property_editor const g_const_char_ptr_property_editor; // "?g_const_char_ptr_property_editor@@3Us_cui_property_editor@@B"

