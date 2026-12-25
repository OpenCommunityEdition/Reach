#pragma once
#ifndef __FILE_LOCATION_MANAGER_XENON_H__
#define __FILE_LOCATION_MANAGER_XENON_H__

/* ---------- headers */

#include <xtl.h>
#include <xbdm.h>

#include "foundation\baselib\files\file_location_manager.h"

/* ---------- constants */

/* ---------- definitions */

struct s_xenon_object_string
{
    unsigned short length;
    unsigned short maximum_length;
    char * buffer;
};

/* ---------- prototypes */

extern "C" long ObCreateSymbolicLink(s_xenon_object_string * symbolic_link_name, s_xenon_object_string * device_name);

extern bool file_locations_find_working_directory(s_file_available_location * out_directory, bool * out_is_media_directory);
extern bool file_locations_find_media_directory(s_file_available_location * out_directory);
extern unsigned long file_locations_find_utility_drives(long maximum_drive_count, s_file_available_location * out_drives);
extern bool mount_devkit_drive(s_file_available_location * out_directory, bool * out_is_media_directory);
extern bool mount_secondary_utility_drive_as_working_directory(s_file_available_location * out_directory);
extern bool mount_mu_as_working_directory(s_file_available_location * out_directory);

/* ---------- globals */

/* ---------- public code */

#endif // __FILE_LOCATION_MANAGER_XENON_H__
