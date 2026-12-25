#pragma once
#ifndef __MULTIPLAYER_GAME_HOPPER_H__
#define __MULTIPLAYER_GAME_HOPPER_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"

/* ---------- constants */

/* ---------- definitions */

enum e_network_file_load_status;
enum e_session_game_start_error;
class c_network_session_membership;

struct s_game_hopper_custom_category
{
    unsigned short category_identifier;
    utf8 name[32];
    unsigned short category_image_index;
    utf8 description[32];
};

/* ---------- prototypes */

extern e_network_file_load_status multiplayer_game_hopper_catalog_load_status(void);
extern s_game_hopper_custom_category const * multiplayer_game_hopper_get_category_from_index(long category_index);
extern unsigned short multiplayer_game_hopper_get_current_hopper_identifier(void);
extern unsigned short multiplayer_game_hopper_get_hopper_identifier(long hopper_index);
extern bool multiplayer_game_hopper_is_hopper_visible(unsigned short hopper_identifier, c_network_session_membership const * session_membership);
extern bool multiplayer_game_hopper_set_active_hopper_and_request_game_set(
    unsigned short hopper_identifier,
    bool a2,
    bool a3,
    unsigned char hopper_equivalency_id,
    c_network_session_membership const * session_membership);
extern c_hopper_configuration const * multiplayer_game_hoppers_get_current_hopper_configuration_unsafe(void);
extern c_hopper_configuration const * multiplayer_game_hoppers_get_hopper_configuration(unsigned short hopper_identifier);
extern e_session_game_start_error multiplayer_game_is_playable(
    unsigned short hopper_identifier,
    bool is_live,
    bool is_matchmaking,
    c_network_session_membership const * session_membership,
    c_flags<long, unsigned long, 16> * out_player_error_mask);

extern utf8 const * multiplayer_game_hopper_get_description(unsigned short hopper_identifier);
extern void multiplayer_game_hopper_initialize(void);
extern void multiplayer_game_hopper_dispose(void);
extern void multiplayer_game_hopper_update(void);

/* ---------- globals */

/* ---------- public code */

#endif // __MULTIPLAYER_GAME_HOPPER_H__
