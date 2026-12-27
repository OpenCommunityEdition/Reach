/* ---------- headers */

#include "interfacelib\discard_screenshot_component.h"

#include "omaha\interface\components\film_screenshot_storage_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_discard_screenshot_component_type_name = 0x0010003E,
    k_discard_screenshot_component_category = 9,
    k_discard_screenshot_property_screenshot_storage = 0x000E056B,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_discard_screenshot_component_properties[] =
{
    {
        { k_discard_screenshot_property_screenshot_storage, _cui_property_type_component_ptr, 1, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_discard_screenshot_component, c_film_screenshot_storage_component *, &c_discard_screenshot_component::get_screenshot_storage>,
        cui_set_scalar_property_by_value<c_discard_screenshot_component, c_film_screenshot_storage_component *, &c_discard_screenshot_component::set_screenshot_storage>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_discard_screenshot_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_discard_screenshot_component_type_name,
    k_discard_screenshot_component_category,
    &cui_component_create<c_discard_screenshot_component>,
    &cui_component_clone<c_discard_screenshot_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_discard_screenshot_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_discard_screenshot_component_properties,
    sizeof(g_discard_screenshot_component_properties) / sizeof(g_discard_screenshot_component_properties[0]));

/* ---------- public code */

c_discard_screenshot_component::c_discard_screenshot_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_discard_screenshot_component>::get(),
        c_cui_class_property_table<c_discard_screenshot_component>::get_instance()),
    m_screenshot_storage(NULL)
{
}

c_discard_screenshot_component::c_discard_screenshot_component(c_discard_screenshot_component const & other) :
    c_event_handler_component(other),
    m_screenshot_storage(other.m_screenshot_storage)
{
}

/* ---------- private code */

void c_discard_screenshot_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running && m_screenshot_storage != NULL)
    {
        m_screenshot_storage->discard();
    }
}
