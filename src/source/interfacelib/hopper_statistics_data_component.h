#pragma once
#ifndef __HOPPER_STATISTICS_DATA_COMPONENT_H__
#define __HOPPER_STATISTICS_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"

/* ---------- constants */

/* ---------- definitions */

class c_hopper_statistics_data_component :
    public c_cui_object_component
{
public:
    c_hopper_statistics_data_component(void);

    unsigned short get_hopper_id(void) const;
    bool get_total_population(long * total_population) const;
    bool get_hopper_population(long * hopper_population) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    unsigned short m_hopper_id;
    s_matchmaking_single_hopper_statistics m_hopper_statistics;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HOPPER_STATISTICS_DATA_COMPONENT_H__

