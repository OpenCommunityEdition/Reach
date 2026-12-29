#ifndef __GUI_GAME_SETUP_STORAGE_H__
#define __GUI_GAME_SETUP_STORAGE_H__
#pragma once

/* ---------- headers */

#include "omaha\game\game_options.h"

/* ---------- constants */

enum e_gui_game_mode;
enum e_game_engine_type;

/* ---------- definitions */

struct s_gui_game_setup_storage
{
    struct c_game_variant_settings
    {
        void create_default_variant(e_game_engine_type game_engine_type);
        unsigned char m_data[0xF940];
    };

    struct __declspec(align(4)) s_campaign_settings
    {
        s_campaign_settings(void);
        s_campaign_settings & operator=(s_campaign_settings const & other);
        bool is_valid(void) const;

        long campaign_id;                                       // +0x00
        long map_id;                                            // +0x04
        short insertion_point;                                  // +0x08
        short m_pad_0A;                                         // +0x0A
        e_campaign_difficulty_level difficulty;                 // +0x0C
        long metagame_scoring;                                  // +0x10
        c_flags<e_game_skulls, unsigned long, k_game_skulls_count> skulls; // +0x14
        c_game_variant_settings game_variant_settings;          // +0x18 (0xF940)
    }; // 0xF958 (63832)

    struct __declspec(align(4)) s_survival_settings
    {
        s_survival_settings(void);
        s_survival_settings & operator=(s_survival_settings const & other);
        bool is_valid(void) const;

        long map_id;                                            // +0x00
        e_campaign_difficulty_level difficulty;                 // +0x04
        unsigned long m_pad_08;                                 // +0x08
        c_game_variant_settings game_variant_settings;          // +0x0C (0xF940)
    }; // 0xF94C (63820)

    struct s_matchmaking_settings
    {
        s_matchmaking_settings(void);
        bool is_valid(void) const;

        unsigned short hopper_identifier;                       // +0x00
    }; // 0x2
};

struct c_gui_single_game_setup_storage
{
    c_gui_single_game_setup_storage(void);
    ~c_gui_single_game_setup_storage(void);

    void set_game_mode(e_gui_game_mode game_mode);
    s_gui_game_setup_storage::s_campaign_settings * get_campaign(void);
    s_gui_game_setup_storage::s_survival_settings * get_survival(void);
    s_gui_game_setup_storage::s_matchmaking_settings * get_matchmaking(void);

    unsigned char m_data[119856]; // 0x1D430
};

/* ---------- prototypes */

extern bool global_preferences_get_last_campaign_settings(s_gui_game_setup_storage::s_campaign_settings * out_settings);
extern bool global_preferences_set_last_campaign_settings(s_gui_game_setup_storage::s_campaign_settings const * settings);
extern bool global_preferences_get_last_survival_settings(s_gui_game_setup_storage::s_survival_settings * out_settings);
extern bool global_preferences_set_last_survival_settings(s_gui_game_setup_storage::s_survival_settings const * settings);
extern bool global_preferences_get_last_matchmaking_settings(s_gui_game_setup_storage::s_matchmaking_settings * out_settings);
extern bool global_preferences_set_last_matchmaking_settings(s_gui_game_setup_storage::s_matchmaking_settings const * settings);

/* ---------- globals */

/* ---------- public code */

#endif // __GUI_GAME_SETUP_STORAGE_H__
