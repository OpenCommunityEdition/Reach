#pragma once
#ifndef __INCIDENT_HANDLER_H__
#define __INCIDENT_HANDLER_H__

/* ---------- headers */

#include "omaha\game\incidents\incident.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern bool handle_incident_would_produce_response(long incident_name, long player_index);
extern void incident_award_heat(long player_index, long heat_award);
extern void incident_increment_commendation(long player_index, long commendation_name);
extern void incident_grant_achievement(long player_index, long achievement_name);
extern void incident_grant_avatar_award(long player_index, long avatar_award_name);
extern void incident_display_medal(long player_index, long medal_name);
extern void incident_record_medal_statistic(long player_index, long medal_name);
extern void incident_award_daily_challenge(long player_index, long challenge_name);
extern void incident_run_hs_script(long script_index);
extern void handle_incident(long incident_name, t_suppressed_incident_flags const & suppressed_flags, s_incident_metadata const & metadata);

/* ---------- globals */

/* ---------- public code */

#endif // __INCIDENT_HANDLER_H__

