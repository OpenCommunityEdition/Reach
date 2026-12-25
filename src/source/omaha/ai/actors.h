#pragma once
#ifndef __ACTORS_H__
#define __ACTORS_H__

struct actor_datum
{
    unsigned char pad_00[0x1C];
    long unit_index;
    long m_unknown_20;
    unsigned char pad_24[0x3C - 0x24];
    long squad_index;
    unsigned char pad_40[0x454 - 0x40];
    float m_unknown_454;
    unsigned char pad_458[0x578 - 0x458];
    long m_unknown_578;
};

extern __declspec(thread) struct s_data_array * actor_data;

extern long actor_get_fireteam_index(long actor_index);

#endif // __ACTORS_H__
