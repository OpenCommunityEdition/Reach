#pragma once
#ifndef __PLAYER_MODEL_LIST_DATA_COMPONENT_H__
#define __PLAYER_MODEL_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_appearance.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_model_list_data_component :
    public c_cui_object_component
{
public:
    enum
    {
        k_maximum_item_count = 16
    };

    typedef c_enum<e_controller_index, short, k_no_controller, k_any_controller> t_controller_index_enum;
    typedef c_enum_no_init<e_player_model_choice, char, _player_model_choice_spartan, k_player_model_choice_count> t_player_model_choice_enum;

    struct s_item
    {
        long name;
        t_player_model_choice_enum model;
        long player_model_elite;
    };

    c_player_model_list_data_component(void);
    c_player_model_list_data_component(c_player_model_list_data_component const & other);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum driving_controller_index);

    long get_item_count(void) const;
    c_cui_string_id get_item_name(long index) const;
    t_player_model_choice_enum get_item_model(long index) const;
    long get_item_player_model_elite(long index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(void);
    void clear_items(void);
    void add_item(long name, t_player_model_choice_enum model, long player_model_elite);

    long m_item_count;
    s_item m_items[k_maximum_item_count];
    e_controller_index m_driving_controller_index;
    s_player_configuration m_player_configuration;
    long m_initial_item_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_LIST_DATA_COMPONENT_H__

