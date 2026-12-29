#pragma once
#ifndef __PLAYLIST_DATA_COMPONENT_H__
#define __PLAYLIST_DATA_COMPONENT_H__

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\user_interface_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_playlist_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_hoppers = 32
    };

    typedef c_enum<e_hopper_player_investment_category, unsigned char, 0, k_hopper_player_investment_category_count> t_player_investment_category_enum;

    struct s_hopper_info_with_description
    {
        s_hopper_information info;
        c_static_wchar_string<256> description;
        long population;
    };

    c_playlist_data_component(void);
    c_playlist_data_component(c_playlist_data_component const & other);

    short get_hopper_category(void) const;
    void set_hopper_category(short hopper_category);
    long get_item_count(void) const;
    wchar_t const * get_item_description(long index) const;
    unsigned short get_item_identifier(long index) const;
    long get_item_image_index(long index) const;
    wchar_t const * get_item_name(long index) const;
    bool item_has_xp_penalty(long index) const;
    bool item_is_playable(long index) const;
    bool item_is_ranked(long index) const;
    bool item_is_visible(long index) const;
    long get_item_population(long index) const;
    t_player_investment_category_enum get_item_player_investment_category(long index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    bool m_dirty;
    short m_hopper_category;
    c_static_sized_dynamic_array<s_hopper_info_with_description, k_maximum_hoppers> m_hoppers;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYLIST_DATA_COMPONENT_H__

