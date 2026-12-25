/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_map_variant.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_map_variant.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_network_session_parameter_map_variant::set(c_map_variant const * map_variant)
{
    bool success = false;
    if (set_allowed())
    {
        if (map_variant == NULL)
        {
            if (m_parameter_data.valid)
            {
                m_parameter_data.valid = false;
                memset(&m_parameter_data.map_variant, 0, sizeof(m_parameter_data.map_variant));
                set_update_required();
                validate();
            }
            success = true;
        }
        else if (!variant_valid(map_variant))
        {
            generate_event(_event_error, "networking:session_parameters:chunked:map_variant: [%s] attempting to set invalid map variant", get_session_description());
        }
        else
        {
            m_parameter_data.valid = true;
            if (!m_parameter_data.map_variant.get_const()->is_equal_to(map_variant) || !get_allowed())
            {
                success = set_and_scrub_lossy_data(map_variant);
                if (!success)
                {
                    generate_event(_event_warning, "networking:session_parameters:chunked:map_variant: [%s] failed to encode/decode", get_session_description());
                }
                else
                {
                    m_parameter_data.map_variant.get()->validate();
                    set_update_required();
                    validate();
                }
            }
            else
            {
                success = true;
            }
            m_parameter_data.valid = success;
        }
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:chunked:map_variant: [%s] failed to set [%s]", get_session_description(), get_set_denied_reason());
    }
    return success;
}

c_map_variant const * c_network_session_parameter_map_variant::get(void) const
{
    c_map_variant const * map_variant = NULL;
    if (get_allowed())
    {
        if (m_parameter_data.valid)
        {
            map_variant = m_parameter_data.map_variant.get_const();
        }
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:chunked:map_variant: [%s] can't get map variant, unavailable", get_session_description());
    }
    return map_variant;
}

bool c_network_session_parameter_map_variant::request_change(c_map_variant const * map_variant)
{
    bool success = false;
    if (set_allowed())
    {
        success = set(map_variant);
    }
    else if (change_request_allowed())
    {
        if (map_variant == NULL)
        {
            m_request_data.valid = false;
            memset(&m_request_data.map_variant, 0, sizeof(m_request_data.map_variant));
        }
        else
        {
            m_request_data.valid = true;
            memcpy(&m_request_data.map_variant, map_variant, sizeof(c_map_variant));
            vassert_tag_debug_untracked_jul_11_2011(122, variant_valid(m_request_data.map_variant.get_const()), "variant_valid(m_change_request_data.map_variant.get_const())");
        }
        validate_request();
        if (!get_allowed() ||
            m_request_data.valid != m_parameter_data.valid ||
            (m_request_data.valid && memcmp(&m_request_data, &m_parameter_data, sizeof(s_network_session_parameter_map_variant)) != 0))
        {
            set_desires_change_request();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:chunked:map_variant: [%s] failed to request change, access denied [%s]", get_session_description(), get_change_request_denied_reason());
    }
    return success;
}

/* ---------- private code */

void c_network_session_parameter_map_variant::encode_update(
    c_bitstream * bitstream,
    s_network_session_parameter_map_variant const * map_variant)
{
    bitstream->write_bool("map-variant-valid", map_variant->valid);
    if (map_variant->valid)
    {
        map_variant->map_variant.get_const()->encode(bitstream);
    }
}

bool c_network_session_parameter_map_variant::decode_update(
    c_bitstream * bitstream,
    s_network_session_parameter_map_variant * map_variant)
{
    bool success = true;
    map_variant->valid = bitstream->read_bool("map-variant-valid");
    if (map_variant->valid)
    {
        success = success && map_variant->map_variant.get()->decode(bitstream);
    }
    else
    {
        memset(&map_variant->map_variant, 0, sizeof(map_variant->map_variant));
    }
    success = success && !bitstream->error_occurred();
    return success;
}

bool c_network_session_parameter_map_variant::set_and_scrub_lossy_data(c_map_variant const * map_variant)
{
    bool success = false;
    memset(&m_parameter_data.map_variant, 0, sizeof(m_parameter_data.map_variant));
    {
        unsigned char buffer[0x7000];
        c_bitstream packet(buffer, sizeof(buffer));
        packet.begin_writing(1);
        map_variant->encode(&packet);
        packet.finish_writing(NULL);
        packet.begin_reading();
        success = m_parameter_data.map_variant.get()->decode(&packet);
        packet.finish_reading();
    }
    return success;
}

bool c_network_session_parameter_map_variant::lossy_compare(
    s_network_session_parameter_map_variant * parameter,
    s_network_session_parameter_map_variant * compare_to)
{
    bool result = true;
    memset(parameter->m_pad_01, 0, sizeof(parameter->m_pad_01));
    memset(compare_to->m_pad_01, 0, sizeof(compare_to->m_pad_01));
    if (parameter->valid && compare_to->valid)
    {
        result = parameter->map_variant.get()->lossily_compare_to(compare_to->map_variant.get());
    }
    return result;
}

void c_network_session_parameter_map_variant::encode_change_request(
    c_bitstream * bitstream,
    s_network_session_parameter_map_variant const * map_variant)
{
    encode_update(bitstream, map_variant);
}

bool c_network_session_parameter_map_variant::decode_change_request(
    c_bitstream * bitstream,
    s_network_session_parameter_map_variant * map_variant)
{
    return decode_update(bitstream, map_variant);
}

bool c_network_session_parameter_map_variant::variant_valid(c_map_variant const * map_variant)
{
    bool valid = false;
    assert_tag_debug_untracked_jul_11_2011(244, map_variant);
    valid = map_variant->get_version() == k_map_variant_version;
    return valid;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
