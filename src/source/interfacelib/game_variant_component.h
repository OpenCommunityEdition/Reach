#pragma once
#ifndef __GAME_VARIANT_COMPONENT_H__
#define __GAME_VARIANT_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_variant.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\saved_games\content\content.h"

/* ---------- constants */

/* ---------- definitions */

struct s_owned_content_item
{
    s_owned_content_item(void);

    s_player_identifier owner; // 0x00
    s_content_item_platform_handle platform_handle; // 0x08
}; // 0x13C

class c_game_variant_component :
    public c_cui_object_component
{
public:
    c_game_variant_component(void);
    c_game_variant_component(c_game_variant_component const & other);

    c_game_variant const * get_variant(void) const;
    void set_variant(c_game_variant const * variant);
    s_owned_content_item const & get_owned_content_item(void) const;
    void set_owned_content_item(s_owned_content_item const & item);

private:
    c_game_variant m_game_variant; // 0x38
    s_owned_content_item m_owned_content_item; // 0xF83C
}; // 0xF978

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_VARIANT_COMPONENT_H__

