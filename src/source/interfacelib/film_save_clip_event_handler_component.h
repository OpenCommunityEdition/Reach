#pragma once
#ifndef __FILM_SAVE_CLIP_EVENT_HANDLER_COMPONENT_H__
#define __FILM_SAVE_CLIP_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_save_clip_event_handler_component.h" 

/* ---------- constants */

/* ---------- definitions */

typedef c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> t_film_save_clip_controller_index;

class c_film_save_clip_event_handler_component :
    public c_event_handler_component
{
public:
    c_film_save_clip_event_handler_component(void);
    c_film_save_clip_event_handler_component(c_film_save_clip_event_handler_component const & other);

    t_film_save_clip_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }

    void set_controller_index(t_film_save_clip_controller_index controller_index)
    {
        m_controller_index = controller_index;
    }

    c_cui_string_id get_title_id(void) const
    {
        return m_title_id;
    }

    void set_title_id(c_cui_string_id title_id)
    {
        m_title_id = title_id;
    }

    wchar_t const * get_title(void) const
    {
        return m_title.get_string();
    }

    void set_title(wchar_t const * title)
    {
        assert_tag_debug_untracked_jul_11_2011(36, title);
        m_title.set(title);
    }

    c_cui_string_id get_description_id(void) const
    {
        return m_description_id;
    }

    void set_description_id(c_cui_string_id description_id)
    {
        m_description_id = description_id;
    }

    wchar_t const * get_description(void) const
    {
        return m_description.get_string();
    }

    void set_description(wchar_t const * description)
    {
        assert_tag_debug_untracked_jul_11_2011(41, description);
        m_description.set(description);
    }

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    e_controller_index m_controller_index;
    long m_title_id;
    long m_description_id;
    c_static_wchar_string<256> m_title;
    c_static_wchar_string<256> m_description;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __FILM_SAVE_CLIP_EVENT_HANDLER_COMPONENT_H__

