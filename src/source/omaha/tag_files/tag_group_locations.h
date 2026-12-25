#pragma once
#ifndef __TAG_GROUP_LOCATIONS_H__
#define __TAG_GROUP_LOCATIONS_H__

/* ---------- headers */

/* ---------- constants */

enum e_tag_group_location;

/* ---------- definitions */

/* ---------- prototypes */

extern char const * tag_group_location_get_tag_path(e_tag_group_location location);
extern bool tag_path_is_valid_for_location(e_tag_group_location location, char const * tag_path);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_LOCATIONS_H__

