#pragma once
#ifndef __SAVED_GAME_READER_COMPONENT_H__
#define __SAVED_GAME_READER_COMPONENT_H__

/* ---------- headers */

#ifndef __GAME_STATE_WITH_OPTIONS__
#define __GAME_STATE_WITH_OPTIONS__
#endif

#include "omaha\game\game_options.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\game_state.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

typedef c_enum<e_controller_index, short, -1, 255> t_saved_game_reader_controller_index_enum;
typedef c_enum<e_campaign_difficulty_level, char, -1, 4> t_saved_game_reader_difficulty_level_enum;
typedef c_enum<e_campaign_metagame_scoring, char, 0, 3> t_saved_game_reader_metagame_scoring_enum;
typedef c_flags<e_game_skulls, unsigned long, 17> t_saved_game_reader_skulls_flags;

class c_saved_game_reader_component :
    public c_cui_object_component
{
public:
    c_saved_game_reader_component(void);
    c_saved_game_reader_component(c_saved_game_reader_component const & other);

    t_saved_game_reader_controller_index_enum get_controller_index(void) const
    {
        return t_saved_game_reader_controller_index_enum(m_controller_index);
    }

    void set_controller_index(t_saved_game_reader_controller_index_enum controller_index)
    {
        m_controller_index = controller_index;
    }

    bool get_saved_game_exists(void) const
    {
        return m_saved_game_exists;
    }

    bool get_campaign_id(long * out_campaign_id) const;
    bool get_map_id(long * out_map_id) const;
    bool get_insertion_point(short * out_insertion_point) const;
    bool get_difficulty_level(t_saved_game_reader_difficulty_level_enum * out_difficulty_level) const;
    bool get_skulls(t_saved_game_reader_skulls_flags * out_skulls) const;
    bool get_metagame_scoring(t_saved_game_reader_metagame_scoring_enum * out_metagame_scoring) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    e_controller_index m_controller_index;
    e_controller_index m_saved_game_owner_controller_index;
    s_player_identifier m_saved_game_owner_identifier;
    bool m_saved_game_exists;
    s_game_state_header m_game_state_header;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_GAME_READER_COMPONENT_H__


