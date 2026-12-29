/* ---------- headers */

#include "interfacelib\network_status_component.h"

#include <string.h>

#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\interface\c_controller.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\logic\network_bandwidth.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_control.h"
#include "omaha\units\units.h"

/* ---------- constants */

enum
{
    k_network_status_component_type_name = 0x001000CA,
    k_network_status_component_category = 9,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_cui_long_property_enum_table::s_entry const g_quality_rating_enum_entries[] =
{
    { c_network_status_component::_quality_rating_unknown, 0x00000138 },
    { c_network_status_component::_quality_rating_poor, 0x000201A4 },
    { c_network_status_component::_quality_rating_moderate, 0x000201A9 },
    { c_network_status_component::_quality_rating_good, 0x000201A6 },
};

static c_cui_long_property_enum_table g_quality_rating_enum_table(
    g_quality_rating_enum_entries,
    sizeof(g_quality_rating_enum_entries) / sizeof(g_quality_rating_enum_entries[0]));

static s_cui_object_property_table_entry g_network_status_component_properties[] =
{
    {
        { 0x000E0457, _cui_property_type_long, 2, &g_quality_rating_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_network_status_component,
            c_enum<c_network_status_component::e_quality_rating, unsigned char, c_network_status_component::_quality_rating_unknown, c_network_status_component::k_quality_rating_count>,
            &c_network_status_component::get_nat_rating>,
        0
    },
    {
        { 0x000E0040, _cui_property_type_long, 2, &g_quality_rating_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_network_status_component,
            c_enum<c_network_status_component::e_quality_rating, unsigned char, c_network_status_component::_quality_rating_unknown, c_network_status_component::k_quality_rating_count>,
            &c_network_status_component::get_bandwidth_rating>,
        0
    },
    {
        { 0x000E047B, _cui_property_type_long, 2, &g_quality_rating_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_network_status_component,
            c_enum<c_network_status_component::e_quality_rating, unsigned char, c_network_status_component::_quality_rating_unknown, c_network_status_component::k_quality_rating_count>,
            &c_network_status_component::get_packet_loss_rating>,
        0
    },
    {
        { 0x000E066C, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_network_status_component,
            wchar_t const *,
            &c_network_status_component::get_url>,
        0
    },
    {
        { 0x000E017E, _cui_property_type_long, 3, &g_controller_index_enum_table },
        0,
        cui_get_scalar_property_by_return_value<
            c_network_status_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_network_status_component::get_controller_index>,
        cui_set_scalar_property_by_value<
            c_network_status_component,
            c_enum<e_controller_index, short, k_no_controller, k_any_controller>,
            &c_network_status_component::set_controller_index>
    },
    {
        { 0x000E05C7, _cui_property_type_const_char_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<
            c_network_status_component,
            char const *,
            &c_network_status_component::get_sneakernet_code>,
        0
    },
};

s_cui_component_description const c_cui_class_component_description<c_network_status_component>::g_instance =
{
    0,
    k_network_status_component_type_name,
    k_network_status_component_category,
    &cui_component_create<c_network_status_component>,
    &cui_component_clone<c_network_status_component>,
    &cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_network_status_component>::g_instance(
    g_network_status_component_properties,
    sizeof(g_network_status_component_properties) / sizeof(g_network_status_component_properties[0]));

/* ---------- public code */

c_network_status_component::c_network_status_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_network_status_component>::get(),
        c_cui_class_property_table<c_network_status_component>::get_instance()),
    m_nat_rating(_quality_rating_unknown),
    m_bandwidth_rating(_quality_rating_unknown),
    m_packet_loss_rating(_quality_rating_unknown),
    m_url(),
    m_controller_index(k_no_controller),
    m_player_xuid(0),
    m_sneakernet_code()
{
    memset(&m_player_appearance, 0, sizeof(m_player_appearance));
}

c_network_status_component::c_network_status_component(c_network_status_component const & other) :
    c_cui_object_component(other),
    m_nat_rating(other.m_nat_rating),
    m_bandwidth_rating(other.m_bandwidth_rating),
    m_packet_loss_rating(other.m_packet_loss_rating),
    m_url(other.m_url),
    m_controller_index(other.m_controller_index),
    m_player_xuid(other.m_player_xuid),
    m_player_appearance(other.m_player_appearance),
    m_sneakernet_code(other.m_sneakernet_code)
{
}

/* ---------- private code */

void c_network_status_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (get_mode() == _cui_component_mode_running)
    {
        bool clear_sneakernet_code = true;
        if (m_controller_index >= _controller_0 && m_controller_index < k_number_of_controllers)
        {
            c_controller_interface * controller = controller_get(m_controller_index);
            c_player_profile_interface * profile = controller->get_player_profile_interface_writable();
            if (profile != 0)
            {
                unsigned __int64 xuid = controller->get_player_xuid();
                s_player_appearance appearance;
                profile->get_player_appearance(&appearance);
                if (xuid != m_player_xuid || memcmp(&appearance, &m_player_appearance, sizeof(s_player_appearance)) != 0)
                {
                    generate_event(_event_message, "cui:network_status_component: updating sneakernet code for controller %d", m_controller_index);
                    m_sneakernet_code.clear();
                    player_appearance_encode_for_sneakernet(&appearance, &xuid, &m_sneakernet_code);
                    m_player_xuid = xuid;
                    memcpy(&m_player_appearance, &appearance, sizeof(s_player_appearance));
                }
                clear_sneakernet_code = false;
            }
        }
        if (clear_sneakernet_code)
        {
            m_sneakernet_code.clear();
        }
        update_items();
    }
}

void c_network_status_component::update_items(void)
{
    s_network_configuration_sub_1BC0 const * config = &get_network_configuration().sub_1BC0;
    m_url.set(config->m_string_1BF8);
    if (!online_is_connected_to_live())
    {
        m_packet_loss_rating = _quality_rating_unknown;
        m_bandwidth_rating = _quality_rating_unknown;
        m_nat_rating = _quality_rating_unknown;
        return;
    }

    s_network_quality const * quality = network_bandwidth_get_quality();
    m_packet_loss_rating = _quality_rating_unknown;
    m_bandwidth_rating = _quality_rating_unknown;
    if (quality->m_estimated.m_estimated_upstream_bps_reliability >= config->m_f32_1BF4)
    {
        e_quality_rating packet_loss_rating = _quality_rating_unknown;
        float clamped_packet_loss = ((quality->m_estimated.m_estimated_packet_loss_pct > 1.0f ? quality->m_estimated.m_estimated_packet_loss_pct : 1.0f) < 100.0f
            ? (quality->m_estimated.m_estimated_packet_loss_pct > 1.0f ? quality->m_estimated.m_estimated_packet_loss_pct : 1.0f)
            : 100.0f);
        float mapped_loss = real_map_linear_intervals(config->m_f32_1BC0, config->m_f32_1BC4, 0.0f, 100.0f, clamped_packet_loss);
        float host_badness_pct = ((quality->m_estimated.m_host_badness_pct > 1.0f ? quality->m_estimated.m_host_badness_pct : 1.0f) < 100.0f
            ? (quality->m_estimated.m_host_badness_pct > 1.0f ? quality->m_estimated.m_host_badness_pct : 1.0f)
            : 100.0f);
        float host_mapped = real_map_linear_intervals(config->m_f32_1BCC, config->m_f32_1BD0, 0.0f, 100.0f, host_badness_pct);
        float client_badness_clamped = ((quality->m_estimated.m_client_badness_pct > 1.0f ? quality->m_estimated.m_client_badness_pct : 1.0f) < 100.0f
            ? (quality->m_estimated.m_client_badness_pct > 1.0f ? quality->m_estimated.m_client_badness_pct : 1.0f)
            : 100.0f);
        float mapped_client = real_map_linear_intervals(config->m_f32_1BD8, config->m_f32_1BDC, 0.0f, 100.0f, client_badness_clamped);
        float total = (config->m_f32_1BC8 + config->m_f32_1BD4) + config->m_f32_1BE0;
        float combined_badness =
            (mapped_loss * (config->m_f32_1BC8 / total)) +
            (host_mapped * (config->m_f32_1BD4 / total)) +
            (mapped_client * (config->m_f32_1BE0 / total));
        combined_badness = ((combined_badness > 0.0f ? combined_badness : 0.0f) < 1.0f
            ? (combined_badness > 0.0f ? combined_badness : 0.0f)
            : 1.0f);
        if (combined_badness > config->m_f32_1BEC)
        {
            packet_loss_rating = _quality_rating_poor;
        }
        else if (combined_badness > config->m_f32_1BF0)
        {
            packet_loss_rating = _quality_rating_moderate;
        }
        else
        {
            packet_loss_rating = _quality_rating_good;
        }
        m_packet_loss_rating = packet_loss_rating;

        e_quality_rating bandwidth_rating = _quality_rating_unknown;
        if (static_cast<float>(quality->m_estimated.m_estimated_upstream_bps) < config->m_f32_1BEC)
        {
            bandwidth_rating = _quality_rating_poor;
        }
        else if (static_cast<float>(quality->m_estimated.m_estimated_upstream_bps) < config->m_f32_1BF0)
        {
            bandwidth_rating = _quality_rating_moderate;
        }
        else
        {
            bandwidth_rating = _quality_rating_good;
        }
        m_bandwidth_rating = bandwidth_rating;
    }

    {
        e_online_nat_type nat_type = online_get_nat_type();
        e_quality_rating rating = _quality_rating_unknown;
        switch (nat_type)
        {
        case 0:
            rating = _quality_rating_unknown;
            break;
        case 1:
            rating = _quality_rating_good;
            break;
        case 2:
            rating = _quality_rating_moderate;
            break;
        case 3:
            rating = _quality_rating_poor;
            break;
        }
        m_nat_rating = rating;
    }
}
