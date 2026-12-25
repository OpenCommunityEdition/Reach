#pragma once
#ifndef __NETWORK_SESSION_PARAMETERS_FILM_H__
#define __NETWORK_SESSION_PARAMETERS_FILM_H__

/* ---------- headers */

#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

enum
{
    k_saved_film_category_bits = 4,
    k_saved_film_campaign_difficulty_bits = 2,
    k_saved_film_determinism_version_bits = 8,
    k_saved_film_controller_index_bits = 3
};

/* ---------- definitions */

class c_bitstream;

/* ---------- prototypes */

extern void saved_film_encode_function(c_bitstream * packet, void const * update_message, long update_message_size);
extern bool saved_film_decode_function(c_bitstream * packet, void * update_message, long update_message_size);
extern void saved_film_reference_encode(c_bitstream * packet, s_saved_film_reference const * reference);
extern void saved_film_reference_decode(c_bitstream * packet, s_saved_film_reference * reference);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETERS_FILM_H__
