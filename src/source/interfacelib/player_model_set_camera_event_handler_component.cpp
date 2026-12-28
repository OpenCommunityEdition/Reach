/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "interfacelib\player_model_set_camera_event_handler_component.h"
#include "interfacelib\user_interface_player_model_camera.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\user_interface_utilities.h"
#include "omaha\interface\widgets\player_model_widget.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_cui_component_type_player_model_set_camera_event_handler = 0x001000FE,
    k_cui_component_category_event_handler = 13,

    k_property_camera_name = 0x000E0067,
    k_property_controls_name = 0x000E0184,
    k_property_blend_time = 0x000E004D,
    k_property_player_configuration = 0x000E049D,
    k_property_spartan_biped_name_override = 0x000E05D6,
    k_property_elite_biped_name_override = 0x000E01F6,

    k_property_flag_write_only = 1,
    k_property_flag_read_write = 3,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_player_model_set_camera_event_handler_component_properties[] =
{
    {
        { k_property_camera_name, _cui_property_type_string_id, k_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::get_camera_name>,
        cui_set_scalar_property_by_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::set_camera_name>
    },
    {
        { k_property_controls_name, _cui_property_type_string_id, k_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::get_controls_name>,
        cui_set_scalar_property_by_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::set_controls_name>
    },
    {
        { k_property_blend_time, _cui_property_type_real, k_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_set_camera_event_handler_component, float, &c_player_model_set_camera_event_handler_component::get_blend_time>,
        cui_set_scalar_property_by_value<c_player_model_set_camera_event_handler_component, float, &c_player_model_set_camera_event_handler_component::set_blend_time>
    },
    {
        { k_property_player_configuration, _cui_property_type_player_configuration_ptr, k_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_set_camera_event_handler_component, s_player_configuration const *, &c_player_model_set_camera_event_handler_component::get_player_configuration>,
        cui_set_scalar_property_by_value<c_player_model_set_camera_event_handler_component, s_player_configuration const *, &c_player_model_set_camera_event_handler_component::set_player_configuration>
    },
    {
        { k_property_spartan_biped_name_override, _cui_property_type_string_id, k_property_flag_read_write, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::get_spartan_biped_name_override>,
        cui_set_scalar_property_by_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::set_spartan_biped_name_override>
    },
    {
        { k_property_elite_biped_name_override, _cui_property_type_string_id, k_property_flag_write_only, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::get_elite_biped_name_override>,
        cui_set_scalar_property_by_value<c_player_model_set_camera_event_handler_component, c_cui_string_id, &c_player_model_set_camera_event_handler_component::set_elite_biped_name_override>
    }
};

s_cui_component_description const c_cui_class_component_description<c_player_model_set_camera_event_handler_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    k_cui_component_type_player_model_set_camera_event_handler,
    k_cui_component_category_event_handler,
    cui_component_create<c_player_model_set_camera_event_handler_component>,
    cui_component_clone<c_player_model_set_camera_event_handler_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_player_model_set_camera_event_handler_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_player_model_set_camera_event_handler_component_properties,
    NUMBEROF(g_player_model_set_camera_event_handler_component_properties));

/* ---------- public code */

c_player_model_set_camera_event_handler_component::c_player_model_set_camera_event_handler_component(void) :
    c_event_handler_component(
        c_cui_class_component_description<c_player_model_set_camera_event_handler_component>::get(),
        c_cui_class_property_table<c_player_model_set_camera_event_handler_component>::get_instance()),
    m_player_configuration_valid(false),
    m_camera_name(NONE),
    m_controls_name(NONE),
    m_blend_time(-1.0f),
    m_spartan_biped_name_override(NONE),
    m_elite_biped_name_override(NONE)
{
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

c_cui_string_id c_player_model_set_camera_event_handler_component::get_camera_name(void) const
{
    return c_cui_string_id(m_camera_name);
}

void c_player_model_set_camera_event_handler_component::set_camera_name(c_cui_string_id camera_name)
{
    m_camera_name = camera_name;
}

c_cui_string_id c_player_model_set_camera_event_handler_component::get_controls_name(void) const
{
    return c_cui_string_id(m_controls_name);
}

void c_player_model_set_camera_event_handler_component::set_controls_name(c_cui_string_id controls_name)
{
    m_controls_name = controls_name;
}

float c_player_model_set_camera_event_handler_component::get_blend_time(void) const
{
    return m_blend_time;
}

void c_player_model_set_camera_event_handler_component::set_blend_time(float blend_time)
{
    m_blend_time = blend_time;
}

s_player_configuration const * c_player_model_set_camera_event_handler_component::get_player_configuration(void) const
{
    return &m_player_configuration;
}

void c_player_model_set_camera_event_handler_component::set_player_configuration(
    s_player_configuration const * player_configuration)
{
    if (player_configuration != NULL &&
        memcmp(&m_player_configuration, player_configuration, sizeof(m_player_configuration)) != 0)
    {
        memcpy(&m_player_configuration, player_configuration, sizeof(m_player_configuration));
        m_player_configuration_valid = true;
    }
}

c_cui_string_id c_player_model_set_camera_event_handler_component::get_spartan_biped_name_override(void) const
{
    return c_cui_string_id(m_spartan_biped_name_override);
}

void c_player_model_set_camera_event_handler_component::set_spartan_biped_name_override(c_cui_string_id spartan_biped_name_override)
{
    m_spartan_biped_name_override = spartan_biped_name_override;
}

c_cui_string_id c_player_model_set_camera_event_handler_component::get_elite_biped_name_override(void) const
{
    return c_cui_string_id(m_elite_biped_name_override);
}

void c_player_model_set_camera_event_handler_component::set_elite_biped_name_override(c_cui_string_id elite_biped_name_override)
{
    m_elite_biped_name_override = elite_biped_name_override;
}

/* ---------- private code */

void c_player_model_set_camera_event_handler_component::do_handle_event(
    c_cui_update_context * update_context,
    c_event_component * event)
{
    if (get_mode() == _cui_component_mode_running)
    {
        s_cui_player_model_camera_settings_definition const * cam_settings = NULL;
        s_cui_player_model_control_settings_definition const * ctrl_settings = NULL;
        long camera_name = m_camera_name;
        e_player_model_choice choice = _player_model_choice_spartan;
        if (m_player_configuration_valid)
        {
            choice = m_player_configuration.client.appearance.player_model_choice;
        }
        else
        {
            c_input_event_component * input_event = cui_dynamic_cast<c_input_event_component *>(event);
            bool has_model = false;
            if (input_event != NULL)
            {
                e_controller_index controller_index = input_event->get_controller_index();
                if (VALID_CONTROLLER(controller_index))
                {
                    c_controller_interface * controller = controller_get(controller_index);
                    c_player_profile_interface * player_profile = controller->get_player_profile_interface_writable();
                    if (player_profile != NULL)
                    {
                        s_player_configuration player_configuration;
                        memset(&player_configuration, 0, sizeof(player_configuration));
                        player_profile->get_player_appearance(&player_configuration.client.appearance);
                        choice = player_configuration.client.appearance.player_model_choice;
                        has_model = true;
                    }
                }
            }
            if (!has_model)
            {
                generate_event(_event_error, "ui: player_model_set_camera_event_handler_component: can't fetch model for controller, we may be setting the spartan camera for the elite.");
            }
        }

        if (camera_name == 1)
        {
            switch (choice)
            {
            case _player_model_choice_spartan:
                camera_name = 0x15E;
                break;
            case _player_model_choice_elite:
                camera_name = 0x0F9;
                break;
            }
        }

        c_player_model_widget::get_settings(&cam_settings, NULL, camera_name, NONE, NONE, NONE, NONE);
        c_player_model_widget::get_settings(NULL, &ctrl_settings, m_controls_name, camera_name, NONE, NONE, NONE);

        if (cam_settings != NULL && ctrl_settings != NULL)
        {
            s_player_model_camera_state camera_state;
            c_player_model_widget::calculate_camera_orientation(
                cam_settings,
                ctrl_settings,
                cam_settings->m_field_5C,
                0.0f,
                user_interface_get_player_appearance_biped(
                    choice,
                    m_spartan_biped_name_override,
                    m_elite_biped_name_override),
                &camera_state);
            user_interface_player_model_camera_get()->set_desired_camera_state(&camera_state, m_blend_time);
        }
        else
        {
            if (cam_settings == NULL)
            {
                generate_event(_event_warning, "UI:c_player_model_set_camera_event_handler_component: no camera matches the input name");
            }
            if (ctrl_settings == NULL)
            {
                generate_event(_event_warning, "UI:c_player_model_set_camera_event_handler_component: no controls match the input name");
            }
        }
    }
}
