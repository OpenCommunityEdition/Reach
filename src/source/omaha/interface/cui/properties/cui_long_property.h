#ifndef __CUI_LONG_PROPERTY_H__
#define __CUI_LONG_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\cui_property_enum_table.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_long_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_long_property_enum_table : public c_cui_property_enum_table
{
public:
    struct s_entry
    {
        long value;
        long name;
    };

    c_cui_long_property_enum_table(s_entry const * entries, unsigned int entry_count);
    virtual ~c_cui_long_property_enum_table();

    virtual bool get_entry(unsigned int index, s_cui_property_value * value,
        c_static_string<128> * name, char const ** display_name, char const ** description) const;
    bool get_name(long value, long * name) const;

private:
    s_entry const * m_entries;
};

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, long value);
extern long cui_property_value_get_long(s_cui_property_value const * property_value);
extern void cui_property_value_set_long(s_cui_property_value * property_value, long value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, long * out_value);

extern void cui_property_value_set(s_cui_property_value * property_value, char value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, char * out_value);

extern void cui_property_value_set(s_cui_property_value * property_value, unsigned char value);

/* ---------- globals */

/* ---------- public code */

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_enum<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> * out_enum_value)
{
    assert_tag_debug_untracked_jul_11_2011(269, property_value);
    assert_tag_debug_untracked_jul_11_2011(270, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(271, out_enum_value);
    *out_enum_value = static_cast<t_enum>(*reinterpret_cast<long const *>(property_value->storage));
    return out_enum_value->in_range();
}

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
void cui_property_value_set(
    s_cui_property_value * property_value,
    c_enum<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> const & enum_value)
{
    assert_tag_debug_untracked_jul_11_2011(282, property_value);
    property_value->type = _cui_property_type_long;
    *reinterpret_cast<long *>(property_value->storage) = enum_value;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> * out_flags_value)
{
    assert_tag_debug_untracked_jul_11_2011(293, property_value);
    assert_tag_debug_untracked_jul_11_2011(294, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(295, out_flags_value);
    t_storage raw_value = static_cast<t_storage>(property_value->long_value);
    bool is_valid = reinterpret_cast<c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> const *>(&raw_value)->valid();
    if (is_valid)
    {
        out_flags_value->set_unsafe(raw_value);
    }
    return is_valid;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_flags<t_enum, t_storage, k_max, t_string_resolver> * out_flags_value)
{
    assert_tag_debug_untracked_jul_11_2011(326, property_value);
    assert_tag_debug_untracked_jul_11_2011(327, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(328, out_flags_value);
    t_storage raw_value = static_cast<t_storage>(property_value->long_value);
    bool is_valid = reinterpret_cast<c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> const *>(&raw_value)->valid();
    if (is_valid)
    {
        out_flags_value->set_unsafe(raw_value);
    }
    return is_valid;
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void cui_property_value_set(
    s_cui_property_value * property_value,
    c_flags_no_init<t_enum, t_storage, k_max, t_string_resolver> const & flags_value)
{
    assert_tag_debug_untracked_jul_11_2011(315, property_value);
    property_value->type = _cui_property_type_long;
    *reinterpret_cast<long *>(property_value->storage) = flags_value.get_unsafe();
}

template<typename t_enum, typename t_storage, t_storage k_max, typename t_string_resolver>
void cui_property_value_set(
    s_cui_property_value * property_value,
    c_flags<t_enum, t_storage, k_max, t_string_resolver> const & flags_value)
{
    assert_tag_debug_untracked_jul_11_2011(315, property_value);
    property_value->type = _cui_property_type_long;
    *reinterpret_cast<long *>(property_value->storage) = flags_value.get_unsafe();
}

extern void cui_property_value_set(s_cui_property_value * property_value, short value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, short * out_value);
extern void cui_property_value_set(s_cui_property_value * property_value, unsigned long value);

inline void cui_property_value_set(s_cui_property_value * property_value, char value)
{
    assert_tag_debug_untracked_jul_11_2011(124, property_value);
    property_value->type = _cui_property_type_long;
    *reinterpret_cast<long *>(property_value->storage) = value;
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, char * out_char_value)
{
    assert_tag_debug_untracked_jul_11_2011(112, property_value);
    assert_tag_debug_untracked_jul_11_2011(113, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(114, out_char_value);
    *out_char_value = static_cast<char>(property_value->long_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, unsigned char value)
{
    assert_tag_debug_untracked_jul_11_2011(234, property_value);
    property_value->type = _cui_property_type_long;
    property_value->long_value = value;
}

inline void cui_property_value_set(s_cui_property_value * property_value, short value)
{
    assert_tag_debug_untracked_jul_11_2011(168, property_value);
    property_value->type = _cui_property_type_long;
    *reinterpret_cast<long *>(property_value->storage) = value;
}


inline bool cui_property_value_get(s_cui_property_value const * property_value, short * out_short_value)
{
    assert_tag_debug_untracked_jul_11_2011(156, property_value);
    assert_tag_debug_untracked_jul_11_2011(157, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(158, out_short_value);
    *out_short_value = static_cast<short>(property_value->long_value);
    return true;
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, unsigned short * out_unsigned_short_value)
{
    assert_tag_debug_untracked_jul_11_2011(200, property_value);
    assert_tag_debug_untracked_jul_11_2011(201, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(202, out_unsigned_short_value);
    *out_unsigned_short_value = static_cast<unsigned short>(property_value->long_value);
    return true;
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, unsigned long * out_dword_value)
{
    assert_tag_debug_untracked_jul_11_2011(178, property_value);
    assert_tag_debug_untracked_jul_11_2011(179, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(180, out_dword_value);
    *out_dword_value = static_cast<unsigned long>(property_value->long_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, unsigned short value)
{
    assert_tag_debug_untracked_jul_11_2011(212, property_value);
    property_value->type = _cui_property_type_long;
    property_value->long_value = value;
}

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
void cui_property_value_set(
    s_cui_property_value * property_value,
    c_enum_no_init<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> const & enum_value)
{
    assert_tag_debug_untracked_jul_11_2011(258, property_value);
    property_value->type = _cui_property_type_long;
    *reinterpret_cast<long *>(property_value->storage) = enum_value;
}


template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_enum_no_init<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> * out_enum_value)
{
    assert_tag_debug_untracked_jul_11_2011(245, property_value);
    assert_tag_debug_untracked_jul_11_2011(246, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(247, out_enum_value);
    *out_enum_value = static_cast<t_enum>(property_value->long_value);
    return out_enum_value->in_range();
}

template<typename t_enum, typename t_storage, t_storage k_min, t_storage k_max_plus_one, typename t_string_resolver>
void cui_property_value_set(
    s_cui_property_value * property_value,
    c_enum_no_init<t_enum, t_storage, k_min, k_max_plus_one, t_string_resolver> const & enum_value);

inline bool cui_property_value_get(s_cui_property_value const * property_value, long * out_long_value)
{
    assert_tag_debug_untracked_jul_11_2011(134, property_value);
    assert_tag_debug_untracked_jul_11_2011(135, property_value->type == _cui_property_type_long);
    assert_tag_debug_untracked_jul_11_2011(136, out_long_value);
    *out_long_value = property_value->long_value;
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, long value)
{
    assert_tag_debug_untracked_jul_11_2011(146, property_value);
    property_value->type = _cui_property_type_long;
    property_value->long_value = value;
}

inline void cui_property_value_set(s_cui_property_value * property_value, unsigned long value)
{
    assert_tag_debug_untracked_jul_11_2011(190, property_value);
    property_value->type = _cui_property_type_long;
    property_value->long_value = static_cast<long>(value);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __CUI_LONG_PROPERTY_H__

