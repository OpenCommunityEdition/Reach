#pragma once
#ifndef __EMBLEM_INFO_COMPONENT_BASE_H__
#define __EMBLEM_INFO_COMPONENT_BASE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\objects\emblems.h"

/* ---------- constants */

/* ---------- definitions */

class c_emblem_info_component_base :
    public c_cui_object_component
{
public:
    c_emblem_info_component_base(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    s_emblem_info get_emblem_info(void) const;
    void set_emblem_info(s_emblem_info const & emblem_info);

    void get_primary_emblem_color(argb_color * out_color) const;
    c_emblem_player_color_index get_primary_emblem_color_index(void) const;
    void set_primary_emblem_color_index(c_emblem_player_color_index color_index);

    void get_secondary_emblem_color(argb_color * out_color) const;
    c_emblem_player_color_index get_secondary_emblem_color_index(void) const;
    void set_secondary_emblem_color_index(c_emblem_player_color_index color_index);

    void get_background_emblem_color(argb_color * out_color) const;
    c_emblem_player_color_index get_background_emblem_color_index(void) const;
    void set_background_emblem_color_index(c_emblem_player_color_index color_index);

    c_emblem_info_flags get_emblem_flags(void) const;
    void set_emblem_flags(c_emblem_info_flags flags);

    long get_foreground_emblem_index(void) const;
    void set_foreground_emblem_index(long index);

    long get_background_emblem_index(void) const;
    void set_background_emblem_index(long index);

    bool get_foreground_toggle(void) const;
    void set_foreground_toggle(bool enabled);

    bool get_flip_foreground(void) const;
    void set_flip_foreground(bool enabled);

    bool get_flip_background(void) const;
    void set_flip_background(bool enabled);

protected:
    s_emblem_info m_emblem_info;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __EMBLEM_INFO_COMPONENT_BASE_H__
