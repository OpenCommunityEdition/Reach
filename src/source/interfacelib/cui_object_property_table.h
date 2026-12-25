#pragma once
#ifndef __CUI_OBJECT_PROPERTY_TABLE_H__
#define __CUI_OBJECT_PROPERTY_TABLE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_cui_object_property_table_entry
{
    long name; // string_id, the sort/search key
    char unknown4[0x18];
};

struct s_compare_entry_search
{
    static long compare(long name, s_cui_object_property_table_entry const * entry);
};

class c_cui_object_property_table
{
public:
    c_cui_object_property_table(c_cui_object_property_table * parent, s_cui_object_property_table_entry * entries, long entry_count);
    c_cui_object_property_table(s_cui_object_property_table_entry * entries, long entry_count);

    void initialize();
    long get_entry_count() const;
    s_cui_object_property_table_entry const * find_entry(long name, long * out_index) const;
    s_cui_object_property_table_entry const * get_entry(long index) const;

private:
    c_cui_object_property_table * m_parent;
    s_cui_object_property_table_entry * m_entries;
    long m_entry_count;
    bool m_initialized;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_OBJECT_PROPERTY_TABLE_H__
