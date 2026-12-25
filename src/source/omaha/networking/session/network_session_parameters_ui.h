#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_UI_H__
#define __NETWORK_SESSION_PARAMETERS_UI_H__

/* ---------- headers */

#include "omaha\networking\session\network_session_parameters.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;

/* ---------- prototypes */

extern void ui_game_mode_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool ui_game_mode_decode_function(c_bitstream * packet, void * update_message, long update_message_size);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_UI_H__
