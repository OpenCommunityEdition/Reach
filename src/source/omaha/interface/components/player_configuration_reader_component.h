#pragma once
#ifndef __PLAYER_CONFIGURATION_READER_COMPONENT_H__
#define __PLAYER_CONFIGURATION_READER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\player_configuration_component_base.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_configuration_reader_component :
    public c_player_configuration_component_base
{
public:
    c_player_configuration_reader_component(void);

    void get_player_base_text_tint_color(argb_color * out_tint_color) const;
    void get_player_base_bitmap_tint_color(argb_color * out_tint_color) const;
    void get_player_team_text_tint_color(argb_color * out_tint_color) const;
    void get_player_team_bitmap_tint_color(argb_color * out_tint_color) const;
    void get_player_text_tint_color(argb_color * out_tint_color) const;
    void get_player_bitmap_tint_color(argb_color * out_tint_color) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);

    argb_color m_player_base_text_tint_color;
    argb_color m_player_base_bitmap_tint_color;
    argb_color m_player_team_text_tint_color;
    argb_color m_player_team_bitmap_tint_color;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_CONFIGURATION_READER_COMPONENT_H__

