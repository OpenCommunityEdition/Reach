#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_map_variant_action.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_map_variant_action.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine_sandbox.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\object_definitions.h"
#include "omaha\objects\objects.h"
#include "omaha\simulation\game_interface\simulation_game_events.h"
#include "omaha\simulation\simulation_definition_table.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_sandbox_action::execute(void) const
{
    if (game_is_authoritative() || applied_predictively())
    {
        apply_to_world();
    }

    if (!game_is_playback() && game_is_predicted() && sends_request_to_host())
    {
        long payload_object_index = extract_object_index();
        assert_tag_debug_untracked_jul_11_2011(43, payload_object_index==NONE || object_get(payload_object_index));
        assert_tag_debug_untracked_jul_11_2011(44, player_try_and_get_absolute(m_weak_player_absolute_index));
        simulation_event_generate_for_remote_peers(_simulation_event_type_player_editor_request, 1, &payload_object_index, NONE, sizeof(*this), this);
    }
}

void c_sandbox_action::apply_to_world(void) const
{
    assert_tag_debug_untracked_jul_11_2011(62, game_is_authoritative() || applied_predictively());
    game_engine_sandbox_apply_action(this);
}

bool c_sandbox_action::applied_predictively(void) const
{
    bool result = false;
    switch (m_type)
    {
    case _sandbox_action_type_create_object:
    case _sandbox_action_type_grab_object:
    case _sandbox_action_type_set_desired_transform:
    case _sandbox_action_type_set_rotation_snap:
        result = true;
        break;
    }
    return result;
}

bool c_sandbox_action::sends_request_to_host(void) const
{
    bool result = true;
    switch (m_type)
    {
    case _sandbox_action_type_set_desired_transform:
    case _sandbox_action_type_set_rotation_snap:
        result = false;
        break;
    }
    return result;
}

void c_sandbox_action::construct_create_object(long player_index, long palette_index, long palette_entry_index, long variant_index, real_point3d const * position)
{
    m_type = _sandbox_action_type_create_object;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.create_object.palette_index = palette_index;
    m_payload.create_object.palette_entry_index = palette_entry_index;
    m_payload.create_object.variant_index = variant_index;
    m_payload.create_object.position = *position;
}

void c_sandbox_action::construct_delete_object(long player_index, long object_index)
{
    m_type = _sandbox_action_type_delete_object;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.delete_object.object_index = object_index;
}

void c_sandbox_action::construct_switch_player_mode(long player_index, bool in_edit_mode)
{
    m_type = _sandbox_action_type_switch_player_mode;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.switch_player_mode.in_edit_mode = in_edit_mode;
}

void c_sandbox_action::construct_grab_object(long player_index, long object_index)
{
    m_type = _sandbox_action_type_grab_object;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.grab_object.object_index = object_index;
}

void c_sandbox_action::construct_drop_object(long player_index, long object_index, bool fix_in_place)
{
    m_type = _sandbox_action_type_drop_object;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.drop_object.object_index = object_index;
    m_payload.drop_object.fix_in_place = fix_in_place;
}

void c_sandbox_action::construct_edit_object_properties(long player_index, long object_index, s_variant_multiplayer_object_properties_definition const * properties)
{
    m_type = _sandbox_action_type_edit_object_properties;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.edit_object_properties.object_index = object_index;
    *m_payload.edit_object_properties.properties.get() = *properties;
}

void c_sandbox_action::construct_edit_object_quota(long player_index, long object_definition_index, long minimum_count, long maximum_count)
{
    m_type = _sandbox_action_type_edit_object_quota;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.edit_object_quota.object_definition_index = object_definition_index;
    m_payload.edit_object_quota.minimum_count = minimum_count;
    m_payload.edit_object_quota.maximum_count = maximum_count;
}

void c_sandbox_action::construct_start_new_round(long player_index)
{
    m_type = _sandbox_action_type_start_new_round;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
}

void c_sandbox_action::construct_delete_all_of_type(long player_index, long quota_index, long variant_index, long label_index)
{
    m_type = _sandbox_action_type_delete_all_of_type;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.delete_all_of_type.quota_index = quota_index;
    m_payload.delete_all_of_type.variant_index = variant_index;
    m_payload.delete_all_of_type.label_index = label_index;
}

void c_sandbox_action::construct_set_desired_transform(long player_index, long object_index, real_matrix4x3 const * transform)
{
    m_type = _sandbox_action_type_set_desired_transform;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.set_desired_transform.object_index = object_index;
    m_payload.set_desired_transform.transform = *transform;
}

void c_sandbox_action::construct_set_rotation_snap(long player_index, e_sandbox_rotation_snap rotation_snap)
{
    m_type = _sandbox_action_type_set_rotation_snap;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.set_rotation_snap.rotation_snap = rotation_snap;
}

void c_sandbox_action::construct_set_megalo_running(long player_index, bool running)
{
    m_type = _sandbox_action_type_set_megalo_running;
    m_weak_player_absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    m_payload.set_megalo_running.running = running;
}

long c_sandbox_action::extract_object_index(void) const
{
    long object_index = NONE;
    switch (m_type)
    {
    case _sandbox_action_type_delete_object:
        object_index = m_payload.delete_object.object_index;
        break;
    case _sandbox_action_type_grab_object:
        object_index = m_payload.grab_object.object_index;
        break;
    case _sandbox_action_type_drop_object:
        object_index = m_payload.drop_object.object_index;
        break;
    case _sandbox_action_type_edit_object_properties:
        object_index = m_payload.edit_object_properties.object_index;
        break;
    case _sandbox_action_type_set_desired_transform:
        object_index = m_payload.set_desired_transform.object_index;
        break;
    }
    return object_index;
}

void c_sandbox_action::replace_object_index(long object_index)
{
    switch (m_type)
    {
    case _sandbox_action_type_delete_object:
        m_payload.delete_object.object_index = object_index;
        break;
    case _sandbox_action_type_grab_object:
        m_payload.grab_object.object_index = object_index;
        break;
    case _sandbox_action_type_drop_object:
        m_payload.drop_object.object_index = object_index;
        break;
    case _sandbox_action_type_edit_object_properties:
        m_payload.edit_object_properties.object_index = object_index;
        break;
    case _sandbox_action_type_set_desired_transform:
        m_payload.set_desired_transform.object_index = object_index;
        break;
    }
}

void c_sandbox_action::encode(c_bitstream * bitstream) const
{
    bitstream->write_enum("type", m_type);
    bitstream->write_index<k_maximum_players>("player-index", m_weak_player_absolute_index);
    switch (m_type)
    {
    case _sandbox_action_type_create_object:
        encode_object_variant(bitstream, m_payload.create_object.palette_index, m_payload.create_object.palette_entry_index, m_payload.create_object.variant_index);
        simulation_write_position(bitstream, &m_payload.create_object.position, k_sandbox_action_position_bits, NULL);
        break;
    case _sandbox_action_type_delete_object:
        break;
    case _sandbox_action_type_switch_player_mode:
        bitstream->write_bool("in-edit-mode", m_payload.switch_player_mode.in_edit_mode);
        break;
    case _sandbox_action_type_grab_object:
        break;
    case _sandbox_action_type_drop_object:
        bitstream->write_bool("fix-in-place", m_payload.drop_object.fix_in_place);
        break;
    case _sandbox_action_type_edit_object_properties:
        m_payload.edit_object_properties.properties.get_const()->encode(bitstream);
        break;
    case _sandbox_action_type_edit_object_quota:
        simulation_write_definition_index("object-definition-index", bitstream, m_payload.edit_object_quota.object_definition_index, OBJECT_DEFINITION_TAG);
        bitstream->write_count<k_maximum_map_variant_quota_count>("quota-minimum", m_payload.edit_object_quota.minimum_count);
        bitstream->write_count<k_maximum_map_variant_quota_count>("quota-maximum", m_payload.edit_object_quota.maximum_count);
        break;
    case _sandbox_action_type_delete_all_of_type:
        bitstream->write_index<k_maximum_map_variant_quotas>("quota-index", m_payload.delete_all_of_type.quota_index);
        bitstream->write_index<k_maximum_map_variant_object_variants>("variant-index", m_payload.delete_all_of_type.variant_index);
        bitstream->write_index<k_maximum_map_variant_labels>("label-index", m_payload.delete_all_of_type.label_index);
        break;
    case _sandbox_action_type_set_desired_transform:
        simulation_write_position(bitstream, &m_payload.set_desired_transform.transform.position, k_sandbox_action_transform_position_bits, NULL);
        bitstream->write_axes<k_sandbox_action_forward_bits, k_sandbox_action_up_bits>("orientation", &m_payload.set_desired_transform.transform.forward, &m_payload.set_desired_transform.transform.up);
        break;
    case _sandbox_action_type_set_rotation_snap:
        bitstream->write_enum("angle", m_payload.set_rotation_snap.rotation_snap);
        break;
    case _sandbox_action_type_set_megalo_running:
        bitstream->write_bool("engine-running", m_payload.set_megalo_running.running);
        break;
    }
}

void encode_object_variant(c_bitstream * bitstream, long palette_index, long palette_entry_index, long variant_index)
{
    bitstream->write_valid_index<k_maximum_map_variant_palettes>("palette-index", palette_index);
    bitstream->write_valid_index<k_maximum_map_variant_palette_entries>("palette-entry-index", palette_entry_index);
    bitstream->write_valid_index<k_maximum_map_variant_object_variants>("variant-index", variant_index);
}

void c_sandbox_action::decode(c_bitstream * bitstream)
{
    bitstream->read_enum("type", &m_type);
    m_weak_player_absolute_index = bitstream->read_index<k_maximum_players>("player-index");
    switch (m_type)
    {
    case _sandbox_action_type_create_object:
        decode_object_variant(bitstream, &m_payload.create_object.palette_index, &m_payload.create_object.palette_entry_index, &m_payload.create_object.variant_index);
        simulation_read_position(bitstream, &m_payload.create_object.position, k_sandbox_action_position_bits, false, false, NULL);
        break;
    case _sandbox_action_type_delete_object:
        break;
    case _sandbox_action_type_switch_player_mode:
        m_payload.switch_player_mode.in_edit_mode = bitstream->read_bool("in-edit-mode");
        break;
    case _sandbox_action_type_grab_object:
        break;
    case _sandbox_action_type_drop_object:
        m_payload.drop_object.fix_in_place = bitstream->read_bool("fix-in-place");
        break;
    case _sandbox_action_type_edit_object_properties:
        m_payload.edit_object_properties.properties.get()->decode(bitstream);
        break;
    case _sandbox_action_type_edit_object_quota:
        m_payload.edit_object_quota.object_definition_index = simulation_read_definition_index("object-definition-index", bitstream, OBJECT_DEFINITION_TAG);
        m_payload.edit_object_quota.minimum_count = bitstream->read_count<k_maximum_map_variant_quota_count>("quota-minimum");
        m_payload.edit_object_quota.maximum_count = bitstream->read_count<k_maximum_map_variant_quota_count>("quota-maximum");
        break;
    case _sandbox_action_type_delete_all_of_type:
        m_payload.delete_all_of_type.quota_index = bitstream->read_index<k_maximum_map_variant_quotas>("quota-index");
        m_payload.delete_all_of_type.variant_index = bitstream->read_index<k_maximum_map_variant_object_variants>("variant-index");
        m_payload.delete_all_of_type.label_index = bitstream->read_index<k_maximum_map_variant_labels>("label-index");
        break;
    case _sandbox_action_type_set_desired_transform:
        simulation_read_position(bitstream, &m_payload.set_desired_transform.transform.position, k_sandbox_action_transform_position_bits, false, false, NULL);
        bitstream->read_axes<k_sandbox_action_forward_bits, k_sandbox_action_up_bits>("orientation", &m_payload.set_desired_transform.transform.forward, &m_payload.set_desired_transform.transform.up);
        cross_product3d(&m_payload.set_desired_transform.transform.up, &m_payload.set_desired_transform.transform.forward, &m_payload.set_desired_transform.transform.left);
        m_payload.set_desired_transform.transform.scale = 1.0f;
        break;
    case _sandbox_action_type_set_rotation_snap:
        bitstream->read_enum("angle", &m_payload.set_rotation_snap.rotation_snap);
        break;
    case _sandbox_action_type_set_megalo_running:
        m_payload.set_megalo_running.running = bitstream->read_bool("engine-running");
        break;
    }
}

void decode_object_variant(c_bitstream * bitstream, long * palette_index, long * palette_entry_index, long * variant_index)
{
    *palette_index = bitstream->read_valid_index<k_maximum_map_variant_palettes>("palette-index");
    *palette_entry_index = bitstream->read_valid_index<k_maximum_map_variant_palette_entries>("palette-entry-index");
    *variant_index = bitstream->read_valid_index<k_maximum_map_variant_object_variants>("variant-index");
}

/* ---------- private code */
