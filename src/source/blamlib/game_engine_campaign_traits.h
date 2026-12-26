#pragma once
#ifndef __GAME_ENGINE_CAMPAIGN_TRAITS_H__
#define __GAME_ENGINE_CAMPAIGN_TRAITS_H__

/* ---------- headers */

#include "omaha\game\game_engine_traits.h"
#include "omaha\game\game_engine_variant.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_engine_campaign_variant_definition :
    s_game_engine_base_variant_definition
{
};

class c_game_engine_campaign_variant :
    public c_game_engine_base_variant
{
public:
    c_game_engine_campaign_variant(void)
    {
    }

    virtual void initialize(void);

    virtual bool can_be_cast_to(e_game_engine_type game_engine_type, void const ** out_variant) const
    {
        *out_variant = game_engine_type == _game_engine_type_campaign ? this : NULL;
        return *out_variant != NULL;
    }

    void set(s_game_engine_campaign_variant_definition const * definition);
}; // 0x734

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_ENGINE_CAMPAIGN_TRAITS_H__
