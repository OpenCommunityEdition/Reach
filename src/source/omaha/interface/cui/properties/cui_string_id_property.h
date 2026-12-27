#ifndef __CUI_STRING_ID_PROPERTY_H__
#define __CUI_STRING_ID_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "interfacelib\cui_property_enum_table.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_string_id_property_enum_table : public c_cui_property_enum_table
{
public:
    struct s_entry
    {
        long string_id;
    };

    c_cui_string_id_property_enum_table(s_entry const * entries, unsigned int entry_count);
    virtual ~c_cui_string_id_property_enum_table();

    virtual bool get_entry(unsigned int index, s_cui_property_value * value,
        c_static_string<128> * name, char const ** display_name, char const ** description) const;

private:
    s_entry const * m_entries;
};

#ifndef __C_CUI_STRING_ID_DEFINED__
#define __C_CUI_STRING_ID_DEFINED__
class c_cui_string_id
{
public:
    c_cui_string_id(void);
    c_cui_string_id(long value);
    c_cui_string_id & operator=(long value);
    operator long(void) const;

private:
    long m_value;
};
#endif

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_cui_string_id value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_cui_string_id * out_value);
extern void cui_property_value_set_string_id(s_cui_property_value * property_value, long value);
extern bool cui_string_id_property_to_string(s_cui_property_value const * property_value, wchar_t * buffer, unsigned int buffer_size);
extern bool cui_string_id_property_from_string(wchar_t const * string, unsigned int length, s_cui_property_value * out_value);

/* ---------- globals */

extern c_cui_string_id_property_enum_table g_input_event_name_enum_table;

/* ---------- public code */



inline long cui_property_value_get_string_id(s_cui_property_value const * property_value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_string_id_property.h", 127);
    assert_decomp(property_value->type == _cui_property_type_string_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/cui/properties/cui_string_id_property.h", 128);
    return *reinterpret_cast<long const *>(&property_value->storage);
}

#endif // __CUI_STRING_ID_PROPERTY_H__

