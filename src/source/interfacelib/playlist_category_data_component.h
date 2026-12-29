#pragma once
#ifndef __PLAYLIST_CATEGORY_DATA_COMPONENT_H__
#define __PLAYLIST_CATEGORY_DATA_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\game\game_mode_definitions.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\user_interface_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_playlist_category_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_categories = 16
    };

    struct s_hopper_category_data
    {
        short identifier;
        wchar_t name[32];
        wchar_t description[256];
        long image_index;
    };

    c_playlist_category_data_component(void);
    c_playlist_category_data_component(c_playlist_category_data_component const & other);

    long get_item_count(void) const;
    wchar_t const * get_item_description(long index) const;
    wchar_t const * get_item_name(long index) const;
    short get_item_identifier(long index) const;
    long get_item_image_index(long index) const;
    c_enum<e_game_type, char, _game_type_campaign, k_game_type_count> get_game_type_filter(void) const;
    void set_game_type_filter(c_enum<e_game_type, char, _game_type_campaign, k_game_type_count> game_type_filter);
    c_enum<e_game_activity_type, char, _game_activity_type_custom_game, k_game_activity_type_count> get_game_activity_type_filter(void) const;
    void set_game_activity_type_filter(c_enum<e_game_activity_type, char, _game_activity_type_custom_game, k_game_activity_type_count> game_activity_type_filter);

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    bool m_dirty;
    c_static_sized_dynamic_array<s_hopper_category_data, k_maximum_categories> m_categories;
    c_enum<e_game_type, char, _game_type_campaign, k_game_type_count> m_game_type_filter;
    c_enum<e_game_activity_type, char, _game_activity_type_custom_game, k_game_activity_type_count> m_game_activity_type_filter;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYLIST_CATEGORY_DATA_COMPONENT_H__

