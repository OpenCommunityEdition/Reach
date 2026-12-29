#ifndef __FORGE_MENUS_H__
#define __FORGE_MENUS_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_long_property_enum_table;
class c_forge_pipe;
class c_forge_menu_item_action_base;
class c_forge_menu_item_spinner_base;

class c_forge_menu_item_base
{
public:
    enum e_forge_menu_item_type
    {
        _forge_menu_item_type_submenu = 0,
        _forge_menu_item_type_action = 1,
        _forge_menu_item_type_spinner = 2,
        k_forge_menu_item_type_count = 3,
    };

    virtual e_forge_menu_item_type get_type(void) const = 0;
    virtual long get_name(void) const = 0;
    virtual long get_description(void) const = 0;
    virtual bool get_enabled(void) const;
    virtual bool has_stats(void) const;
    virtual long get_stat_cost(void) const;
    virtual long get_stat_count_current(void) const;
    virtual long get_stat_count_min(void) const;
    virtual long get_stat_count_max(void) const;
    virtual long get_stat_count_remaining(void) const;
    virtual c_forge_menu_item_action_base * get_as_action(void);
    virtual c_forge_menu_item_spinner_base * get_as_spinner(void);
};

class c_forge_menu_item_action_base :
    public c_forge_menu_item_base
{
public:
    virtual long get_dialog_name(void) const;
    virtual void do_action(c_forge_pipe * pipe) = 0;
};

class c_forge_menu_value_list_base
{
public:
    enum e_forge_menu_value_type
    {
        _forge_menu_value_type_string = 0,
        _forge_menu_value_type_string_id = 1,
        _forge_menu_value_type_value = 2,
        _forge_menu_value_type_real = 3,
        k_forge_menu_value_type_count = 4,
    };

    virtual long get_value_count(void) const = 0;
    virtual bool get_needs_to_reset(void) const = 0;
    virtual e_forge_menu_value_type get_display_property_type(long value_index) const = 0;
    virtual char const * get_display_name_string(long value_index);
    virtual long get_display_name_string_id(long value_index);
    virtual long get_display_value(long value_index) const;
    virtual float get_display_real(long value_index) const;
};

class c_forge_menu_item_spinner_base :
    public c_forge_menu_item_base
{
public:
    virtual c_forge_menu_value_list_base * get_value_list(void) const;
    virtual long get_item_value_index(void) const = 0;
    virtual void set_item_value_by_index(long value_index) = 0;
    virtual bool get_needs_to_reset(void) const = 0;
};

class c_forge_menu_base
{
public:
    c_forge_menu_base(long menu_name);

    virtual long get_name(void) const;
    virtual long get_item_count(void) const = 0;
    virtual c_forge_menu_item_base * get_item(long item_index) const = 0;
    virtual void update(void);

protected:
    long m_name;
};

template<long k_max_item_count>
class c_forge_menu_fixed_size_base :
    public c_forge_menu_base
{
public:
    c_forge_menu_fixed_size_base(long menu_name) :
        c_forge_menu_base(menu_name),
        m_item_count(0),
        m_owns_items(false)
    {
    }

    ~c_forge_menu_fixed_size_base(void)
    {
        remove_all_menu_items();
    }

    virtual long get_item_count(void) const
    {
        return m_item_count;
    }

    virtual c_forge_menu_item_base * get_item(long item_index) const
    {
        return (item_index >= 0 && item_index < m_item_count) ? m_items[item_index] : 0;
    }

    void add_menu_item(c_forge_menu_item_base * item);

    void remove_all_menu_items(void)
    {
        if (m_owns_items)
        {
            for (long item_index = 0; item_index < m_item_count; item_index++)
            {
                if (m_items[item_index] != 0)
                {
                    ui_track_delete(m_items[item_index]);
                    m_items[item_index] = 0;
                }
            }
        }
        m_item_count = 0;
    }

protected:
    s_static_array<c_forge_menu_item_base *, k_max_item_count> m_items;
    long m_item_count;
    bool m_owns_items;
};

class c_forge_menu_object_variants :
    public c_forge_menu_fixed_size_base<32>
{
public:
    c_forge_menu_object_variants(long menu_name);

    void set_player_index(long player_index);
    void refresh(void);

private:
    long m_player_index;
    long m_palette_index;
    long m_entry_index;
};

class c_forge_menu_object_entries :
    public c_forge_menu_fixed_size_base<256>
{
public:
    c_forge_menu_object_entries(long menu_name, c_forge_menu_object_variants * variants_menu);

    void set_player_index(long player_index);
    void refresh(void);

private:
    c_forge_menu_object_variants * m_variants_menu;
    long m_player_index;
    long m_palette_index;
};

class c_forge_menu_object_palettes :
    public c_forge_menu_fixed_size_base<16>
{
public:
    c_forge_menu_object_palettes(long menu_name, c_forge_menu_object_entries * entries_menu);

    void set_player_index(long player_index);
    void refresh(void);

private:
    c_forge_menu_object_entries * m_entries_menu;
    long m_player_index;
};

class c_forge_menu_object_properties :
    public c_forge_menu_fixed_size_base<20>
{
public:
    c_forge_menu_object_properties(long menu_name, c_forge_menu_base * advanced_menu);

    void set_player_index(long player_index);
    void set_object_index(long object_index);
    void refresh(void);

private:
    long m_player_index;
    long m_object_index;
    unsigned char m_properties_storage[0x3C4 - 0x68];
};

class c_forge_menu_object_properties_advanced :
    public c_forge_menu_fixed_size_base<20>
{
public:
    c_forge_menu_object_properties_advanced(long menu_name);

    void set_player_index(long player_index);
    void set_object_index(long object_index);
    void refresh(void);

private:
    long m_player_index;
    long m_object_index;
    unsigned char m_properties_storage[0x3C0 - 0x68];
};

class c_forge_menu_tools :
    public c_forge_menu_fixed_size_base<8>
{
public:
    c_forge_menu_tools(long menu_name, c_forge_menu_base * position_edit_menu);

    void set_player_index(long player_index);
    void set_object_index(long object_index);
    void refresh(void);

private:
    long m_player_index;
    long m_object_index;
    unsigned char m_value_list_storage[0xE0 - 0x38];
};

class c_forge_menu_position_edit :
    public c_forge_menu_fixed_size_base<6>
{
public:
    c_forge_menu_position_edit(long menu_name);

    void set_player_index(long player_index);
    void set_object_index(long object_index);
    void refresh(void);

private:
    long m_player_index;
    long m_object_index;
    unsigned char m_value_list_storage[0x158 - 0x30];
};

/* ---------- prototypes */

extern void forge_load_forge(enum e_controller_index controller_index, long screen_name);

/* ---------- globals */

extern c_cui_long_property_enum_table g_forge_menu_item_type_enum_table;
extern c_cui_long_property_enum_table g_forge_menu_value_type_enum_table;

/* ---------- public code */

#endif // __FORGE_MENUS_H__

