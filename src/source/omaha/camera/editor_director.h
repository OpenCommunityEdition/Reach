#pragma once
#ifndef __EDITOR_DIRECTOR_H__
#define __EDITOR_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\director.h"

/* ---------- constants */

/* ---------- definitions */

class c_editor_director : public c_director
{
public:
    static float get_speed(void);
};

/* ---------- prototypes */

extern c_editor_director * get_editor_director(void);

/* ---------- globals */

/* ---------- public code */

#endif // __EDITOR_DIRECTOR_H__

