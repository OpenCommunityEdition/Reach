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

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_property_editor.h"

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_film_description_component ** out_film_description_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_description_component.h", 46);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_description_component.h", 47);
    assert_decomp(out_film_description_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_description_component.h", 48);
    *out_film_description_component = cui_dynamic_cast<c_film_description_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_film_description_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_description_component.h", 58);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __FILM_DESCRIPTION_COMPONENT_H__

