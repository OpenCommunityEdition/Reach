#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_qword_property.cpp"

/* ---------- headers */

#include "interfacelib\cui_qword_property.h"
#include "interfacelib\cui_const_wchar_ptr_property.h"

#include <stdlib.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool qword_property_can_convert_from(enum e_cui_property_type type)
{
    bool result = false;

    switch (type)
    {
    case 1:
        result = true;
        break;
    }

    return result;
}

bool qword_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    bool result = false;

    switch (source->type)
    {
    case 1:
        cui_property_value_set_qword(destination, source->long_value);
        result = true;
        break;
    }

    return result;
}

bool qword_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    return _i64tow_s(value->qword_value, buffer, buffer_length, 16) == 0;
}

void cui_property_value_set_qword(struct s_cui_property_value * value, unsigned __int64 qword_value)
{
    cui_property_value_set(value, qword_value);
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_cui_property_editor const g_qword_property_editor; // "?g_qword_property_editor@@3Us_cui_property_editor@@B"

