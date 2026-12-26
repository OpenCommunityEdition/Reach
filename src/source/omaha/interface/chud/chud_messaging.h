#pragma once
#ifndef __CHUD_MESSAGING_H__
#define __CHUD_MESSAGING_H__

/* ---------- headers */

#include "omaha\text\static_wchar_string.h"

#include "omaha\game\player_rewards\player_commendation_definitions.h"

/* ---------- constants */

enum e_chud_message_context
{
    _chud_message_context_self = 0,
    _chud_message_context_friendly = 1,
    _chud_message_context_enemy = 2,
    _chud_message_context_neutral = 3,
    k_chud_message_context_count = 4
};

/* ---------- definitions */

enum e_output_user_index;
enum e_font_id;
struct s_game_medal_definition;

class c_chud_messaging_manager
{
public:
    enum e_chud_state_text_placement
    {
        _chud_state_text_left = 0,
        _chud_state_text_right = 1,
        _chud_state_text_bottom_state = 2,
        _chud_state_text_bottom_primary = 3,
        _chud_state_text_directive = 4,
        k_chud_state_placement_count = 5,
    };

    enum
    {
        k_medal_count = 4,
        k_normal_message_count = 5,
        k_progression_toast_count = 5,
        k_commendation_callout_count = 5,
    };

    struct s_medal
    {
        bool valid;
        long name;
        long post_time;
        long duration_ticks;
        float alpha;
    };

    struct s_normal_message
    {
        long post_time;
        bool precached;
        long precached_time;
        float alpha;
        float scale;
        float flash;
        e_chud_message_context context;
    };

    struct s_state_message
    {
        long unknown_00;
        long active_ticks;
        bool precached;
        long precached_time;
        bool valid;
        float character_scale;
        float alpha;
        float flash;
    };

    struct s_progression_toast_activation
    {
        bool valid;
        long post_time;
        long duration_ticks;
    };

    struct s_progression_toast
    {
        long name;
        long unknown_04;
        long unknown_08;
        long unknown_0C;
    };

    struct s_commendation_callout
    {
        bool valid;
        long name;
        long post_time;
        long duration_ticks;
        e_commendation_progression_level new_level;
    };

    static c_chud_messaging_manager * get(long player_index);
    static void enable(bool enable_messages);

    void initialize(long absolute_player_index);
    void reset(void);
    void update(void);
    void post(wchar_t const * buffer, e_chud_message_context context);
    void post_medal(long medal_name);
    void post_progression_toast(long name, float duration_seconds);
    void post_commendation_callout(long name, float duration_seconds, e_commendation_progression_level new_level);
    void set_state_text_from_buffer(wchar_t const * buffer, long active_ticks, long new_state_sound_index, e_chud_state_text_placement text_placement_index);
    void clear_messages(void);
    void clear_medals(void);
    void clear_progression_toasts(void);
    void clear_commendation_callouts(void);
    bool is_enabled(long player_index);
    bool medal_is_valid(long medal_index);
    long get_medal_count(void);
    s_game_medal_definition const * get_medal_definition(long medal_index);
    long get_medal_animation_index(long skin_index);
    bool get_progression_toast_active(long progression_toast_index);
    long get_progression_toast_name(long progression_toast_index);
    long get_progression_toast_current(long progression_toast_index);
    long get_progression_toast_goal(long progression_toast_index);
    long get_progression_toast_sequence_offset(long progression_toast_index);
    bool get_commendation_callout_active(long commendation_callout_index);
    long get_commendation_callout_name(long commendation_callout_index);
    e_commendation_progression_level get_commendation_callout_new_level(long commendation_callout_index);
    long get_commendation_callout_sequence_offset(long commendation_callout_index);

private:
    void update_state_messages(void);
    void update_progression_toasts(void);
    void update_commendation_callouts(void);
    void update_messages(void);
    void update_medals(void);
    void delete_message(long message_index);
    long get_new_message_index(void);
    void delete_medal(long medal_index);
    long get_new_medal_index(void);
    static e_font_id get_messaging_font_id(void);

    s_medal m_medals[k_medal_count];                                                  // 0x0000
    bool m_message_valid[k_normal_message_count];                                     // 0x0050
    s_normal_message m_messages[k_normal_message_count];                              // 0x0058
    c_static_wchar_string<96> m_message_text[k_normal_message_count];                 // 0x00E4
    s_state_message m_state_messages[k_chud_state_placement_count];                   // 0x04A4
    c_static_wchar_string<96> m_state_message_text[k_chud_state_placement_count];     // 0x0544
    s_progression_toast_activation m_progression_toast_activation[k_progression_toast_count]; // 0x0904
    s_progression_toast m_progression_toasts[k_progression_toast_count];              // 0x0940
    s_commendation_callout m_commendation_callouts[k_commendation_callout_count];     // 0x0990
    long m_absolute_player_index;                                                     // 0x09F4
};

/* ---------- prototypes */

extern void chud_messaging_clear(long player_index);
extern void chud_messaging_post(long player_index, long string_id, e_chud_message_context context);
extern void chud_messaging_special_load(bool begin);
extern void chud_messaging_special_saving(bool begin);
extern void chud_messaging_special_autosave(bool begin);
extern void chud_messaging_picked_up_weapon(long player_index, long weapon_definition_index);
extern void chud_messaging_picked_up_powerup(long player_index, long powerup_definition_index);
extern void chud_messaging_enable(long player_index, bool enable_messages);
extern bool chud_get_string(e_output_user_index output_user_index, long string_id, c_static_wchar_string<256> * buffer);
extern bool chud_get_string_for_player(long player_index, long string_id, c_static_wchar_string<256> * buffer);

extern void chud_messaging_post_commendation_callout(long player_index, long commendation_name, float display_time, e_commendation_progression_level level);
extern void chud_messaging_post_progression_toast(long player_index, long commendation_name, float display_time);
extern void chud_messaging_post_medal(long player_index, long medal_name);
extern void chud_messaging_post(long player_index, wchar_t const * message, e_chud_message_context context);
extern void chud_messaging_post_primary(long player_index, wchar_t const * message, long duration_in_ticks, e_chud_message_context context);

/* ---------- globals */

extern bool chud_debug_messages;

/* ---------- public code */

#endif // __CHUD_MESSAGING_H__

