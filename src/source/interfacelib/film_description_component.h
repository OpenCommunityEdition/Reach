#pragma once
#ifndef __FILM_DESCRIPTION_COMPONENT_H__
#define __FILM_DESCRIPTION_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_options.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

/* ---------- definitions */

class c_film_description_component :
    public c_cui_object_component
{
public:
    c_film_description_component(void);
    c_film_description_component(c_film_description_component const & other);

    s_saved_film_description * get_description(void);
    s_game_options * get_options(void);

protected:
    s_saved_film_description m_description;
    s_game_options m_options;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline s_saved_film_description * c_film_description_component::get_description(void)
{
    return &m_description;
}

inline s_game_options * c_film_description_component::get_options(void)
{
    return &m_options;
}

#endif // __FILM_DESCRIPTION_COMPONENT_H__

