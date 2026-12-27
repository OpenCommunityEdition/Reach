#pragma once
#ifndef __COMMENDATION_INFO_COMPONENT_H__
#define __COMMENDATION_INFO_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_commendation_info_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_commendation_progression_level, char, k_commendation_progression_level_none, k_commendation_progression_level_count> t_commendation_progression_level_enum;

    c_commendation_info_component(void);
    c_commendation_info_component(c_commendation_info_component const & other);

    c_cui_string_id get_name(void) const
    {
        return c_cui_string_id(m_name);
    }

    void set_name(c_cui_string_id name)
    {
        m_name = name;
    }

    long get_count(void) const
    {
        return m_count;
    }

    void set_count(long count)
    {
        m_count = count;
    }

    long get_definition_index(void) const
    {
        return m_definition_index;
    }

    void set_definition_index(long definition_index)
    {
        m_definition_index = definition_index;
    }

    c_cui_string_id get_description(void) const
    {
        return c_cui_string_id(m_description);
    }

    t_commendation_progression_level_enum get_current_level(void) const
    {
        return m_current_level;
    }

    t_commendation_progression_level_enum get_next_level(void) const
    {
        return m_next_level;
    }

    long get_current_level_count(void) const
    {
        return m_current_level_count;
    }

    long get_next_level_count(void) const
    {
        return m_next_level_count;
    }

    char get_bitmap_sequence_index(void) const
    {
        return m_bitmap_sequence_index;
    }

    short get_medal_sprite_index(void) const
    {
        return m_medal_sprite_index;
    }

    short get_game_type_sprite_index(void) const
    {
        return m_game_type_sprite_index;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);
    void update_commendation_info(void);

private:
    long m_name;
    long m_definition_index;
    long m_count;
    long m_description;
    t_commendation_progression_level_enum m_current_level;
    t_commendation_progression_level_enum m_next_level;
    long m_current_level_count;
    long m_next_level_count;
    char m_bitmap_sequence_index;
    short m_medal_sprite_index;
    short m_game_type_sprite_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __COMMENDATION_INFO_COMPONENT_H__

