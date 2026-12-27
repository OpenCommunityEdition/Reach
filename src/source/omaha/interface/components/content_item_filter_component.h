#pragma once
#ifndef __CONTENT_ITEM_FILTER_COMPONENT_H__
#define __CONTENT_ITEM_FILTER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

struct s_content_item_mini_metadata;

class c_content_item_filter_component :
    public c_content_item_data_component_base
{
protected:
    c_content_item_filter_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    bool filter_mini_metadata(s_content_item_mini_metadata const * mini_metadata) const;

public:
    virtual ~c_content_item_filter_component(void);

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver> get_filter_content_item_category(void) const;
    void set_filter_content_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver> category);

    c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count, s_default_enum_string_resolver> get_filter_activity(void) const;
    void set_filter_activity(c_enum<e_gui_game_mode, char, k_gui_game_mode_none, k_gui_game_mode_count, s_default_enum_string_resolver> activity);

    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> get_filter_game_engine_type(void) const;
    void set_filter_game_engine_type(c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> game_engine_type);

    long get_filter_map_id(void) const;
    void set_filter_map_id(long map_id);

    char get_filter_megalo_category_index(void) const;
    void set_filter_megalo_category_index(char megalo_category_index);

private:
    e_content_item_category m_filter_content_item_category; // 0x38
    e_gui_game_mode m_filter_activity;                      // 0x3C
    e_game_engine_type m_filter_game_engine_type;           // 0x40
    long m_filter_map_id;                                   // 0x44
    char m_filter_megalo_category_index;                    // 0x48
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_ITEM_FILTER_COMPONENT_H__

