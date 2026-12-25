#pragma once
#ifndef __TAG_GROUP_DEPENDENCIES_H__
#define __TAG_GROUP_DEPENDENCIES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void tag_group_dependencies_mark_tag_for_reload(long tag_index, class c_tag_marker * reload_marker);
extern void tag_group_dependencies_reload_changed_tags(enum e_tag_reload_stage reload_stage);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_GROUP_DEPENDENCIES_H__

