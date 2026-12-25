#pragma once
#ifndef __ACTOR_DIALOGUE_H__
#define __ACTOR_DIALOGUE_H__

struct ai_information_data;
extern bool actor_dialogue_event(long actor_index, short dialogue_event, long target_object_index, ai_information_data * info);

#endif // __ACTOR_DIALOGUE_H__
