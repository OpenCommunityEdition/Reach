#pragma once
#ifndef __C_CONTROLLER_H__
#define __C_CONTROLLER_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\c_player_profile.h"

/* ---------- constants */

/* ---------- definitions */

class c_controller_interface
{
public:
    bool in_use(void) const;
    bool is_signed_in_to_live(void) const;
    unsigned __int64 const get_player_xuid(void) const;
    wchar_t const * get_display_name(void) const;
};

/* ---------- prototypes */

extern c_controller_interface * controller_get(e_controller_index controller_index);
extern e_controller_index get_controller_index_from_xuid(unsigned __int64 player_xuid);

/* ---------- globals */

/* ---------- public code */

#endif // __C_CONTROLLER_H__

