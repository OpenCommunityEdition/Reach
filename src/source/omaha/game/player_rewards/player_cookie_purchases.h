#pragma once
#ifndef __PLAYER_COOKIE_PURCHASES_H__
#define __PLAYER_COOKIE_PURCHASES_H__

/* ---------- headers */

#include "blamlib\player_grades.h"
#include "omaha\game\player_rewards\player_cookie_purchase_definitions.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

enum e_purchase_category
{
    _purchase_category_none = -1,
    _purchase_category_foreground_emblem = 10,
    _purchase_category_background_emblem = 11,
    k_purchase_category_count = 13
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool cookie_purchase_item_is_purchasable_prerequisites(e_controller_index controller_index, long item_absolute_index);
extern bool cookie_purchase_item_is_purchasable_lsp(e_controller_index controller_index, long item_absolute_index);
extern void cookie_purchase_item_get_minimum_purchasable_grade_and_subgrade(s_cookie_purchase_definition const * definition, e_player_grade * out_minimum_grade, e_player_sub_grade * out_minimum_sub_grade);
extern unsigned char cookie_purchase_calculate_percent_owned(e_controller_index controller_index);
extern long cookie_purchase_get_absolute_index_for_emblem_index(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category, long emblem_index);
extern void cookie_purchase_force_grant_all_prerequisites_hs(void);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_COOKIE_PURCHASES_H__
