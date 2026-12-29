#pragma once
#ifndef __AI_INFORMATION_H__
#define __AI_INFORMATION_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    _ai_information_none = 0,
    _ai_information_target_knowledge = 3,
};

/* ---------- definitions */

struct s_ai_information_target_knowledge
{
    long object_index; // 0x10 inside packet
};

struct s_ai_information_data
{
    long information_type; // 0x08 inside packet
    long pad_04;
    s_ai_information_target_knowledge target_knowledge; // 0x10 inside packet
};

struct ai_information_packet
{
    long pad_00;
    long listener_object_index; // 0x04
    s_ai_information_data information_data; // 0x08
    unsigned char pad_14[0x20 - 0x14];
};

#define ai_information_packet_dialogue_index(packet) (*reinterpret_cast<short const *>(&(packet).pad_00))

/* ---------- prototypes */

extern void ai_information_packet_new(ai_information_packet * packet);

/* ---------- globals */

/* ---------- public code */

#endif // __AI_INFORMATION_H__
