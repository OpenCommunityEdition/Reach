#pragma once
#ifndef __FILM_CONTROL_PAD_TAKE_SCREENSHOT_EVENT_HANDLER_COMPONENT_H__
#define __FILM_CONTROL_PAD_TAKE_SCREENSHOT_EVENT_HANDLER_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\event_handler_component.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_film_screenshot_storage_component;

class c_film_control_pad_take_screenshot_event_handler_component :
    public c_event_handler_component
{
public:
    c_film_control_pad_take_screenshot_event_handler_component(void);
    c_film_control_pad_take_screenshot_event_handler_component(
        c_film_control_pad_take_screenshot_event_handler_component const & other);

    c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> get_controller_index(void) const
    {
        return c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver>(m_controller_index);
    }

    void set_controller_index(c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index)
    {
        m_controller_index = controller_index;
    }

    c_film_screenshot_storage_component * get_screenshot_storage(void) const
    {
        return m_screenshot_storage;
    }

    void set_screenshot_storage(c_film_screenshot_storage_component * screenshot_storage)
    {
        m_screenshot_storage = screenshot_storage;
    }

    c_cui_string_id get_title_id(void) const
    {
        return c_cui_string_id(m_title_id);
    }

    void set_title_id(c_cui_string_id title_id)
    {
        m_title_id = title_id;
    }

    wchar_t const * get_title(void) const
    {
        return m_title.get_string();
    }

    void set_title(wchar_t const * text)
    {
        assert_decomp(text, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_control_pad_take_screenshot_event_handler_component.h", 43);
        m_title.set(text);
    }

    c_cui_string_id get_description_id(void) const
    {
        return c_cui_string_id(m_description_id);
    }

    void set_description_id(c_cui_string_id description_id)
    {
        m_description_id = description_id;
    }

    wchar_t const * get_description(void) const
    {
        return m_description.get_string();
    }

    void set_description(wchar_t const * text)
    {
        assert_decomp(text, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/film_control_pad_take_screenshot_event_handler_component.h", 48);
        m_description.set(text);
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
    c_film_screenshot_storage_component * m_screenshot_storage;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILM_CONTROL_PAD_TAKE_SCREENSHOT_EVENT_HANDLER_COMPONENT_H__

