#pragma once
#ifndef __PLAYER_MODEL_SET_CAMERA_EVENT_HANDLER_COMPONENT_H__
#define __PLAYER_MODEL_SET_CAMERA_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"

/* ---------- constants */

/* ---------- definitions */

class c_player_model_set_camera_event_handler_component :
    public c_event_handler_component
{
public:
    c_player_model_set_camera_event_handler_component(void);

    c_cui_string_id get_camera_name(void) const;
    void set_camera_name(c_cui_string_id camera_name);

    c_cui_string_id get_controls_name(void) const;
    void set_controls_name(c_cui_string_id controls_name);

    float get_blend_time(void) const;
    void set_blend_time(float blend_time);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);

    c_cui_string_id get_spartan_biped_name_override(void) const;
    void set_spartan_biped_name_override(c_cui_string_id spartan_biped_name_override);

    c_cui_string_id get_elite_biped_name_override(void) const;
    void set_elite_biped_name_override(c_cui_string_id elite_biped_name_override);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    s_player_configuration m_player_configuration;
    bool m_player_configuration_valid;
    long m_camera_name;
    long m_controls_name;
    float m_blend_time;
    long m_spartan_biped_name_override;
    long m_elite_biped_name_override;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_SET_CAMERA_EVENT_HANDLER_COMPONENT_H__
