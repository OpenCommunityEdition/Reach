#pragma once
#ifndef __AI_SCRIPT_H__
#define __AI_SCRIPT_H__

struct scenario;
extern void ai_index_to_string(long ai_index, scenario * scenario_ptr, char * buffer, long buffer_size);
extern long ai_index_actor_get_actor_index(long ai_index);
extern void ai_scripting_migrate(long from_squad, long to_squad);

#endif // __AI_SCRIPT_H__
