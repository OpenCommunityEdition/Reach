#pragma once
#ifndef __GAME_LSP_STATISTICS_H__
#define __GAME_LSP_STATISTICS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_game_results;
class c_network_session;
struct s_matchmaking_quality_data;

/* ---------- prototypes */

extern bool game_lsp_submit_matchmaking_quality(s_matchmaking_quality_data const * matchmaking_quality_data);
extern void game_lsp_capture_machine_session_info(c_network_session const * session);
extern bool game_lsp_submit_result(c_game_results const * game_results);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_LSP_STATISTICS_H__

