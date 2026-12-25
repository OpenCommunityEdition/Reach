#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\cui_argb_color_property.cpp"

/* ---------- headers */

#include "interfacelib\cui_argb_color_property.h"
#include "omaha\cseries\cseries.h"
#include "omaha\math\color_math.h"
#include "omaha\text\static_wchar_string.h"

#include <stdlib.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool cui_argb_color_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length)
{
    c_static_wchar_string<30> string;
    argb_color colour;
    cui_property_value_get_argb_color(value, &colour);
    string.print(L"%.2f, %.2f, %.2f, %.2f", colour.alpha, colour.red, colour.green, colour.blue);
    return true;
}

bool cui_argb_color_property_from_string(wchar_t const * string, unsigned int string_length, struct s_cui_property_value * value)
{
    bool converted = false;
    argb_color colour;
    c_static_wchar_string<30> color_string;
    color_string.set(string);
    long first_separator = color_string.index_of(L",");
    long second_separator = color_string.next_index_of(L",", first_separator > 0 ? first_separator : 0);
    long third_index = color_string.next_index_of(L",", second_separator > 0 ? second_separator : 0);
    long length = color_string.length();
    if (first_separator != NONE && second_separator != NONE && third_index != NONE && length != NONE)
    {
        c_static_wchar_string<30> component;

        converted = converted && color_string.substring(0, first_separator, &component);
        component.trim();
        colour.alpha = static_cast<real>(_wtof(component.get_string()));

        converted = converted && color_string.substring(first_separator + 1, second_separator, &component);
        component.trim();
        colour.red = static_cast<real>(_wtof(component.get_string()));

        converted = converted && color_string.substring(second_separator + 1, third_index, &component);
        component.trim();
        colour.green = static_cast<real>(_wtof(component.get_string()));

        converted = converted && color_string.substring(third_index + 1, length, &component);
        component.trim();
        colour.blue = static_cast<real>(_wtof(component.get_string()));

        cui_property_value_set_argb_color(value, &colour);
        converted = true;
    }
    return converted;
}

bool argb_color_property_can_convert_from(enum e_cui_property_type type)
{
    return false;
}

bool argb_color_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination)
{
    return false;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_cui_property_editor const g_argb_color_property_editor; // "?g_argb_color_property_editor@@3Us_cui_property_editor@@B"
// public: static int const c_static_wchar_string<30>::k_buffer_size; // "?k_buffer_size@?$c_static_wchar_string@$0BO@@@2HB"
