#pragma once
#ifndef __GAME_CURRENCY_H__
#define __GAME_CURRENCY_H__

/* ---------- headers */

/* ---------- constants */

enum e_game_currency_award_policy
{
    _game_currency_award_policy_0 = 0
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool game_currency_buy_menu_available(long player_index);

extern long game_currency_get_player_balance(long player_index);
extern void game_currency_issue_player_adjustment_direct(long player_index, long amount, e_game_currency_award_policy award_policy);
struct game_engine_interface_state;
extern void game_currency_get_hud_interface_state(long player_index, game_engine_interface_state * interface_state);

/* ---------- globals */

/* ---------- public code */

#endif // __GAME_CURRENCY_H__

