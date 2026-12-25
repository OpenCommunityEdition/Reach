#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_bool_property.cpp"

/* ---------- headers */

#include "interfacelib\cui_bool_property.h"
#include "omaha\tag_files\string_ids.h"
#include "interfacelib\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool bool_property_can_convert_from(enum e_cui_property_type type)
{
    bool result = false;

    switch (type)
    {
    case _cui_property_type_long:
    case _cui_property_type_real:
    case _cui_property_type_string_id:
        result = true;
        break;
    }

    return result;
}

bool bool_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    bool result = false;

    switch (source->type)
    {
    case _cui_property_type_long:
        cui_property_value_set_bool(destination, source->long_value != 0);
        result = true;
        break;
    case _cui_property_type_real:
        cui_property_value_set_bool(destination, source->real_value != 0.0f);
        result = true;
        break;
    case _cui_property_type_string_id:
        cui_property_value_set_bool(destination, source->string_id_value != k_string_id_invalid && source->string_id_value != 0);
        result = true;
        break;
    }

    return result;
}

bool bool_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    ustrnzcpy(buffer, value->bool_value ? L"true" : L"false", buffer_length);

    return true;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_cui_property_editor const g_bool_property_editor; // "?g_bool_property_editor@@3Us_cui_property_editor@@B"
