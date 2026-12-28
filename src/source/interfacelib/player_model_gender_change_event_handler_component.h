#pragma once
#ifndef __PLAYER_MODEL_GENDER_CHANGE_EVENT_HANDLER_COMPONENT_H__
#define __PLAYER_MODEL_GENDER_CHANGE_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_model_gender_change_event_handler_component :
    public c_event_handler_component
{
public:
    enum
    {
        k_maximum_item_count = 2
    };

    struct s_item
    {
        long name;
        bool is_female;
    };

    c_player_model_gender_change_event_handler_component(void);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);

    long get_item_count(void) const;
    c_cui_string_id get_item_name(long index) const;
    bool get_item_is_female(long index) const;
    bool get_initial_item_index(long & out_index) const;

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

    void update_items(void);
    void clear_items(void);
    void update_initial_index(void);
    void add_item(long name, bool is_female);

private:
    long m_item_count;
    s_item m_items[k_maximum_item_count];
    s_player_configuration m_player_configuration;
    long m_initial_item_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_GENDER_CHANGE_EVENT_HANDLER_COMPONENT_H__
