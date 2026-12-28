/* ---------- headers */

#include "interfacelib\player_model_update_new_item_record_event_handler_component.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\math\integer_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\tag_files\string_ids.h"

/* ---------- constants */

enum
{
    k_cui_component_type_player_model_update_new_item_record_event_handler = 0x001000FF,
    k_cui_component_category_event_handler = 13,
    k_string_id_purchased_event = 0x000E052F,
    k_cui_property_flags_read_only = 2,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_player_model_update_new_item_record_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_player_model_update_new_item_record_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_player_model_update_new_item_record_event_handler_component>,
    &cui_component_clone<c_player_model_update_new_item_record_event_handler_component>,
    &cui_component_destroy,
};

static s_cui_object_property_table_entry g_player_model_update_new_item_record_event_handler_property_entries[] =
{
    {
        {
            k_string_id_purchased_event,
            _cui_property_type_component_ptr,
            k_cui_property_flags_read_only,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_player_model_update_new_item_record_event_handler_component,
            c_input_event_component *,
            &c_player_model_update_new_item_record_event_handler_component::get_purchased_event>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_update_new_item_record_event_handler_component>::g_instance(
    g_player_model_update_new_item_record_event_handler_property_entries,
    sizeof(g_player_model_update_new_item_record_event_handler_property_entries) / sizeof(g_player_model_update_new_item_record_event_handler_property_entries[0]));

/* ---------- public code */

c_player_model_update_new_item_record_event_handler_component::c_player_model_update_new_item_record_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_player_model_update_new_item_record_event_handler_component>::get(),
        c_cui_class_property_table<c_event_handler_component>::get_instance()),
    m_purchased_event(NULL)
{
}

c_player_model_update_new_item_record_event_handler_component::c_player_model_update_new_item_record_event_handler_component(
    c_player_model_update_new_item_record_event_handler_component const & other) :
    c_event_handler_component(other),
    m_purchased_event(other.m_purchased_event)
{
}

c_player_model_update_new_item_record_event_handler_component::~c_player_model_update_new_item_record_event_handler_component(void)
{
    if (m_purchased_event != NULL)
    {
        ui_track_delete(m_purchased_event);
        m_purchased_event = NULL;
    }
}

c_input_event_component * c_player_model_update_new_item_record_event_handler_component::get_purchased_event(void) const
{
    return m_purchased_event;
}

/* ---------- private code */

void c_player_model_update_new_item_record_event_handler_component::do_update(
    c_cui_update_context * update_context)
{
    c_event_handler_component::do_update(update_context);

    if (get_mode() == _cui_component_mode_running && m_purchased_event != NULL)
    {
        ui_track_delete(m_purchased_event);
        m_purchased_event = NULL;
    }
}

void c_player_model_update_new_item_record_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
        if (input_event != NULL)
        {
            s_purchasable_item_handle item_handle;
            e_controller_index controller_index = input_event->get_controller_index();
            if (VALID_CONTROLLER(controller_index))
            {
                c_controller_interface * controller = controller_get(controller_index);
                c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
                if (player_profile != NULL)
                {
                    c_big_flags<256> previously_viewed_flags;
                    c_big_flags<256> currently_viewed_flags;
                    previously_viewed_flags = player_profile->get_viewed_purchase_flags();
                    e_purchase_category category;
                    make_currently_viewed_flags(controller_index, currently_viewed_flags, previously_viewed_flags, &category);
                    player_profile->set_viewed_purchase_flags(currently_viewed_flags, true);
                    if (category != _purchase_category_none)
                    {
                        c_cui_input_event purchased_input_event(_event_type_none, controller_index, k_number_of_controller_components, 0);
                        c_input_event_component::create_or_update(&m_purchased_event, &purchased_input_event);
                        if (m_purchased_event != NULL)
                        {
                            long event_name = cookie_purchase_get_string_id_for_purchase_category(category);
                            if (event_name != k_string_id_invalid)
                            {
                                m_purchased_event->set_event_name(event_name);
                            }
                        }
                    }
                }
            }
        }
    }
}

void c_player_model_update_new_item_record_event_handler_component::make_currently_viewed_flags(
    e_controller_index controller_index,
    c_big_flags<256> & currently_viewed_flags,
    c_big_flags<256> const & previously_viewed_flags,
    e_purchase_category * out_category)
{
    s_purchasable_family_handle family_handle;
    s_purchasable_item_handle item;
    long category_index;
    long family_count;
    long count;
    currently_viewed_flags.clear();
    *out_category = _purchase_category_none;

    for (category_index = 0; category_index < k_purchase_category_count; category_index++)
    {
        family_count = cookie_purchase_get_family_count_in_category(static_cast<e_purchase_category>(category_index));
        for (long family_index = 0; family_index < int_max(1, family_count); family_index++)
        {
            if (family_count < 1)
            {
                count = cookie_purchase_get_top_level_item_count_in_category(static_cast<e_purchase_category>(category_index));
            }
            else
            {
                family_handle = cookie_purchase_get_family_handle(static_cast<e_purchase_category>(category_index), family_index);
                count = cookie_purchase_get_family_item_count(family_handle);
            }

            for (long item_index = 0; item_index < count; item_index++)
            {
                if (family_count < 1)
                {
                    item = cookie_purchase_get_top_level_item_handle(static_cast<e_purchase_category>(category_index), item_index);
                }
                else
                {
                    item = cookie_purchase_get_family_item_handle(family_handle, item_index);
                }

                long absolute_index = cookie_purchase_item_get_absolute_index(item);
                if (absolute_index != NONE && cookie_purchase_item_is_visible(controller_index, item))
                {
                    currently_viewed_flags.set(absolute_index, true);
                    if (!previously_viewed_flags.test(absolute_index))
                    {
                        *out_category = static_cast<e_purchase_category>(category_index);
                    }
                }
            }
        }
    }
}
