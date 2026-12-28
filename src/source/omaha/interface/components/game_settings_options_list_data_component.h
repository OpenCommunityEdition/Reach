#pragma once
#ifndef __GAME_SETTINGS_OPTIONS_LIST_DATA_COMPONENT_H__
#define __GAME_SETTINGS_OPTIONS_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_multiplayer_game_settings_group.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_screen_pipe_component;

enum e_variant_setting_entry_type
{
    _variant_setting_entry_type_none = 0,
    _variant_setting_entry_type_submenu = 1,
    _variant_setting_entry_type_player_traits = 2,
    _variant_setting_entry_type_trait_template = 3,
    _variant_setting_entry_type_option = 4,
};

enum e_text_value_pair_parameter_type
{
    _text_value_pair_parameter_type_integer = 0,
    _text_value_pair_parameter_type_string_id = 1,
};

struct s_variant_setting_entry
{
    s_game_variant_category_block const * category_block;
    e_variant_setting_entry_type type;
    short option_id;
    bool is_default;
    bool enabled;
    union
    {
        s_multiplayer_variant_settings_interface_definition const * settings_definition;
        s_text_value_pair_definition const * value_pair_definition;
    };
    s_variant_setting_edit_reference const * edit_reference;
};

class c_game_settings_options_list_data_component :
    public c_cui_object_component
{
public:
    enum e_item_type
    {
        _item_type_submenu = 0,
        _item_type_submenu_with_player_traits = 1,
        _item_type_option = 2,
        k_item_type_count = 3,
    };

    typedef c_enum<e_item_type, unsigned char, _item_type_submenu, k_item_type_count, s_default_enum_string_resolver> t_item_type_enum;
    typedef c_enum<e_controller_index, short, k_no_controller, 255, s_default_enum_string_resolver> t_controller_index_enum;

    static long const k_max_item_count = 16;

    struct s_item
    {
        e_item_type type;
        long action;
        e_game_engine_category submenu_category;
        e_game_engine_category template_category;
        long name;
        long description;
        short option_id;
        bool is_default;
        bool enabled;
    };

    struct s_custom_trait_text
    {
        c_static_wchar_string<256> name;
        c_static_wchar_string<256> description;
    };

    c_game_settings_options_list_data_component(void);
    c_game_settings_options_list_data_component(c_game_settings_options_list_data_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);
    c_screen_pipe_component * get_pipe_component(void) const;
    void set_pipe_component(c_screen_pipe_component * pipe_component);
    long get_current_submenu_category(void) const;
    void set_current_submenu_category(long submenu_category);
    long get_current_template_category(void) const;
    void set_current_template_category(long template_category);
    c_cui_string_id get_current_menu_name(void) const;
    c_cui_string_id get_breadcrumb_delimiter_text_id(void) const;
    void set_breadcrumb_delimiter_text_id(c_cui_string_id text_id);
    c_cui_string_id get_default_breadcrumb_text_id(void) const;
    void set_default_breadcrumb_text_id(c_cui_string_id text_id);
    c_cui_string_id get_base_breadcrumb_text_id(void) const;
    void set_base_breadcrumb_text_id(c_cui_string_id text_id);
    wchar_t const * get_breadcrumb_text(void) const;
    wchar_t const * get_megalo_custom_trait_name_1(void) const;
    wchar_t const * get_megalo_custom_trait_description_1(void) const;
    wchar_t const * get_megalo_custom_trait_name_2(void) const;
    wchar_t const * get_megalo_custom_trait_description_2(void) const;
    wchar_t const * get_megalo_custom_trait_name_3(void) const;
    wchar_t const * get_megalo_custom_trait_description_3(void) const;
    wchar_t const * get_megalo_custom_trait_name_4(void) const;
    wchar_t const * get_megalo_custom_trait_description_4(void) const;
    long get_item_count(void) const;
    t_item_type_enum get_item_type(long element_index) const;
    c_cui_string_id get_item_action(long element_index) const;
    long get_item_submenu_category(long element_index) const;
    long get_item_template_category(long element_index) const;
    c_cui_string_id get_item_name(long element_index) const;
    c_cui_string_id get_item_description(long element_index) const;
    long get_item_option_id(long element_index) const;
    bool get_item_is_default(long element_index) const;
    bool get_item_enabled(long element_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void add_breadcrumb(c_cui_update_context * update_context, long text_id, wchar_t const * delimiter);
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_item(
        e_item_type type,
        long action,
        e_game_engine_category submenu_category,
        e_game_engine_category template_category,
        long name,
        long description,
        short option_id,
        bool is_default,
        bool enabled);

    unsigned long m_item_count;
    s_item m_items[k_max_item_count];
    s_custom_trait_text m_custom_trait_text[4];
    long m_current_submenu_category;
    long m_current_template_category;
    long m_current_menu_name;
    long m_breadcrumb_delimiter_text_id;
    long m_default_breadcrumb_text_id;
    long m_base_breadcrumb_text_id;
    c_static_wchar_string<1024> m_breadcrumb_text;
    e_controller_index m_driving_controller_index;
    c_screen_pipe_component * m_pipe_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_SETTINGS_OPTIONS_LIST_DATA_COMPONENT_H__

