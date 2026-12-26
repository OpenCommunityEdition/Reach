#ifndef __CUI_STRING_ID_PROPERTY_H__
#define __CUI_STRING_ID_PROPERTY_H__
#pragma once

/* ---------- headers */

#include "interfacelib\cui_property_enum_table.h"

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

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_STRING_ID_PROPERTY_H__

