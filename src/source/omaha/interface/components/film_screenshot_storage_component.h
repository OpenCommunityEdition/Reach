#ifndef __FILM_SCREENSHOT_STORAGE_COMPONENT_H__
#define __FILM_SCREENSHOT_STORAGE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"

/* ---------- constants */

/* ---------- definitions */

enum e_controller_index;

class c_film_screenshot_storage_component : public c_cui_object_component
{
public:
    enum e_state
    {
        _state_idle = 2,
        _state_creating = 3,
        _state_compressing = 4,
        _state_signing = 5,
        _state_saving = 6,
        k_state_count = 7
    };

    c_film_screenshot_storage_component(void);
    virtual ~c_film_screenshot_storage_component(void);

    bool discard(void);
    bool save(e_controller_index controller_index, wchar_t const * name, wchar_t const * description);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_film_screenshot_storage_component ** out_film_screenshot_storage)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 187);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 188);
    assert_decomp(out_film_screenshot_storage, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 189);
    *out_film_screenshot_storage = cui_dynamic_cast<c_film_screenshot_storage_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_film_screenshot_storage_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_screenshot_storage_component.h", 199);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __FILM_SCREENSHOT_STORAGE_COMPONENT_H__

