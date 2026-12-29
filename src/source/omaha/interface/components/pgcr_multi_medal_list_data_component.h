#pragma once
#ifndef __PGCR_MULTI_MEDAL_LIST_DATA_COMPONENT_H__
#define __PGCR_MULTI_MEDAL_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_configuration;
struct s_emblem_info;
struct s_player_identifier;

class c_pgcr_multi_medal_list_data_component :
    public c_cui_object_component
{
public:
    struct s_medal_record
    {
        unsigned char player_index;
        unsigned char medal_type;
        short medal_count;
        short medal_sprite_index;
    };

    c_pgcr_multi_medal_list_data_component(void);
    c_pgcr_multi_medal_list_data_component(c_pgcr_multi_medal_list_data_component const & other);

    long get_item_count(void) const { return m_item_count; }
    unsigned char get_medal_type(long item_index) const;
    wchar_t const * get_medal_name(long item_index) const;
    long get_medal_count(long item_index) const;
    long get_medal_sprite_index(long item_index) const;
    s_player_configuration const * get_player_configuration(long item_index) const;
    bool get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const;
    bool get_player_identifier(long item_index, s_player_identifier * out_player_identifier) const;
    void get_player_base_text_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_base_bitmap_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_team_text_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_team_bitmap_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_text_tint_color(long item_index, argb_color * out_tint_color) const;
    void get_player_bitmap_tint_color(long item_index, argb_color * out_tint_color) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    long add_item(s_medal_record const * record);

    s_static_array<s_medal_record, 3> m_items;
    s_static_array<c_static_wchar_string<1024>, 3> m_medal_names;
    s_static_array<argb_color, 3> m_player_base_text_tint_colors;
    s_static_array<argb_color, 3> m_player_base_bitmap_tint_colors;
    s_static_array<argb_color, 3> m_player_team_text_tint_colors;
    s_static_array<argb_color, 3> m_player_team_bitmap_tint_colors;
    long m_item_count;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_MULTI_MEDAL_LIST_DATA_COMPONENT_H__
