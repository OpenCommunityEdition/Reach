#pragma once
#ifndef __SAVED_GAME_FILES_INTERNAL_H__
#define __SAVED_GAME_FILES_INTERNAL_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface_text_parser.h"
#include "omaha\saved_games\content\content.h"

/* ---------- definitions */

struct s_saved_game_file_text_parser_input
{
    e_controller_index controller_index;
    wchar_t const * map_variant_name;
    wchar_t const * game_variant_name;
    wchar_t const * campaign_map_name;
    e_campaign_difficulty_level difficulty;
};

class c_enumerate_campaign_save_task :
    public c_content_enumerate_items_task
{
public:
    c_enumerate_campaign_save_task(void);
    virtual ~c_enumerate_campaign_save_task(void);

private:
    static unsigned int const k_results_buffer_size = 9012;

    unsigned char m_results_buffer[k_results_buffer_size];
};

class c_campaign_save_tracker
{
public:
    enum e_state
    {
        _state_none = 0,
        _state_start = 1,
        _state_enumeration = 2,
        _state_finish = 3,
        _state_deletion = 4,
        k_state_count = 5,
    };

    c_campaign_save_tracker(void);
    ~c_campaign_save_tracker(void);

    bool get_content_item_exists(void) const;
    void set_controller_index(e_controller_index controller_index);
    e_controller_index get_controller_index(void) const;
    s_player_identifier const * get_player_identifier(void) const;
    bool get_content_item_platform_handle(s_content_item_platform_handle * out_platform_handle) const;
    bool delete_content_item(void);
    bool is_busy(void) const;
    void reset(void);
    void update(void);

private:
    void enter_enumeration(void);
    void exit_enumeration(void);
    void enter_deletion(void);
    void exit_deletion(void);
    void update_start(void);
    void update_enumeration(void);
    void update_deletion(void);
    void update_finish(void);
    void switch_state(e_state new_state);

    e_state m_state; // 0x000
    e_state m_desired_state; // 0x004
    e_controller_index m_controller_index; // 0x008
    s_player_identifier m_player_identifier; // 0x00C
    e_content_controller_state m_controller_state; // 0x014
    s_content_item_platform_handle m_content_item_platform_handle; // 0x018
    bool m_content_item_exists; // 0x14C
    __declspec(align(4)) union
    {
        c_opaque_data<c_enumerate_campaign_save_task, 9168, 4> m_enumerate_task;
        c_opaque_data<c_content_delete_item_task, 980, 4> m_delete_task;
    }; // 0x150
};

class c_saved_game_files_globals
{
public:
    c_saved_game_files_globals(void);
    ~c_saved_game_files_globals(void);

    void register_text_parsers(s_saved_game_file_text_parser_input const * text_parser_input);
    void unregister_text_parsers(void);
    void update(void);
    c_campaign_save_tracker * get_campaign_save_tracker(void);

private:
    c_campaign_save_tracker m_campaign_save_tracker; // 0x0000
    s_saved_game_file_text_parser_input m_text_parser_input; // 0x2520
    c_magic_string_game_tag_parser m_map_variant_name_parser; // 0x2534
    c_magic_string_game_tag_parser m_game_variant_name_parser; // 0x2548
    c_magic_string_game_tag_parser m_campaign_map_name_parser; // 0x255C
    c_magic_string_game_tag_parser m_campaign_difficulty_parser; // 0x2570
};

class c_saved_game_files_scoped_text_parsers
{
public:
    c_saved_game_files_scoped_text_parsers(s_saved_game_file_text_parser_input const * text_parser_input);
    ~c_saved_game_files_scoped_text_parsers(void);
};

#endif // __SAVED_GAME_FILES_INTERNAL_H__
