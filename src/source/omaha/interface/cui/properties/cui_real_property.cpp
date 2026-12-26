/* ---------- headers */

#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\cui_load.h"
#include "omaha\text\unicode.h"
#include "core\corelib\cseries\cseries_asserts.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\properties\\cui_real_property.cpp"

/* ---------- prototypes */

bool real_property_can_convert_from(e_cui_property_type type);
bool real_property_convert_from(s_cui_property_value const * property_value, s_cui_property_value * out_property_value);
bool real_property_to_string(s_cui_property_value const * property_value, wchar_t * buffer, unsigned int buffer_size);

/* ---------- globals */

s_cui_property_editor const g_real_property_editor =
{
    _cui_property_type_real,
    real_property_can_convert_from,
    real_property_convert_from,
    real_property_to_string
};

/* ---------- private code */

bool real_property_can_convert_from(e_cui_property_type type)
{
    bool result = false;
    switch (type)
    {
    case _cui_property_type_bool:
    case _cui_property_type_long:
    case _cui_property_type_string_id:
        result = true;
        break;
    }
    return result;
}

bool real_property_convert_from(s_cui_property_value const * property_value, s_cui_property_value * out_property_value)
{
    bool result = false;
    switch (property_value->type)
    {
    case _cui_property_type_bool:
        cui_property_value_set_real(out_property_value, property_value->bool_value ? 1.0f : 0.0f);
        result = true;
        break;

    case _cui_property_type_long:
        cui_property_value_set_real(out_property_value, static_cast<float>(property_value->long_value));
        result = true;
        break;

    case _cui_property_type_string_id:
        cui_property_value_set_real(out_property_value, static_cast<float>(property_value->string_id_value));
        result = true;
        break;
    }
    return result;
}

bool real_property_to_string(s_cui_property_value const * property_value, wchar_t * buffer, unsigned int buffer_size)
{
    assert_tag_debug_untracked_jul_11_2011(79, property_value->type == _cui_property_type_real);
    int length = usnzprintf(buffer, buffer_size, L"%f", property_value->real_value);
    return length > 0;
}

