/* ---------- headers */

#include "interfacelib\film_control_pad_take_screenshot_event_handler_component.h"

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\components\film_screenshot_storage_component.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\user_interface_error_manager.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\main\levels.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\saved_game_files.h"

/* ---------- constants */

enum
{
    k_cui_component_type_film_control_pad_take_screenshot_event_handler = 0x00100076,
    k_cui_component_category_event_handler = 13,
    k_string_id_content_need_profile_to_save = 0x000400A5,
    k_string_id_empty = 0,
    k_property_controller_index = 0x000E017E,
    k_property_screenshot_storage = 0x000E056B,
    k_property_title_id = 0x000E0641,
    k_property_title = 0x000E0640,
    k_property_description_id = 0x000E01DC,
    k_property_description = 0x000E01DB,
};

/* ---------- definitions */

/* ---------- prototypes */

s_content_item_metadata const * saved_film_manager_get_current_metadata(void);

/* ---------- globals */

static s_cui_object_property_table_entry g_film_control_pad_take_screenshot_event_handler_component_properties[] =
{
    {
        { k_property_controller_index, _cui_property_type_long, 3, &g_controller_index_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_control_pad_take_screenshot_event_handler_component, c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver>, &c_film_control_pad_take_screenshot_event_handler_component::get_controller_index>,
        cui_set_scalar_property_by_value<c_film_control_pad_take_screenshot_event_handler_component, c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver>, &c_film_control_pad_take_screenshot_event_handler_component::set_controller_index>,
    },
    {
        { k_property_screenshot_storage, _cui_property_type_component_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_control_pad_take_screenshot_event_handler_component, c_film_screenshot_storage_component *, &c_film_control_pad_take_screenshot_event_handler_component::get_screenshot_storage>,
        cui_set_scalar_property_by_value<c_film_control_pad_take_screenshot_event_handler_component, c_film_screenshot_storage_component *, &c_film_control_pad_take_screenshot_event_handler_component::set_screenshot_storage>,
    },
    {
        { k_property_title_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_control_pad_take_screenshot_event_handler_component, c_cui_string_id, &c_film_control_pad_take_screenshot_event_handler_component::get_title_id>,
        cui_set_scalar_property_by_value<c_film_control_pad_take_screenshot_event_handler_component, c_cui_string_id, &c_film_control_pad_take_screenshot_event_handler_component::set_title_id>,
    },
    {
        { k_property_title, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_control_pad_take_screenshot_event_handler_component, wchar_t const *, &c_film_control_pad_take_screenshot_event_handler_component::get_title>,
        cui_set_scalar_property_by_value<c_film_control_pad_take_screenshot_event_handler_component, wchar_t const *, &c_film_control_pad_take_screenshot_event_handler_component::set_title>,
    },
    {
        { k_property_description_id, _cui_property_type_string_id, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_control_pad_take_screenshot_event_handler_component, c_cui_string_id, &c_film_control_pad_take_screenshot_event_handler_component::get_description_id>,
        cui_set_scalar_property_by_value<c_film_control_pad_take_screenshot_event_handler_component, c_cui_string_id, &c_film_control_pad_take_screenshot_event_handler_component::set_description_id>,
    },
    {
        { k_property_description, _cui_property_type_const_wchar_ptr, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_film_control_pad_take_screenshot_event_handler_component, wchar_t const *, &c_film_control_pad_take_screenshot_event_handler_component::get_description>,
        cui_set_scalar_property_by_value<c_film_control_pad_take_screenshot_event_handler_component, wchar_t const *, &c_film_control_pad_take_screenshot_event_handler_component::set_description>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_film_control_pad_take_screenshot_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_film_control_pad_take_screenshot_event_handler,
    k_cui_component_category_event_handler,
    &cui_component_create<c_film_control_pad_take_screenshot_event_handler_component>,
    &cui_component_clone<c_film_control_pad_take_screenshot_event_handler_component>,
    &cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_film_control_pad_take_screenshot_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_film_control_pad_take_screenshot_event_handler_component_properties,
    NUMBEROF(g_film_control_pad_take_screenshot_event_handler_component_properties));

/* ---------- public code */

c_film_control_pad_take_screenshot_event_handler_component::c_film_control_pad_take_screenshot_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_film_control_pad_take_screenshot_event_handler_component>::get(),
        c_cui_class_property_table<c_film_control_pad_take_screenshot_event_handler_component>::get_instance()),
    m_controller_index(k_no_controller),
    m_title_id(k_string_id_invalid),
    m_description_id(k_string_id_invalid),
    m_title(),
    m_description(),
    m_screenshot_storage(NULL)
{
}

c_film_control_pad_take_screenshot_event_handler_component::c_film_control_pad_take_screenshot_event_handler_component(
    c_film_control_pad_take_screenshot_event_handler_component const & other) :
    c_event_handler_component(other),
    m_controller_index(other.m_controller_index),
    m_title_id(other.m_title_id),
    m_description_id(other.m_description_id),
    m_title(other.m_title),
    m_description(other.m_description),
    m_screenshot_storage(other.m_screenshot_storage)
{
}

s_content_item_metadata const * saved_film_manager_get_current_metadata(void)
{
    return NULL;
}

/* ---------- private code */

void c_film_control_pad_take_screenshot_event_handler_component::do_initialize(
    c_cui_update_context * update_context)
{
    c_cui_component::do_initialize(update_context);

    wchar_t map_name_buffer[64];
    if (m_controller_index >= 0 && m_controller_index < k_number_of_controllers)
    {
        s_game_options const * options = game_options_valid() ? game_options_get() : NULL;
        e_game_mode game_mode = _game_mode_none;
        e_gui_game_mode gui_game_mode = k_gui_game_mode_none;
        e_campaign_id campaign_id = _campaign_id_none;
        e_map_id map_id = _map_id_none;
        e_campaign_difficulty_level campaign_difficulty_level = _campaign_difficulty_level_normal;
        wchar_t const * map_name = L"";
        wchar_t const * game_variant_name = L"";

        if (options != NULL)
        {
            game_mode = options->game_mode;
            campaign_id = options->campaign_id;
            map_id = options->map_id;
            campaign_difficulty_level = options->campaign_difficulty;
            map_name = options->map_variant.get_const()->get_name();
            game_variant_name = options->game_variant.get_active_variant()->get_name();

            switch (game_mode)
            {
            case _game_mode_campaign:
            case _game_mode_survival:
                map_name = levels_get_map_name(campaign_id, map_id, map_name_buffer, NUMBEROF(map_name_buffer));
                break;
            }
        }

        if (s_content_item_metadata const * metadata = saved_film_manager_get_current_metadata())
        {
            gui_game_mode = metadata->general.gui_game_mode;
        }

        if (m_title.is_empty())
        {
            if (m_title_id != k_string_id_invalid && m_title_id != k_string_id_empty)
            {
                update_context->evaluate_string(this, m_title_id, m_title.get_buffer(), m_title.max_length());
            }
            else
            {
                saved_game_files_get_default_screenshot_save_name(
                    m_controller_index,
                    game_mode,
                    gui_game_mode,
                    map_name,
                    game_variant_name,
                    campaign_difficulty_level,
                    m_title.get_buffer(),
                    NUMBEROF(m_title.get_buffer()));
            }
        }

        if (m_description.is_empty())
        {
            if (m_description_id != k_string_id_invalid && m_description_id != k_string_id_empty)
            {
                update_context->evaluate_string(this, m_description_id, m_description.get_buffer(), m_description.max_length());
            }
            else
            {
                saved_game_files_get_default_screenshot_save_description(
                    m_controller_index,
                    game_mode,
                    gui_game_mode,
                    map_name,
                    game_variant_name,
                    campaign_difficulty_level,
                    m_description.get_buffer(),
                    NUMBEROF(m_description.get_buffer()));
            }
        }
    }
    else
    {
        generate_event(
            _event_warning,
            "cui:film_control_pad_take_screenshot_event_handler_component: ControllerIndex invalid; can't initialize default name and description");
    }
}

void c_film_control_pad_take_screenshot_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    c_input_event_component const * input_event = cui_dynamic_cast<c_input_event_component const *>(event);
    if (get_mode() != _cui_component_mode_running)
    {
        generate_event(
            _event_error,
            "cui:film_control_pad_take_screenshot_event_handler_component: Can't use in bonobo");
    }
    else if (m_screenshot_storage == NULL)
    {
        generate_event(
            _event_error,
            "cui:film_control_pad_take_screenshot_event_handler_component: missing screenshot storage");
    }
    else if (input_event == NULL)
    {
        generate_event(
            _event_error,
            "cui:film_control_pad_take_screenshot_event_handler_component: not an input event");
    }
    else
    {
        e_controller_index controller_index = input_event->get_controller_index();
        c_controller_interface * controller = controller_get(controller_index);
        if (controller->is_unsigned_in_user() || controller->is_guest())
        {
            user_interface_error_manager_get()->post_error(
                k_string_id_content_need_profile_to_save,
                controller_index,
                false);
            generate_event(
                _event_error,
                "cui:film_control_pad_take_screenshot_event_handler_component: I pity the fool; temp profiles can't take screenshots!");
        }
        else if (content_get_controller_state(controller_index) != _content_controller_state_ready)
        {
            user_interface_offer_opportunity_to_select_storage_device(controller_index, -1, -1);
        }
        else
        {
            m_screenshot_storage->save(controller_index, m_title.get_string(), m_description.get_string());
        }
    }
}
