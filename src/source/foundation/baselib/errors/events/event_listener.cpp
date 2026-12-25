#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\errors\\events\\event_listener.cpp"

/* ---------- headers */

#include "foundation\baselib\errors\events\event_listener.h"
#include "foundation\baselib\errors\events\event_globals.h"
#include "foundation\baselib\errors\events\event_manager.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_event_listener::c_event_listener(void)
{
    m_category_name.clear();
    m_category_index = k_event_category_invalid;
    m_listener_index = k_event_listener_invalid;
}

c_event_listener::c_event_listener(char const * category_name)
{
    m_category_name.set(category_name);
    m_category_index = k_event_category_invalid;
    m_listener_index = k_event_listener_invalid;
}

c_event_listener::~c_event_listener(void)
{
    if (m_listener_index != k_event_listener_invalid)
    {
        unregister_listener();
    }
}

char const * c_event_listener::get_category_name(void) const
{
    return m_category_name.get_string();
}

void c_event_listener::set_category_name(char const * category_name)
{
    bool registered = m_listener_index != k_event_listener_invalid;

    assert_tag_debug_untracked_jul_11_2011(54, category_name!=NULL);
    if (registered)
    {
        unregister_listener();
    }
    m_category_name.set(category_name);
    if (registered)
    {
        register_listener();
    }
}

e_event_category c_event_listener::get_category_index(void) const
{
    return m_category_index;
}

e_event_listener c_event_listener::get_listener_index(void) const
{
    return m_listener_index;
}

void c_event_listener::set_category_index(e_event_category index)
{
    m_category_index = index;
}

void c_event_listener::set_listener_index(e_event_listener index)
{
    m_listener_index = index;
}

void c_event_listener::register_listener(void)
{
    bool registered = events_register_listener(this);
    vassert_tag_debug_untracked_jul_11_2011(98, registered, "tried to register an event listener before event system was initialized");
}

void c_event_listener::unregister_listener(void)
{
    events_unregister_listener(this);
}

/* ---------- private code */
