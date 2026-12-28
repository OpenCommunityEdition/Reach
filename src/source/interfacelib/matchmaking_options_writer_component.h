#pragma once
#ifndef __MATCHMAKING_OPTIONS_WRITER_COMPONENT_H__
#define __MATCHMAKING_OPTIONS_WRITER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_matchmaking_options_writer_component :
    public c_cui_object_component
{
public:
    c_matchmaking_options_writer_component(void);
    c_matchmaking_options_writer_component(c_matchmaking_options_writer_component const & other);

    bool get_matchmaking_preference_skill(void) const;
    void set_matchmaking_preference_skill(bool value);
    bool get_matchmaking_preference_good_connection(void) const;
    void set_matchmaking_preference_good_connection(bool value);
    bool get_matchmaking_preference_language(void) const;
    void set_matchmaking_preference_language(bool value);

    float get_social_motivation(void) const;
    void set_social_motivation(float value);
    c_cui_string_id get_social_motivation_name(void) const;

    float get_social_tone(void) const;
    void set_social_tone(float value);
    c_cui_string_id get_social_tone_name(void) const;

    float get_social_chattiness(void) const;
    void set_social_chattiness(float value);
    c_cui_string_id get_social_chattiness_name(void) const;

    float get_social_teamwork(void) const;
    void set_social_teamwork(float value);
    c_cui_string_id get_social_teamwork_name(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MATCHMAKING_OPTIONS_WRITER_COMPONENT_H__

