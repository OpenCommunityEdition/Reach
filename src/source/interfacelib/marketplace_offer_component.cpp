/* ---------- headers */

#include "interfacelib\marketplace_offer_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\networking\online\online_guide.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_marketplace_offer_component_type_name = 0x001000B7,
    k_marketplace_offer_component_category = 9,
    k_marketplace_offer_property_marketplace_offer_id = 0x000E03D1,
    k_marketplace_offer_error_bad_controller = 0x00040038,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_marketplace_offer_component_properties[] =
{
    {
        { k_marketplace_offer_property_marketplace_offer_id, _cui_property_type_qword, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_marketplace_offer_component, unsigned __int64, &c_marketplace_offer_component::get_marketplace_offer_id>,
        cui_set_scalar_property_by_value<c_marketplace_offer_component, unsigned __int64, &c_marketplace_offer_component::set_marketplace_offer_id>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_marketplace_offer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_marketplace_offer_component_type_name,
    k_marketplace_offer_component_category,
    &cui_component_create<c_marketplace_offer_component>,
    &cui_component_clone<c_marketplace_offer_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_marketplace_offer_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_marketplace_offer_component_properties,
    sizeof(g_marketplace_offer_component_properties) / sizeof(g_marketplace_offer_component_properties[0]));

/* ---------- public code */

c_marketplace_offer_component::c_marketplace_offer_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_marketplace_offer_component>::get(),
        c_cui_class_property_table<c_marketplace_offer_component>::get_instance()),
    m_marketplace_offer_id(0)
{
}

c_marketplace_offer_component::c_marketplace_offer_component(c_marketplace_offer_component const & other) :
    c_event_handler_component(other),
    m_marketplace_offer_id(other.m_marketplace_offer_id)
{
}

unsigned __int64 c_marketplace_offer_component::get_marketplace_offer_id(void) const
{
    return m_marketplace_offer_id;
}

void c_marketplace_offer_component::set_marketplace_offer_id(unsigned __int64 marketplace_offer_id)
{
    m_marketplace_offer_id = marketplace_offer_id;
}

/* ---------- private code */

void c_marketplace_offer_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event)
{
    c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
    if (m_marketplace_offer_id == 0)
    {
        generate_event(_event_warning, "UI:marketplace_offer_component: marketplace offer id is not set or not valid");
    }
    if (get_mode() == _cui_component_mode_running && input_event != NULL)
    {
        e_controller_index controller_index = input_event->get_controller_index();
        long error_name = k_string_id_invalid;
        if (controller_index == k_no_controller)
        {
            error_name = k_marketplace_offer_error_bad_controller;
            controller_index = _controller_0;
        }
        else
        {
            c_controller_interface * controller = controller_get(controller_index);
            if (!controller->is_signed_in_to_live() || controller->is_guest())
            {
                error_name = k_marketplace_offer_error_bad_controller;
            }
            else
            {
                online_guide_show_marketplace_offer(controller_index, m_marketplace_offer_id);
            }
        }
        if (error_name != k_string_id_invalid)
        {
            user_interface_error_manager_get()->post_error(error_name, controller_index, false);
        }
    }
}
