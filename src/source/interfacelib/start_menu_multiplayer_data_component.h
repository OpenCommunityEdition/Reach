#pragma once
#ifndef __START_MENU_MULTIPLAYER_DATA_COMPONENT_H__
#define __START_MENU_MULTIPLAYER_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_start_menu_multiplayer_data_component : public c_cui_object_component
{
public:
    c_start_menu_multiplayer_data_component(void);
    c_start_menu_multiplayer_data_component(c_start_menu_multiplayer_data_component const & other);

    long get_map_id(void) const;
    wchar_t const * get_map_name(void) const;
    wchar_t const * get_map_description(void) const;
    wchar_t const * get_game_variant_base_name(void) const;
    wchar_t const * get_game_variant_name(void) const;
    wchar_t const * get_game_variant_description(void) const;
    long get_game_variant_icon_index(void) const;
    wchar_t const * get_game_variant_display_name(void) const;
    wchar_t const * get_game_variant_display_description(void) const;
    wchar_t const * get_map_variant_display_name(void) const;
    wchar_t const * get_map_variant_display_description(void) const;
    bool is_paused(void) const;
    c_cui_string_id get_pause_state(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_map_id m_map_id;
    c_static_wchar_string<32> m_map_name;
    c_static_wchar_string<128> m_map_description;
    c_static_wchar_string<1024> m_game_variant_base_name;
    c_static_wchar_string<1024> m_game_variant_name;
    c_static_wchar_string<1024> m_game_variant_description;
    long m_game_variant_icon_index;
    c_static_wchar_string<1024> m_game_variant_display_name;
    c_static_wchar_string<1024> m_game_variant_display_description;
    c_static_wchar_string<128> m_map_variant_display_name;
    c_static_wchar_string<128> m_map_variant_display_description;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __START_MENU_MULTIPLAYER_DATA_COMPONENT_H__

