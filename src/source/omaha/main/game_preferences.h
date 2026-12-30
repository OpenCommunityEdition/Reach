#pragma once
#ifndef __GAME_PREFERENCES_H__
#define __GAME_PREFERENCES_H__

/* ---------- headers */

/* ---------- constants */

enum e_campaign_id;
enum e_map_id;
enum e_game_engine_type;
enum e_language;
struct s_file_last_modification_date;
class c_map_variant;
class c_game_variant;
struct s_owned_content_item;

/* ---------- definitions */

struct s_gui_game_setup_storage
{
    struct s_campaign_settings
    {
        e_campaign_id campaign_id;
        e_map_id map_id;
        bool is_valid(void) const;
    };

    class c_game_variant_settings
    {
    public:
        void create_default_variant(e_game_engine_type game_engine_type);

    private:
        unsigned char m_data[0xF940];
    };

    s_gui_game_setup_storage(void);
    s_campaign_settings campaign;
    unsigned char m_data[0x59D2C - 0x08];
};

class c_global_preferences_accessor
{
public:
    c_global_preferences_accessor(void);
    ~c_global_preferences_accessor(void);
    s_gui_game_setup_storage * get_last_game_setup(void);

private:
    unsigned char m_data[4];
};

struct s_global_preferences_campaign_state
{
    s_global_preferences_campaign_state(void);

    e_campaign_id campaign_id;
    e_map_id map_id;
};

/* ---------- prototypes */

extern void global_preferences_set_qos_maximum_simultaneous_responses(long value);
extern float global_preferences_get_betrayal_penalty(void);
extern void global_preferences_set_betrayal_penalty(float penalty);
extern float global_preferences_get_eviction_penalty(void);
extern void global_preferences_set_eviction_penalty(float penalty);
extern bool global_preferences_set_matchmaking_hopper_id(unsigned short hopper_id);

extern bool global_preferences_get_last_game_setup(s_gui_game_setup_storage * out_setup);
extern void global_preferences_set_last_game_setup(s_gui_game_setup_storage const * setup);
extern void global_preferences_set_last_title_menu_item(long item_index);
extern void global_preferences_set_last_main_menu_item(long item_index);

extern e_language global_preferences_get_last_font_language(void);
extern void global_preferences_set_last_font_language(e_language language);
extern void global_preferences_get_last_fonts_modification_date(s_file_last_modification_date * out_date);
extern void global_preferences_set_last_fonts_modification_date(s_file_last_modification_date const * date);
extern void global_preferences_flush(void);
extern bool global_preferences_get_campaign_state(s_global_preferences_campaign_state * out_state);
extern bool global_preferences_set_campaign_state(s_global_preferences_campaign_state const & state);
extern bool global_preferences_get_multiplayer_map_variant_owned_content_item(s_owned_content_item * out_item);
extern bool global_preferences_set_mapeditor_map_variant(c_map_variant const * map_variant, s_owned_content_item const & owned_content_item);
extern bool global_preferences_set_mapeditor_map_variant(c_map_variant const * variant, s_owned_content_item const & item);
extern bool global_preferences_set_multiplayer_map_variant(c_map_variant const * map_variant, s_owned_content_item const & owned_content_item);
extern bool global_preferences_set_game_variant(c_game_variant const * game_variant, s_owned_content_item const & owned_content_item);

/* ---------- globals */

/* ---------- public code */

extern bool global_preferences_get_game_variant_owned_content_item(e_game_engine_type game_engine_type, struct s_owned_content_item * out_owned_content_item);

enum e_content_item_type;
extern long global_preferences_get_content_item_unique_name_number_seed(e_content_item_type content_type);
extern void global_preferences_set_content_item_unique_name_number_seed(e_content_item_type content_type, long seed);

#endif // __GAME_PREFERENCES_H__
