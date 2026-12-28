#pragma once
#ifndef __NETWORK_URL_COMPONENT_H__
#define __NETWORK_URL_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_object_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_network_url_component :
    public c_cui_object_component
{
public:
    c_network_url_component(void);
    c_network_url_component(c_network_url_component const & other);

    wchar_t const * get_router_url(void) const;
    wchar_t const * get_network_details_url(void) const;
    wchar_t const * get_arena_url(void) const;
    wchar_t const * get_invasion_url(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_URL_COMPONENT_H__

