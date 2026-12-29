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

struct s_player_configuration;

struct s_purchasable_item_handle
{
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category;
    unsigned char family_index;
    unsigned short item_index;

    s_purchasable_item_handle(void);
    void set_invalid(void);
    bool is_valid(void);
};

struct s_purchasable_family_handle
{
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category;
    unsigned char family_index;
    unsigned short unused;

    s_purchasable_family_handle(void);
    void set_invalid(void);
    bool is_valid(void);
};

/* ---------- prototypes */

extern bool cookie_purchase_item_is_visible(e_controller_index controller_index, s_purchasable_item_handle item_handle);
extern bool cookie_purchase_item_is_owned(e_controller_index controller_index, s_purchasable_item_handle item_handle);
extern bool cookie_purchase_item_is_purchasable(e_controller_index controller_index, s_purchasable_item_handle item_handle);
extern bool cookie_purchase_item_is_purchasable_prerequisites(e_controller_index controller_index, s_purchasable_item_handle item_handle);
extern bool cookie_purchase_item_is_purchasable_prerequisites(e_controller_index controller_index, long item_absolute_index);
extern bool cookie_purchase_item_is_purchasable_lsp(e_controller_index controller_index, s_purchasable_item_handle item_handle);
extern bool cookie_purchase_item_is_purchasable_lsp(e_controller_index controller_index, long item_absolute_index);
extern bool cookie_purchase_item_buy(e_controller_index controller_index, s_purchasable_item_handle item_handle);
extern void cookie_purchase_item_set_player_appearance(s_purchasable_item_handle item_handle, s_player_configuration * out_player_configuration);
extern void cookie_purchase_item_set_player_appearance(e_controller_index controller_index, s_purchasable_item_handle item_handle, bool save);
extern bool cookie_purchase_item_is_worn(s_purchasable_item_handle item_handle, s_player_configuration * player_configuration);
extern s_cookie_purchase_definition const * cookie_purchase_item_get_definition(s_purchasable_item_handle item_handle);
extern bool cookie_purchase_item_get_purchasable_prerequisite_grades_error(e_controller_index controller_index, s_purchasable_item_handle item_handle, long * out_grade_error, long * out_sub_grade_error);
extern bool cookie_purchase_item_get_purchasable_prerequisite_items_error(e_controller_index controller_index, s_purchasable_item_handle item_handle, long * out_item_error, long * out_item_name_error);
extern bool cookie_purchase_item_get_purchasable_prerequisite_unlockables_error(e_controller_index controller_index, s_purchasable_item_handle item_handle, long * out_unlockables_error);
extern void cookie_purchase_item_get_minimum_purchasable_grade_and_subgrade(s_cookie_purchase_definition const * definition, e_player_grade * out_minimum_grade, e_player_sub_grade * out_minimum_sub_grade);
extern unsigned char cookie_purchase_calculate_percent_owned(e_controller_index controller_index);
extern long cookie_purchase_get_absolute_index_for_emblem_index(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category, long emblem_index);
extern void cookie_purchase_force_grant_all_prerequisites_hs(void);
extern long cookie_purchase_get_top_level_item_count_in_category(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category);
extern s_purchasable_item_handle cookie_purchase_get_top_level_item_handle(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category, long item_index);
extern long cookie_purchase_get_family_count_in_category(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category);
extern s_purchasable_family_handle cookie_purchase_get_family_handle(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category, long family_index);
extern long cookie_purchase_get_family_item_count(s_purchasable_family_handle family_handle);
extern s_purchasable_item_handle cookie_purchase_get_family_item_handle(s_purchasable_family_handle family_handle, long item_index);
extern long cookie_purchase_item_get_absolute_index(s_purchasable_item_handle item_handle);
extern long cookie_purchase_get_string_id_for_purchase_category(e_purchase_category category);
extern bool cookie_purchase_item_do_auto_buy(e_controller_index controller_index);
extern bool cookie_purchase_item_test_new_items(
    e_controller_index controller_index,
    c_big_flags<256> notified_flags,
    bool,
    bool,
    bool,
    bool,
    c_big_flags<256> * out_new_flags);

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_COOKIE_PURCHASES_H__
