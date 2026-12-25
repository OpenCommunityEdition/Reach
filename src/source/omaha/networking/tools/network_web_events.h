#pragma once
#ifndef __NETWORK_WEB_EVENTS_H__
#define __NETWORK_WEB_EVENTS_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum
{
    k_network_web_event_major_version = 4,
    k_network_web_event_minor_version = 1,
    k_network_web_event_safety_begin = 'bnwe',
    k_network_web_event_safety_end = 'enwe',
    k_network_web_event_payload_size = 512,
    k_network_web_event_payload_local_cheater_detected_type = 'lche',
    k_network_web_event_payload_remote_cheater_detected_type = 'rche',
};

/* ---------- definitions */

struct s_network_web_event_player
{
    unsigned __int64 xuid;
    wchar_t name[16];
};

struct s_network_web_event_local_player
{
    e_controller_index controller_index;
    s_network_web_event_player player;
};

struct s_network_web_event_cheating_local_player
{
    s_network_web_event_local_player local_player;
    unsigned long cheat_flags;
};

struct s_network_web_event_cheating_remote_player
{
    unsigned __int64 machine_id;
    s_network_web_event_player remote_player;
    unsigned long cheat_flags;
};

struct s_network_web_event
{
    long safety_begin;
    short major_version;
    short minor_version;
    long build_number;
    long payload_type;
    unsigned char payload[k_network_web_event_payload_size];
    long safety_end;
};

#pragma pack(push, 4)
struct s_network_web_event_payload_local_cheater
{
    unsigned __int64 machine_id;
    long local_player_count;
    s_network_web_event_local_player local_players[k_number_of_controllers];
    s_network_web_event_cheating_local_player cheating_local_player;
    e_map_id map_id;
    e_language language;
};

struct s_network_web_event_payload_remote_cheater
{
    unsigned __int64 machine_id;
    unsigned __int64 game_instance;
    long local_player_count;
    s_network_web_event_local_player local_players[k_number_of_controllers];
    s_network_web_event_cheating_remote_player cheating_remote_player;
};
#pragma pack(pop)

/* ---------- prototypes */

extern bool network_web_event_report_local_cheater(
    s_network_web_event_cheating_local_player const * cheating_local_player,
    s_network_web_event_local_player const * local_players,
    long local_player_count,
    e_map_id map_id,
    e_language language);

extern bool network_web_event_report_remote_cheater(
    unsigned __int64 game_instance,
    s_network_web_event_cheating_remote_player const * cheating_remote_player,
    s_network_web_event_local_player const * local_players,
    long local_player_count);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_WEB_EVENTS_H__
