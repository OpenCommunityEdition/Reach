#pragma once
#ifndef __FILM_CAMERA_LIST_DATA_COMPONENT_H__
#define __FILM_CAMERA_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_stack.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_film_camera_list_data_component :
    public c_cui_object_component
{
public:
    enum e_camera_entry_type
    {
        _camera_entry_type_none = 0,
        _camera_entry_type_object = 1,
        _camera_entry_type_player = 2,
    };

    struct s_camera_entry
    {
        s_camera_entry(void) :
            index(NONE),
            type(_camera_entry_type_player)
        {
        }

        s_camera_entry(long entry_index, e_camera_entry_type entry_type) :
            index(entry_index),
            type(entry_type)
        {
        }

        long index;
        e_camera_entry_type type;
    };

    c_film_camera_list_data_component(void);
    virtual ~c_film_camera_list_data_component(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    long get_item_count(void) const;
    s_player_configuration const * get_player_configuration(long item_index) const;
    bool get_emblem_info(long item_index, s_emblem_info * out_emblem_info) const;
    bool get_current_selection(long & out_selection) const;
    bool player_configuration_valid(void) const;
    wchar_t const * get_display_name(void) const;
    bool get_can_change_target(void) const;
    bool get_can_use_flying_camera(void) const;
    bool get_can_choose_spawn_location(void) const;
    bool get_is_before_round_start(void) const;
    bool get_has_lives_remaining(void) const;
    bool get_is_respawning_allowed(void) const;
    long get_respawn_time(void) const;
    c_enum<e_player_respawn_failure, unsigned char, _player_respawn_failure_none, k_player_respawn_failure_count> get_safety_status(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);
    void populate(e_controller_index controller_index);
    void populate_respawn_state(e_controller_index controller_index);

private:
    static unsigned int const k_maximum_camera_entries = 20;

    e_controller_index m_driving_controller_index;
    s_player_configuration m_player_configurations[k_maximum_camera_entries];
    c_static_stack<s_camera_entry, k_maximum_camera_entries> m_camera_entries;
    c_static_wchar_string<256> m_display_name;
    bool m_can_change_target;
    bool m_can_use_flying_camera;
    bool m_can_choose_spawn_location;
    bool m_is_before_round_start;
    bool m_has_lives_remaining;
    bool m_is_respawning_allowed;
    long m_respawn_time;
    c_enum<e_player_respawn_failure, unsigned char, _player_respawn_failure_none, k_player_respawn_failure_count> m_safety_status;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILM_CAMERA_LIST_DATA_COMPONENT_H__

