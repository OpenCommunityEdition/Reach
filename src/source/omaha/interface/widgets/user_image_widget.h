#ifndef __USER_IMAGE_WIDGET_H__
#define __USER_IMAGE_WIDGET_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"

/* ---------- constants */

/* ---------- definitions */

class c_user_image_widget :
    public c_cui_component
{
public:
    bool allocate_image(void);
    void release_image(void);
    c_custom_bitmap_ptr const & get_image(void) const;

protected:
    unsigned char m_widget_storage[0x1C0 - sizeof(c_cui_component)];
    c_custom_bitmap_ptr m_image; // 0x1C0
};

/* ---------- prototypes */

extern bool cui_property_value_get(s_cui_property_value const * property_value, c_user_image_widget ** out_user_image_widget);
extern void cui_property_value_set(s_cui_property_value * property_value, c_user_image_widget * value);

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/widgets/user_image_widget.h"

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_user_image_widget ** out_user_image_widget)
{
    assert_tag_debug_untracked_jul_11_2011(65, property_value);
    assert_tag_debug_untracked_jul_11_2011(66, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(67, out_user_image_widget);
    *out_user_image_widget = cui_dynamic_cast<c_user_image_widget *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_user_image_widget * value)
{
    assert_tag_debug_untracked_jul_11_2011(77, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __USER_IMAGE_WIDGET_H__


