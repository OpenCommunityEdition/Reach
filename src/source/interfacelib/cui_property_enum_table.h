#pragma once
#ifndef __CUI_PROPERTY_ENUM_TABLE_H__
#define __CUI_PROPERTY_ENUM_TABLE_H__

template<long k_maximum_count>
class c_static_string;
struct s_cui_property_value;

class c_cui_property_enum_table
{
public:
    c_cui_property_enum_table(unsigned int entry_count);
    virtual ~c_cui_property_enum_table();

    virtual bool get_entry(unsigned int index, s_cui_property_value * value,
        c_static_string<128> * name, char const ** display_name, char const ** description) const = 0;
    unsigned int get_entry_count() const;

private:
    unsigned int m_entry_count;
};

#endif // __CUI_PROPERTY_ENUM_TABLE_H__
