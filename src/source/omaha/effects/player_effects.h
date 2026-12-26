#pragma once
#ifndef __PLAYER_EFFECTS_H__
#define __PLAYER_EFFECTS_H__

/* ---------- headers */

#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_area_control_datum
{
    void clear(void);
    void update(void);
    void handle_deleted_object(long object_index);

    unsigned char m_data[0x28];
    real m_scale;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_EFFECTS_H__

