/* ---------- headers */

#include "omaha\networking\replication\replication_encoding.h"

#include "blamlib\aim_assist_encoding.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\player_control.h"
#include "omaha\game\players.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\replication\replication_entity.h"
#include "omaha\simulation\game_interface\simulation_game_entities.h"
#include "omaha\simulation\game_interface\simulation_game_items.h"
#include "omaha\simulation\game_interface\simulation_game_objects.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_object_glue.h"
#include "omaha\units\units.h"

#include <stddef.h>
#include <string.h>

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_encoding.cpp"

/* ---------- constants */

static float const k_player_action_autoaim_level_minimum = 0.0f;
static float const k_object_translational_velocity_magnitude_maximum = 350.0f;
static float const k_object_translational_velocity_magnitude_minimum = 0.03f;
static float const k_object_angular_velocity_magnitude_maximum = 30.0f;
static float const k_object_angular_velocity_magnitude_minimum = 0.03f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void player_motion_encode(c_bitstream * packet, s_player_motion const * motion)
{
    assert_tag_debug_untracked_jul_11_2011(41, packet);
    assert_tag_debug_untracked_jul_11_2011(42, motion);
    assert_tag_debug_untracked_jul_11_2011(43, player_motion_valid(motion));

    packet->write_integer("control-context", motion->control_context, 1);

    if (motion->control_context == _player_action_control_context_unit)
    {
        packet->write_integer("control-context-identifier", motion->control_context_identifier, get_player_action_control_context_identifier_bits());
    }

    unit_throttle_encode(packet, &motion->throttle, motion->primary_trigger);

    if (motion->secondary_trigger != 0.0f)
    {
        packet->write_bool("secondary_trigger_exists", true);
        packet->write_quantized_real_fast<t_quantize_real_float<0, 1>, t_quantize_real_float<1, 1>, 5, false, true>("secondary_trigger", motion->secondary_trigger);
    }
    else
    {
        packet->write_bool("secondary_trigger_exists", false);
    }

    packet->write_bool("motion-flags-exist", motion->motion_flags != 0);

    if (motion->motion_flags != 0)
    {
        long motion_flag_bits = game_engine_is_sandbox() ? k_player_motion_flag_count_sandbox : k_player_motion_flag_count;
        unsigned short encoded_motion_flags = static_cast<unsigned short>(motion->motion_flags & static_cast<unsigned long>(FLAG_64(motion_flag_bits) - 1));
        packet->write_integer("motion-flags", encoded_motion_flags, motion_flag_bits);
    }

    if (motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_primary] ||
        motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_secondary] ||
        motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_primary] ||
        motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_secondary] ||
        (motion->predicted_aim_assist_valid && game_is_predicted()))
    {
        packet->write_bool("any_predicted_weapon_fire", true);
        packet->write_bool("primary-predicted-fire-primary", motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_primary]);
        packet->write_bool("primary-predicted-fire-secondary", motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_secondary]);
        packet->write_bool("secondary-predicted-fire-primary", motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_primary]);
        packet->write_bool("secondary-predicted-fire-secondary", motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_secondary]);
        packet->write_index<k_maximum_weapon_set_identifiers>("weapon-set-identifier", motion->weapon_set_identifier);

        if (motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_primary] ||
            motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_secondary])
        {
            packet->write_index<k_maximum_weapons_per_unit>("primary-weapon-index", motion->weapon_set.weapon_indices[_unit_weapon_set_primary]);
        }

        if (motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_primary] ||
            motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_secondary])
        {
            packet->write_index<k_maximum_weapons_per_unit>("secondary-weapon-index", motion->weapon_set.weapon_indices[_unit_weapon_set_secondary]);
        }

        predicted_aim_assist_encode(packet, &motion->predicted_aim_assist, motion->predicted_aim_assist_valid, _aim_assist_encoding_precision_0);
    }
    else
    {
        packet->write_bool("any_predicted_weapon_fire", false);
    }
}

bool player_motion_decode(c_bitstream * packet, s_player_motion * motion)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(135, packet);
    assert_tag_debug_untracked_jul_11_2011(136, motion);

    memset(motion, 0, sizeof(*motion));
    motion->control_context_identifier = static_cast<unsigned char>(NONE);
    motion->weapon_set_identifier = NONE;
    motion->weapon_set.weapon_indices[_unit_weapon_set_primary] = NONE;
    motion->weapon_set.weapon_indices[_unit_weapon_set_secondary] = NONE;

    motion->control_context = static_cast<e_player_action_control_context>(packet->read_integer("control-context", 1));

    if (motion->control_context == _player_action_control_context_unit)
    {
        motion->control_context_identifier = static_cast<unsigned char>(packet->read_integer("control-context-identifier", get_player_action_control_context_identifier_bits()));
    }

    unit_throttle_decode(packet, &motion->throttle, &motion->primary_trigger);

    if (packet->read_bool("secondary_trigger_exists"))
    {
        motion->secondary_trigger = packet->read_quantized_real("secondary_trigger", 0.0f, 1.0f, 5, false, true);
    }

    if (packet->read_bool("motion-flags-exist"))
    {
        long motion_flag_bits = game_engine_is_sandbox() ? k_player_motion_flag_count_sandbox : k_player_motion_flag_count;
        motion->motion_flags = static_cast<unsigned short>(packet->read_integer("motion-flags", motion_flag_bits));
    }

    if (packet->read_bool("any_predicted_weapon_fire"))
    {
        motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_primary] = packet->read_bool("primary-predicted-fire-primary");
        motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_secondary] = packet->read_bool("primary-predicted-fire-secondary");
        motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_primary] = packet->read_bool("secondary-predicted-fire-primary");
        motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_secondary] = packet->read_bool("secondary-predicted-fire-secondary");
        motion->weapon_set_identifier = static_cast<short>(packet->read_index<k_maximum_weapon_set_identifiers>("weapon-set-identifier"));

        if (motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_primary] ||
            motion->predicted_weapon_fire[_unit_weapon_set_primary][_weapon_trigger_secondary])
        {
            motion->weapon_set.weapon_indices[_unit_weapon_set_primary] = static_cast<char>(packet->read_index<k_maximum_weapons_per_unit>("primary-weapon-index"));
            motion->weapon_set_flags.set(_weapon_set_primary_weapon_valid_bit, true);
        }

        if (motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_primary] ||
            motion->predicted_weapon_fire[_unit_weapon_set_secondary][_weapon_trigger_secondary])
        {
            motion->weapon_set.weapon_indices[_unit_weapon_set_secondary] = static_cast<char>(packet->read_index<k_maximum_weapons_per_unit>("secondary-weapon-index"));
            motion->weapon_set_flags.set(_weapon_set_secondary_weapon_valid_bit, true);
        }

        success = success && predicted_aim_assist_decode(packet, &motion->predicted_aim_assist, _aim_assist_encoding_precision_0);
    }

    success = success && player_motion_valid(motion);
    return success;
}

bool player_motion_compare(s_player_motion const * motion1, s_player_motion * motion2)
{
    bool equal = true;

    assert_tag_debug_untracked_jul_11_2011(213, motion1);
    assert_tag_debug_untracked_jul_11_2011(214, motion2);

    unit_throttle_compare(&motion1->throttle, motion1->primary_trigger, &motion2->throttle, &motion2->primary_trigger);
    equal = equal && predicted_aim_assist_compare(&motion1->predicted_aim_assist, &motion2->predicted_aim_assist);

    return equal;
}

bool player_motion_valid(s_player_motion const * motion)
{
    bool valid = true;

    valid = valid && motion != NULL;
    valid = valid && VALID_INDEX(motion->control_context, k_player_action_control_context_count);

    if (valid && motion->control_context == _player_action_control_context_unit)
    {
        valid = valid && VALID_INDEX(motion->control_context_identifier, FLAG(get_player_action_control_context_identifier_bits()));
    }
    else
    {
        valid = valid && motion->control_context_identifier == static_cast<unsigned char>(NONE);
    }

    valid = valid && valid_real_vector2d(&motion->throttle);
    valid = valid && fabs(motion->throttle.i) <= 1.0f;
    valid = valid && fabs(motion->throttle.j) <= 1.0f;
    valid = valid && (motion->motion_flags & ~static_cast<unsigned long>(FLAG_64(k_player_motion_flag_count_sandbox) - 1)) == 0;
    valid = valid && (motion->weapon_set.weapon_indices[_unit_weapon_set_primary] == NONE || VALID_INDEX(motion->weapon_set.weapon_indices[_unit_weapon_set_primary], k_maximum_weapons_per_unit));
    valid = valid && (motion->weapon_set.weapon_indices[_unit_weapon_set_secondary] == NONE || VALID_INDEX(motion->weapon_set.weapon_indices[_unit_weapon_set_secondary], k_maximum_weapons_per_unit));
    valid = valid && (motion->weapon_set.weapon_indices[_unit_weapon_set_primary] == NONE || motion->weapon_set.weapon_indices[_unit_weapon_set_primary] != motion->weapon_set.weapon_indices[_unit_weapon_set_secondary]);

    return valid;
}

void predicted_aim_assist_clear(s_player_predicted_aim_assist * aim_assist)
{
    memset(aim_assist, 0, sizeof(*aim_assist));
    aim_assist->target.reset();
}

void predicted_aim_assist_encode(c_bitstream * packet, s_player_predicted_aim_assist const * aim_assist, bool predicted_aim_assist_valid, e_aim_assist_encoding_precision precision)
{
    bool valid = predicted_aim_assist_valid && aim_assist->target.is_valid();

    assert_tag_debug_untracked_jul_11_2011(282, packet);
    assert_tag_debug_untracked_jul_11_2011(283, aim_assist);

    packet->write_bool("predicted-aim-assist", valid);

    if (valid)
    {
        aim_assist->target.encode(packet);

        float primary_autoaim_level = MAX(aim_assist->primary_autoaim_level, k_player_action_autoaim_level_minimum);
        float secondary_autoaim_level = MAX(aim_assist->secondary_autoaim_level, k_player_action_autoaim_level_minimum);

        packet->write_bool("only-lead-vector-valid", aim_assist->flags.test(_aim_assist_targeting_result_only_lead_vector_valid_bit));

        if (aim_assist->flags.test(_aim_assist_targeting_result_only_lead_vector_valid_bit))
        {
            assert_tag_debug_untracked_jul_11_2011(301, aim_assist->flags.test(_aim_assist_targeting_result_lead_vector_valid_bit));
            aim_assist_encode_lead_vector(packet, &aim_assist->lead_vector, precision);
        }
        else
        {
            packet->write_quantized_real("primary-autoaim-level", primary_autoaim_level, k_player_action_autoaim_level_minimum, 1.0f, 4, false, true);
            packet->write_quantized_real("secondary-autoaim-level", secondary_autoaim_level, k_player_action_autoaim_level_minimum, 1.0f, 4, false, true);
            packet->write_bool("lead-vector-valid", aim_assist->flags.test(_aim_assist_targeting_result_lead_vector_valid_bit));

            if (aim_assist->flags.test(_aim_assist_targeting_result_lead_vector_valid_bit))
            {
                aim_assist_encode_lead_vector(packet, &aim_assist->lead_vector, precision);
            }
        }
    }
}

bool predicted_aim_assist_decode(c_bitstream * packet, s_player_predicted_aim_assist * aim_assist, e_aim_assist_encoding_precision precision)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(332, packet);
    assert_tag_debug_untracked_jul_11_2011(333, aim_assist);

    predicted_aim_assist_clear(aim_assist);

    if (packet->read_bool("predicted-aim-assist"))
    {
        success = success && aim_assist->target.decode(packet);

        aim_assist->flags.set(_aim_assist_targeting_result_only_lead_vector_valid_bit, packet->read_bool("only-lead-vector-valid"));

        if (aim_assist->flags.test(_aim_assist_targeting_result_only_lead_vector_valid_bit))
        {
            aim_assist->flags.set(_aim_assist_targeting_result_lead_vector_valid_bit, true);
            aim_assist_decode_lead_vector(packet, &aim_assist->lead_vector, precision);
        }
        else
        {
            aim_assist->primary_autoaim_level = packet->read_quantized_real("primary-autoaim-level", k_player_action_autoaim_level_minimum, 1.0f, 4, false, true);
            aim_assist->secondary_autoaim_level = packet->read_quantized_real("secondary-autoaim-level", k_player_action_autoaim_level_minimum, 1.0f, 4, false, true);
            aim_assist->flags.set(_aim_assist_targeting_result_lead_vector_valid_bit, packet->read_bool("lead-vector-valid"));

            if (aim_assist->flags.test(_aim_assist_targeting_result_lead_vector_valid_bit))
            {
                aim_assist_decode_lead_vector(packet, &aim_assist->lead_vector, precision);
            }
        }
    }

    return success;
}

bool predicted_aim_assist_compare(s_player_predicted_aim_assist const * aim_assist1, s_player_predicted_aim_assist * aim_assist2)
{
    bool equal = true;

    assert_tag_debug_untracked_jul_11_2011(387, aim_assist1);
    assert_tag_debug_untracked_jul_11_2011(388, aim_assist2);

    equal = equal && c_bitstream::compare_quantized_reals(aim_assist1->primary_autoaim_level, aim_assist2->primary_autoaim_level, k_player_action_autoaim_level_minimum, 1.0f, 4, false, true, false);
    equal = equal && c_bitstream::compare_quantized_reals(aim_assist1->secondary_autoaim_level, aim_assist2->secondary_autoaim_level, k_player_action_autoaim_level_minimum, 1.0f, 4, false, true, false);

    if (equal)
    {
        aim_assist2->primary_autoaim_level = aim_assist1->primary_autoaim_level;
        aim_assist2->secondary_autoaim_level = aim_assist1->secondary_autoaim_level;
    }

    return equal;
}

void c_player_prediction_object::initialize(void)
{
    m_entity_index = NONE;
    m_object_glue_index = NONE;
}

bool c_player_prediction_object::is_valid(void) const
{
    return m_entity_index != NONE || m_object_glue_index != NONE;
}

void c_player_prediction_object::encode(c_bitstream * packet, e_replication_entity_encoding_type encoding_type, bool encode_for_networking) const
{
    if (encode_for_networking)
    {
        packet->write_bool("valid", m_entity_index != NONE);
        if (m_entity_index != NONE)
        {
            replication_entity_index_encode("predicted_entity_index", packet, encoding_type, m_entity_index);
        }
    }
    else
    {
        packet->write_bool("predicted-object_glue-valid", m_object_glue_index != NONE);
        if (m_object_glue_index != NONE)
        {
            simulation_object_glue_index_encode(packet, m_object_glue_index);
        }
    }
}

void c_player_prediction_object::decode(c_bitstream * packet, e_replication_entity_encoding_type encoding_type, bool decode_for_networking)
{
    if (decode_for_networking)
    {
        if (packet->read_bool("valid"))
        {
            replication_entity_index_decode("predicted_entity_index", packet, encoding_type, &m_entity_index);
        }
        else
        {
            m_entity_index = NONE;
        }
    }
    else
    {
        if (packet->read_bool("predicted-object_glue-valid"))
        {
            simulation_object_glue_index_decode(packet, &m_object_glue_index);
        }
        else
        {
            m_object_glue_index = NONE;
        }
    }
}

void c_player_prediction_object::set_object_index(long object_index)
{
    assert_tag_debug_untracked_jul_11_2011(501, game_is_predicted());
    m_entity_index = simulation_object_get_predictive_entity_safe(object_index);
    m_object_glue_index = NONE;
}

long c_player_prediction_object::get_object_index(void) const
{
    long object_index = NONE;
    if (m_object_glue_index != NONE)
    {
        object_index = simulation_object_glue_get_object_index(m_object_glue_index);
    }
    return object_index;
}

void c_player_prediction_object::prepare_for_gameworld(void)
{
    m_object_glue_index = simulation_entity_get_simulation_object_glue_index(m_entity_index);
}

void player_prediction_encode(c_bitstream * packet, s_player_prediction const * prediction, bool encode_for_networking)
{
    assert_tag_debug_untracked_jul_11_2011(538, packet);
    assert_tag_debug_untracked_jul_11_2011(539, prediction);

    packet->write_flags("flags", prediction->flags);
    packet->write_integer("control-context-identifier", prediction->control_context_identifier, get_player_action_control_context_identifier_bits());
    packet->write_quantized_real("yaw", prediction->aiming_angles.yaw, 0.0f, k_full_circle, 13, false, false);
    packet->write_quantized_real("pitch", prediction->aiming_angles.pitch, -k_half_circle, k_half_circle, 12, false, false);

    if (encode_for_networking)
    {
        packet->write_bool("predicted-aim-assist-entity-valid", prediction->idle_aim_assist_entity_index != NONE);
        if (prediction->idle_aim_assist_entity_index != NONE)
        {
            replication_entity_index_encode("idle_aim_assist_target", packet, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, prediction->idle_aim_assist_entity_index);
        }
    }
    else
    {
        packet->write_bool("predicted-aim-assist-object_glue-valid", prediction->idle_aim_assist_object_glue_index != NONE);
        if (prediction->idle_aim_assist_object_glue_index != NONE)
        {
            simulation_object_glue_index_encode(packet, prediction->idle_aim_assist_object_glue_index);
        }
    }

    if (prediction->flags.test(_player_prediction_object_valid_bit))
    {
        prediction->object.encode(packet, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, encode_for_networking);
        packet->write_index<k_maximum_weapon_zoom_levels>("zoom-level", prediction->zoom_level);
        encode_equipment_energy(packet, prediction->equipment_energy);
        prediction->equipment.encode(packet, _replication_entity_encoding_type_object, encode_for_networking);
        packet->write_index<k_maximum_weapon_set_identifiers>("weapon-set-identifier", prediction->weapon_set_identifier);
        packet->write_index<k_maximum_weapons_per_unit>("primary-weapon-index", prediction->weapon_set.weapon_indices[_unit_weapon_set_primary]);
        packet->write_index<k_maximum_weapons_per_unit>("secondary-weapon-index", prediction->weapon_set.weapon_indices[_unit_weapon_set_secondary]);

        if (game_engine_is_sandbox())
        {
            simulation_write_position(packet, &prediction->position, 21, NULL);
            packet->write_axes<14, 20>("prediction-axes", &prediction->forward, &prediction->up);
        }
        else
        {
            simulation_write_position(packet, &prediction->position, 16, NULL);
            packet->write_axes<8, 19>("prediction-axes", &prediction->forward, &prediction->up);
        }

        vector3d limited_translational_velocity = prediction->translational_velocity;
        limit3d(&limited_translational_velocity, k_object_translational_velocity_magnitude_maximum);
        packet->write_vector("prediction-translational-velocity", &limited_translational_velocity, k_object_translational_velocity_magnitude_minimum, k_object_translational_velocity_magnitude_maximum, 10, 19);

        vector3d limited_angular_velocity = prediction->angular_velocity;
        limit3d(&limited_angular_velocity, k_object_angular_velocity_magnitude_maximum);
        packet->write_vector("prediction-angular-velocity", &limited_angular_velocity, k_object_angular_velocity_magnitude_minimum, k_object_angular_velocity_magnitude_maximum, 8, 19);

        packet->write_flags("flags", prediction->object_flags);
    }
}

bool player_prediction_decode(c_bitstream * packet, s_player_prediction * prediction, bool decode_for_networking)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(641, packet);
    assert_tag_debug_untracked_jul_11_2011(642, prediction);

    memset(prediction, 0, sizeof(*prediction));
    prediction->object.initialize();
    prediction->equipment.initialize();
    prediction->idle_aim_assist_entity_index = NONE;
    prediction->idle_aim_assist_object_glue_index = NONE;

    packet->read_flags("flags", &prediction->flags);
    prediction->control_context_identifier = static_cast<unsigned char>(packet->read_integer("control-context-identifier", get_player_action_control_context_identifier_bits()));
    prediction->aiming_angles.yaw = packet->read_quantized_real("yaw", 0.0f, k_full_circle, 13, false, false);
    prediction->aiming_angles.pitch = packet->read_quantized_real("pitch", -k_half_circle, k_half_circle, 12, false, false);

    if (decode_for_networking)
    {
        bool entity_valid = packet->read_bool("predicted-aim-assist-entity-valid");
        if (entity_valid)
        {
            replication_entity_index_decode("idle_aim_assist_target", packet, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, &prediction->idle_aim_assist_entity_index);
        }
    }
    else
    {
        bool object_glue_valid = packet->read_bool("predicted-aim-assist-object_glue-valid");
        if (object_glue_valid)
        {
            simulation_object_glue_index_decode(packet, &prediction->idle_aim_assist_object_glue_index);
        }
    }

    if (prediction->flags.test(_player_prediction_object_valid_bit))
    {
        prediction->object.decode(packet, _replication_entity_encoding_type_object_prefer_biped_or_vehicle, decode_for_networking);
        if (!prediction->object.is_valid())
        {
            prediction->flags.set(_player_prediction_object_valid_bit, false);
        }

        prediction->zoom_level = static_cast<short>(packet->read_index<k_maximum_weapon_zoom_levels>("zoom-level"));
        prediction->equipment_energy = decode_equipment_energy(packet);
        prediction->equipment.decode(packet, _replication_entity_encoding_type_object, decode_for_networking);
        prediction->weapon_set_identifier = static_cast<short>(packet->read_index<k_maximum_weapon_set_identifiers>("weapon-set-identifier"));
        prediction->weapon_set.weapon_indices[_unit_weapon_set_primary] = static_cast<char>(packet->read_index<k_maximum_weapons_per_unit>("primary-weapon-index"));
        prediction->weapon_set.weapon_indices[_unit_weapon_set_secondary] = static_cast<char>(packet->read_index<k_maximum_weapons_per_unit>("secondary-weapon-index"));

        if (game_engine_is_sandbox())
        {
            simulation_read_position(packet, &prediction->position, 21, false, decode_for_networking, NULL);
            packet->read_axes<14, 20>("prediction-axes", &prediction->forward, &prediction->up);
        }
        else
        {
            simulation_read_position(packet, &prediction->position, 16, false, decode_for_networking, NULL);
            packet->read_axes<8, 19>("prediction-axes", &prediction->forward, &prediction->up);
        }

        packet->read_vector("prediction-translational-velocity", &prediction->translational_velocity, k_object_translational_velocity_magnitude_minimum, k_object_translational_velocity_magnitude_maximum, 10, 19);
        packet->read_vector("prediction-angular-velocity", &prediction->angular_velocity, k_object_angular_velocity_magnitude_minimum, k_object_angular_velocity_magnitude_maximum, 8, 19);
        packet->read_flags("flags", &prediction->object_flags);

        if (!prediction->flags.test(_player_prediction_object_valid_bit))
        {
            memset(&prediction->object, 0, sizeof(*prediction) - offsetof(s_player_prediction, object));
            prediction->object.initialize();
            prediction->equipment.initialize();
        }
    }

    success = success && player_prediction_valid(prediction);
    return success;
}

bool real_vector3d_compare_identical(vector3d const * vector_1, vector3d const * vector_2)
{
    bool identical = false;

    assert_tag_debug_untracked_jul_11_2011(768, vector_1);
    assert_tag_debug_untracked_jul_11_2011(769, vector_2);

    identical = (vector_1->n[0] == vector_2->n[0] &&
                 vector_1->n[1] == vector_2->n[1] &&
                 vector_1->n[2] == vector_2->n[2]);

    return identical;
}

bool player_prediction_compare_identical(s_player_prediction const * prediction_1, s_player_prediction const * prediction_2)
{
    bool identical = true;

    assert_tag_debug_untracked_jul_11_2011(782, prediction_1);
    assert_tag_debug_untracked_jul_11_2011(783, prediction_2);

    identical = identical && (prediction_1->flags == prediction_2->flags);

    if (prediction_1->flags.test(_player_prediction_aiming_angles_valid_bit))
    {
        identical = identical && c_bitstream::compare_quantized_reals(prediction_1->aiming_angles.yaw, prediction_2->aiming_angles.yaw, 0.0f, k_full_circle, 13, false, true, true);
        identical = identical && c_bitstream::compare_quantized_reals(prediction_1->aiming_angles.pitch, prediction_2->aiming_angles.pitch, -k_half_circle, k_half_circle, 12, false, false, true);
    }

    if (prediction_1->flags.test(_player_prediction_object_valid_bit))
    {
        identical = identical && (prediction_1->zoom_level == prediction_2->zoom_level);
        identical = identical && compare_quantized_equipment_energy(prediction_1->equipment_energy, prediction_2->equipment_energy);
        identical = identical && real_vector3d_compare_identical(&prediction_1->angular_velocity, &prediction_2->angular_velocity);
        identical = identical && real_vector3d_compare_identical(&prediction_1->forward, &prediction_2->forward);
        identical = identical && real_vector3d_compare_identical(reinterpret_cast<vector3d const *>(&prediction_1->position), reinterpret_cast<vector3d const *>(&prediction_2->position));
        identical = identical && real_vector3d_compare_identical(&prediction_1->translational_velocity, &prediction_2->translational_velocity);
        identical = identical && real_vector3d_compare_identical(&prediction_1->up, &prediction_2->up);
        identical = identical && (prediction_1->object_flags == prediction_2->object_flags);
    }

    return identical;
}

bool player_prediction_valid(s_player_prediction const * prediction)
{
    bool valid = true;

    valid = valid && prediction != NULL;
    valid = valid && (get_player_action_control_context_identifier_bits() >= sizeof(prediction->control_context_identifier) * CHAR_BITS || (prediction->control_context_identifier & ~static_cast<unsigned long>(FLAG_64(get_player_action_control_context_identifier_bits()) - 1)) == 0);

    if (valid && prediction->flags.test(_player_prediction_aiming_angles_valid_bit))
    {
        valid = valid && valid_real_euler_angles3d(&prediction->aiming_angles);
    }

    if (valid && prediction->flags.test(_player_prediction_object_valid_bit))
    {
        valid = valid && prediction->object.is_valid();
        valid = valid && (prediction->zoom_level == NONE || VALID_INDEX(prediction->zoom_level, k_maximum_weapon_zoom_levels));
        valid = valid && (prediction->weapon_set.weapon_indices[_unit_weapon_set_primary] == NONE || VALID_INDEX(prediction->weapon_set.weapon_indices[_unit_weapon_set_primary], k_maximum_weapons_per_unit));
        valid = valid && (prediction->weapon_set.weapon_indices[_unit_weapon_set_secondary] == NONE || VALID_INDEX(prediction->weapon_set.weapon_indices[_unit_weapon_set_secondary], k_maximum_weapons_per_unit));
        valid = valid && (prediction->weapon_set.weapon_indices[_unit_weapon_set_primary] == NONE || prediction->weapon_set.weapon_indices[_unit_weapon_set_primary] != prediction->weapon_set.weapon_indices[_unit_weapon_set_secondary]);
        valid = valid && valid_real_point3d(&prediction->position);
        valid = valid && valid_real_vector3d_axes2(&prediction->forward, &prediction->up);
        valid = valid && valid_real_vector3d(&prediction->translational_velocity);
        valid = valid && valid_real_vector3d(&prediction->angular_velocity);
        valid = valid && prediction->equipment_energy >= 0.0f && prediction->equipment_energy <= 1.0f;
    }

    return valid;
}

bool valid_real_vector2d(vector2d const * vector)
{
    return valid_real(vector->i) && valid_real(vector->j);
}

bool valid_real_euler_angles3d(euler_angles3d const * angles)
{
    bool valid = true;

    valid = valid && valid_real(angles->yaw);
    valid = valid && valid_real(angles->pitch);
    valid = valid && valid_real(angles->roll);
    valid = valid && angles->yaw >= 0.0f && angles->yaw <= k_full_circle;
    valid = valid && angles->pitch >= -k_quarter_circle && angles->pitch <= k_quarter_circle;
    valid = valid && angles->roll >= -k_half_circle && angles->roll <= k_half_circle;

    return valid;
}

/* ---------- private code */
