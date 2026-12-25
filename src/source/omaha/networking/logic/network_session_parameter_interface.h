#pragma once
#ifndef __NETWORK_SESSION_PARAMETER_INTERFACE_H__
#define __NETWORK_SESSION_PARAMETER_INTERFACE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool network_squad_session_set_map(enum e_campaign_id campaign_id, enum e_map_id map_id, char const * scenario_path);
extern bool network_squad_session_set_campaign_difficulty(enum e_campaign_difficulty_level campaign_difficulty);

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_SESSION_PARAMETER_INTERFACE_H__

