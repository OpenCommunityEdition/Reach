#pragma once
#ifndef __CUI_PROPERTY_EDITOR_H__
#define __CUI_PROPERTY_EDITOR_H__

/* ---------- headers */

/* ---------- constants */

enum e_cui_property_type
{
    _cui_property_type_bool = 0,
    _cui_property_type_long = 1,
    _cui_property_type_real = 2,
    _cui_property_type_const_wchar_ptr = 3,
    _cui_property_type_component_ptr = 4,
    _cui_property_type_tag_reference = 5,
    _cui_property_type_string_id = 6,
    _cui_property_type_argb_color = 7,
    _cui_property_type_qword = 8,
    _cui_property_type_player_configuration_ptr = 9,
    _cui_property_type_emblem_info = 10,
    _cui_property_type_player_identifier = 11,
    _cui_property_type_const_char_ptr = 12,
    _cui_property_type_const_utf8_ptr = 13,
    k_cui_property_type_count,
};

#include "omaha\math\color_math.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- definitions */

class c_cui_component;

struct s_cui_property_value
{
    e_cui_property_type type;
    union
    {
        unsigned __int64 qword_value;
        bool bool_value;
        long long_value;
        float real_value;
        long string_id_value;
        unsigned char storage[16];
        c_cui_component * component_ptr_value;
        s_tag_reference tag_reference_value;
        argb_color argb_color_value;
    };
};

struct s_cui_property_editor
{
    e_cui_property_type type;
    bool (*can_convert_from)(e_cui_property_type);
    bool (*convert_from)(s_cui_property_value const *, s_cui_property_value *);
    bool (*to_string)(s_cui_property_value const *, wchar_t *, unsigned int);
};

/* ---------- prototypes */

void cui_property_editors_initialize(void);
s_cui_property_editor const * cui_property_editor_get(e_cui_property_type property_type);
bool cui_property_editor_can_convert(e_cui_property_type from_type, e_cui_property_type to_type);
bool cui_property_editor_convert(s_cui_property_value const * property_value, e_cui_property_type target_type, s_cui_property_value * out_property_value);
bool cui_property_editor_to_string(s_cui_property_value const * property_value, wchar_t * buffer, unsigned int buffer_size);
bool cui_property_editor_from_string(wchar_t const * string, unsigned int length, e_cui_property_type property_type, s_cui_property_value * out_value);

/* ---------- globals */

extern s_cui_property_editor const g_bool_property_editor;
extern s_cui_property_editor const g_long_property_editor;
extern s_cui_property_editor const g_real_property_editor;
extern s_cui_property_editor const g_qword_property_editor;
extern s_cui_property_editor const g_const_wchar_ptr_property_editor;
extern s_cui_property_editor const g_const_char_ptr_property_editor;
extern s_cui_property_editor const g_const_utf8_ptr_property_editor;
extern s_cui_property_editor const g_component_ptr_property_editor;
extern s_cui_property_editor const g_tag_reference_property_editor;
extern s_cui_property_editor const g_string_id_property_editor;
extern s_cui_property_editor const g_argb_color_property_editor;
extern s_cui_property_editor const g_player_configuration_ptr_property_editor;
extern s_cui_property_editor const g_emblem_info_property_editor;
extern s_cui_property_editor const g_player_identifier_property_editor;

/* ---------- public code */

#endif // __CUI_PROPERTY_EDITOR_H__
