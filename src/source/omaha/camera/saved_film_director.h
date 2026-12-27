#pragma once
#ifndef __SAVED_FILM_DIRECTOR_H__
#define __SAVED_FILM_DIRECTOR_H__

/* ---------- headers */

#include "omaha\camera\observer_director.h"

/* ---------- constants */

/* ---------- definitions */

class c_saved_film_director :
    public c_observer_director
{
public:
    c_saved_film_director(void);
    c_saved_film_director(e_output_user_index user_index);
    virtual e_director_mode get_type(void) const
    {
        return _director_mode_saved_film;
    }
    virtual void update(float dt);
    virtual void select_fallback_target(void);

    void notify_revert(void);

    static bool get_saved_film_recorder_player_index(e_output_user_index user_index, long * player_index);
    static bool player_is_film_recorder(long player_index);
    static bool unit_is_film_recorder(long unit_index);

private:
    bool m_speed_controlled_by_trigger;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_FILM_DIRECTOR_H__

