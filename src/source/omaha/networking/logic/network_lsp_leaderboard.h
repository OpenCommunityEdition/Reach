#ifndef __NETWORK_LSP_LEADERBOARD_H__
#define __NETWORK_LSP_LEADERBOARD_H__
#pragma once
enum e_network_file_load_status;
extern bool network_lsp_leaderboard_enabled(void);
extern e_network_file_load_status network_lsp_leaderboard_get_load_status(void);

class c_game_results;

extern bool network_lsp_leaderboard_ready(void);
extern long network_lsp_leaderboard_get_current_season(void);
extern void network_lsp_leaderboard_submit_results(c_game_results const * game_results);
extern bool network_lsp_leaderboard_submission_in_progress(void);

/* ---------- prototypes */

extern bool network_lsp_leaderboard_initialize(void);
extern void network_lsp_leaderboard_dispose(void);
extern void network_lsp_leaderboard_update(void);

#endif // __NETWORK_LSP_LEADERBOARD_H__
