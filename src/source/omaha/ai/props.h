#pragma once
#ifndef __PROPS_H__
#define __PROPS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct prop_datum
{
    union
    {
        struct
        {
    unsigned short identifier;
    unsigned char pad_02[0xB0 - 0x02];
        };
        struct
        {
            unsigned char m_data_00[48];
            bool player;
        };
    };
};

struct prop_ref_datum
{
    union
    {
        struct
        {
    unsigned short identifier;
    unsigned char pad_02[0x40 - 0x02];
        };
        struct
        {
            unsigned char m_data_00[12];
            long prop_index;
            unsigned char m_data_10[32];
            float distance;
        };
    };
    long get_object_index(void) const;
};

struct tracking_datum
{
    unsigned short identifier;
    unsigned char pad_02[0xEC - 0x02];
};

/* ---------- prototypes */

extern bool prop_perceive(long actor_index, long object_index, short modality, long current_prop_index, long friend_actor_index, long friend_prop_index);

/* ---------- globals */

/* ---------- public code */

extern __declspec(thread) struct s_data_array * prop_data;
extern bool pref_acknowledged(prop_ref_datum const * ref);

#endif // __PROPS_H__

