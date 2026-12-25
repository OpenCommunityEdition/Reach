#pragma once
#ifndef __SIMULATION_EVENT_DEFINITION_H__
#define __SIMULATION_EVENT_DEFINITION_H__

/* ---------- headers */

#include "omaha\simulation\game_interface\simulation_game_events.h"

/* ---------- constants */

enum
{
    k_simulation_event_maximum_entity_references = 2,
};

/* ---------- definitions */

class c_simulation_event_definition
{
public:
    virtual e_simulation_event_type event_type(void) = 0;
    virtual char const * event_type_name(void) = 0;
    virtual long payload_size(void) = 0;
    virtual long number_of_entity_references(void) = 0;
    virtual bool reference_delays_entity_deletion(void) = 0;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_EVENT_DEFINITION_H__
