#pragma once
#ifndef __FILE_SHARE_LISTING_COMPONENT_H__
#define __FILE_SHARE_LISTING_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_share_listing_component :
    public c_file_manager_listing_component
{
public:
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const;
    unsigned __int64 * get_owner_xuid(void);
    unsigned __int64 * get_share_xuid(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_SHARE_LISTING_COMPONENT_H__

