#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_component_ptr_property.cpp"

/* ---------- headers */

#include "interfacelib\cui_component_ptr_property.h"
#include "interfacelib\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\cui_component.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool component_ptr_property_can_convert_from(enum e_cui_property_type type)
{
    return false;
}

bool component_ptr_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    return false;
}

bool component_ptr_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    bool result = false;

    if (value->component_ptr_value)
    {
        ascii_string_to_wchar_string(string_id_get_string_const(value->component_ptr_value->get_name()), buffer, buffer_length, NULL);
    }

    return result;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_cui_property_editor const g_component_ptr_property_editor; // "?g_component_ptr_property_editor@@3Us_cui_property_editor@@B"

