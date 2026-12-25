/* ---------- headers */

#include "omaha\networking\session\network_session_parameters_game_variant.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\logic\network_session_interface.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\session\\network_session_parameters_game_variant.cpp"

/* ---------- constants */

enum
{
    k_game_variant_scrub_buffer_size = 0x5000
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_network_session_parameter_game_variant::set(c_game_variant const * variant)
{
    bool success = false;
    bool changed = false;

    if (set_allowed())
    {
        if (variant == NULL)
        {
            if (m_parameter_data.valid)
            {
                m_parameter_data.valid = false;
                memset(&m_parameter_data.game_variant, 0, sizeof(m_parameter_data.game_variant));
                set_update_required();
                validate();
                changed = true;
            }
            success = true;
        }
        else if (!variant_valid(variant))
        {
            generate_event(_event_error, "networking:session_parameters:chunked:game_variant: [%s] attempting to set invalid game variant", get_session_description());
            game_engine_variant_describe_invalidity(variant);
        }
        else
        {
            m_parameter_data.valid = true;
            if (!(variant->is_equal_to(&m_parameter_data.game_variant) && get_allowed()))
            {
                success = set_and_scrub_lossy_data(variant);
                if (!success)
                {
                    generate_event(_event_warning, "networking:session_parameters:chunked:game_variant: [%s] failed to encode/decode", get_session_description());
                }
                else
                {
                    set_update_required();
                    validate();
                    changed = true;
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
        generate_event(_event_warning, "networking:session_parameters:chunked:game_variant: [%s] failed to set [%s]", get_session_description(), get_set_denied_reason());
    }

    if (changed)
    {
        generate_event(_event_message, "networking:session_parameters:game_variant: variant status changed, notifying session interface to rebuild teams if we need to");
        network_session_interface_notify_game_variant_changed(m_session);
    }

    return success;
}

bool c_network_session_parameter_game_variant::request_change(c_game_variant const * variant)
{
    bool success = false;

    if (set_allowed())
    {
        success = set(variant);
    }
    else if (change_request_allowed())
    {
        if (variant == NULL)
        {
            m_request_data.valid = false;
            memset(&m_request_data.game_variant, 0, sizeof(m_request_data.game_variant));
        }
        else
        {
            m_request_data.valid = true;
            m_request_data.game_variant.copy_from_and_validate(variant);
#line 121
            vassert_tag_debug_untracked_jul_11_2011(121, game_engine_variant_is_valid(&m_request_data.game_variant), "game_engine_variant_is_valid(&m_change_request_data.game_variant)");
        }
        validate_request();
        if (!get_allowed() ||
            m_request_data.valid != m_parameter_data.valid ||
            (m_request_data.valid && memcmp(&m_request_data, &m_parameter_data, sizeof(s_network_session_parameter_game_variant)) != 0))
        {
            set_desires_change_request();
        }
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:chunked:game_variant: [%s] failed to request change, access denied [%s]", get_session_description(), get_change_request_denied_reason());
    }

    return success;
}

c_game_variant const * c_network_session_parameter_game_variant::get(void) const
{
    c_game_variant const * variant = NULL;

    if (get_allowed())
    {
        if (m_parameter_data.valid)
        {
            variant = &m_parameter_data.game_variant;
        }
    }
    else
    {
        generate_event(_event_warning, "networking:session_parameters:chunked:game_variant: [%s] can't get variant, unavailable", get_session_description());
    }

    return variant;
}

/* ---------- private code */

void c_network_session_parameter_game_variant::encode_update(
    c_bitstream * bitstream,
    s_network_session_parameter_game_variant const * variant)
{
    bitstream->write_bool("variant-valid", variant->valid);
    if (variant->valid)
    {
#line 178
        assert_tag_debug_untracked_jul_11_2011(178, variant_valid(&variant->game_variant));
        variant->game_variant.encode(bitstream);
    }
}

bool c_network_session_parameter_game_variant::decode_update(
    c_bitstream * bitstream,
    s_network_session_parameter_game_variant * variant)
{
    bool success = true;
    variant->valid = bitstream->read_bool("variant-valid");
    if (variant->valid)
    {
        success = success && variant->game_variant.decode(bitstream);
        success = success && variant_valid(&variant->game_variant);
    }
    else
    {
        memset(&variant->game_variant, 0, sizeof(variant->game_variant));
    }
    success = success && !bitstream->error_occurred();
    return success;
}

void c_network_session_parameter_game_variant::encode_change_request(
    c_bitstream * bitstream,
    s_network_session_parameter_game_variant const * variant)
{
    bitstream->write_bool("variant-valid", variant->valid);
    if (variant->valid)
    {
#line 215
        assert_tag_debug_untracked_jul_11_2011(215, variant_valid(&variant->game_variant));
        variant->game_variant.encode(bitstream);
    }
}

bool c_network_session_parameter_game_variant::decode_change_request(
    c_bitstream * bitstream,
    s_network_session_parameter_game_variant * variant)
{
    bool success = true;
    variant->valid = bitstream->read_bool("variant-valid");
    if (variant->valid)
    {
        success = success && variant->game_variant.decode(bitstream);
        success = success && variant_valid(&variant->game_variant);
    }
    else
    {
        memset(&variant->game_variant, 0, sizeof(variant->game_variant));
    }
    success = success && !bitstream->error_occurred();
    return success;
}

bool c_network_session_parameter_game_variant::lossy_compare(
    s_network_session_parameter_game_variant * left,
    s_network_session_parameter_game_variant * right)
{
    bool result = true;
    memset(left->m_pad_01, 0, sizeof(left->m_pad_01));
    memset(right->m_pad_01, 0, sizeof(right->m_pad_01));
    if (left->valid && right->valid)
    {
        result = left->game_variant.lossy_compare(&right->game_variant);
    }
    return result;
}

bool c_network_session_parameter_game_variant::set_and_scrub_lossy_data(c_game_variant const * variant)
{
    bool success = false;
    memset(&m_parameter_data.game_variant, 0, sizeof(m_parameter_data.game_variant));
    {
        unsigned char buffer[k_game_variant_scrub_buffer_size];
        c_bitstream packet(buffer, sizeof(buffer));
        packet.begin_writing(1);
        variant->encode(&packet);
        packet.finish_writing(NULL);
        packet.begin_reading();
        success = m_parameter_data.game_variant.decode(&packet);
        packet.finish_reading();
    }
    return success;
}

bool c_network_session_parameter_game_variant::variant_valid(c_game_variant const * variant)
{
    bool valid = false;
#line 293
    assert_tag_debug_untracked_jul_11_2011(293, variant);
    valid = variant->get_game_engine_index() != _game_engine_type_none && game_engine_variant_is_valid(variant);
    return valid;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
