#pragma once
#ifndef __CUI_CONST_WCHAR_PTR_PROPERTY_H__
#define __CUI_CONST_WCHAR_PTR_PROPERTY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_cui_property_type;

struct utf8;
class c_cui_component;

struct s_cui_property_value
{
    long type; // e_cui_property_type
    union
    {
        unsigned __int64 qword_value;
        wchar_t const * const_wchar_ptr_value;
        bool bool_value;
        long long_value;
        float real_value;
        utf8 const * const_utf8_ptr_value;
        c_cui_component * component_ptr_value;
        char const * const_char_ptr_value;
        long string_id_value;
        float argb_color_value[4]; // argb_color
    };
};

enum e_cui_property_type
{
    _cui_property_type_bool = 0,
    _cui_property_type_long = 1,
    _cui_property_type_real = 2,
    _cui_property_type_tag_reference = 5,
    _cui_property_type_string_id = 6,
    _cui_property_type_argb_color = 7,
};

/* ---------- prototypes */

extern bool const_wchar_ptr_property_can_convert_from(enum e_cui_property_type type);
extern bool const_wchar_ptr_property_convert_from(struct s_cui_property_value const * source, struct s_cui_property_value * destination);
extern bool const_wchar_ptr_property_to_string(struct s_cui_property_value const * value, wchar_t * buffer, unsigned int buffer_length);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_CONST_WCHAR_PTR_PROPERTY_H__
