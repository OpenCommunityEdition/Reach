#pragma once
#ifndef __PGCR_CAMPAIGN_PLAYER_LIST_DATA_COMPONENT_H__
#define __PGCR_CAMPAIGN_PLAYER_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\game\players.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_configuration;
struct s_player_identifier;

class c_pgcr_campaign_player_list_data_component :
    public c_cui_object_component
{
public:
    c_pgcr_campaign_player_list_data_component(void);

    long get_item_count(void) const;
    s_player_configuration const * get_player_configuration(long item_index) const;
    bool get_player_identifier(long item_index, s_player_identifier * out_identifier) const;
    long get_campaign_score(long item_index) const;
    long get_campaign_deaths(long item_index) const;
    long get_campaign_betrayals(long item_index) const;
    long get_campaign_friendlyfire(long item_index) const;
    long get_campaign_kills(long item_index) const;
    long get_campaign_infantry(long item_index) const;
    long get_campaign_leader(long item_index) const;
    long get_campaign_hero(long item_index) const;
    long get_campaign_specialist(long item_index) const;
    long get_campaign_light(long item_index) const;
    long get_campaign_standard(long item_index) const;
    long get_campaign_heavy(long item_index) const;
    long get_campaign_giant(long item_index) const;
    long get_campaign_medals(long item_index) const;
    long get_campaign_style(long item_index) const;
    long get_campaign_kill_percent(long item_index) const;
    long get_campaign_points(long item_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(c_cui_update_context * update_context);
    void clear_items(void);
    void add_item(long metagame_player_index);

    s_static_array<long, 82> m_player_indices;
    s_static_array<c_static_wchar_string<1024>, 82> m_strings;
    long m_item_count;
    s_player_identifier m_last_update_state;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PGCR_CAMPAIGN_PLAYER_LIST_DATA_COMPONENT_H__
