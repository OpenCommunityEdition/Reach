#pragma once
#ifndef __SCENERY_H__
#define __SCENERY_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    SCENERY_DEFINITION_TAG = 'scen',
};

/* ---------- definitions */

/* ---------- prototypes */

extern void scenery_animation_start_relative(long scenery_index, long animation_graph_index, long animation_name, long relative_object_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SCENERY_H__

