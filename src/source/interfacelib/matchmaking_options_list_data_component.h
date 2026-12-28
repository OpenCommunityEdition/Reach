#pragma once
#ifndef __MATCHMAKING_OPTIONS_LIST_DATA_COMPONENT_H__
#define __MATCHMAKING_OPTIONS_LIST_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_matchmaking_options_list_data_component :
    public c_cui_object_component
{
public:
    c_matchmaking_options_list_data_component(void);
    c_matchmaking_options_list_data_component(c_matchmaking_options_list_data_component const & other);

    long get_social_motivation_count(void) const;
    c_cui_string_id get_social_motivation_name(long index) const;
    float get_social_motivation(long index) const;
    long get_initial_social_motivation_index(void) const;
    static long get_social_motivation_name_for_value(float value);

    long get_social_tone_count(void) const;
    c_cui_string_id get_social_tone_name(long index) const;
    float get_social_tone(long index) const;
    long get_initial_social_tone_index(void) const;
    static long get_social_tone_name_for_value(float value);

    long get_social_chattiness_count(void) const;
    c_cui_string_id get_social_chattiness_name(long index) const;
    float get_social_chattiness(long index) const;
    long get_initial_social_chattiness_index(void) const;
    static long get_social_chattiness_name_for_value(float value);

    long get_social_teamwork_count(void) const;
    c_cui_string_id get_social_teamwork_name(long index) const;
    float get_social_teamwork(long index) const;
    long get_initial_social_teamwork_index(void) const;
    static long get_social_teamwork_name_for_value(float value);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MATCHMAKING_OPTIONS_LIST_DATA_COMPONENT_H__

