/* ---------- headers */

#include "omaha\items\items.h"

#include <string.h>
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\effects\effects.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\items\item_definitions.h"
#include "omaha\items\weapons.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\damage.h"
#include "omaha\objects\object_early_movers.h"
#include "omaha\objects\object_iterators.h"
#include "omaha\objects\object_placement.h"
#include "omaha\physics\havok_component.h"
#include "omaha\physics\havok_utilities.h"
#include "omaha\render\render_debug_structure.h"
#include "omaha\scenario\scenario.h"
#include "omaha\scenario\scenario_map_variant.h"
#include "omaha\scenario\scenario_object_definitions.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\unit_definitions.h"
#include "omaha\units\units.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\items\\items.cpp"
#define TEST_FLAG(flags, bit) (flags).test(bit)

/* ---------- constants */

const float k_sine60 = k_cosine30;
static float const k_maximum_damping_slope = k_sine60;
static float const k_does_not_accelerate_maximum_damping_slope = sine(46.05f * k_degrees_to_radians);

/* ---------- public code */

bool item_new(long item_index, s_object_placement_data * placement, bool * out_of_objects)
{
    item_datum * item = item_get(item_index);
    item->object.flags.set(_object_item_bit, true);
    item->item.ignore_object_index = NONE;
    item->item.inventory_unit_index = NONE;
    item->previous_inventory_unit_index = NONE;
    item->grounded_friction.initialize(item_index);
    item_mark_relevance(item_index);
    item_adjust_scale_and_variant(item_index, NONE);
    return true;
}

void item_maintain_z_up(long item_index)
{
    item_datum * item = item_get(item_index);
    item_definition const * definition = item_definition_get(item->definition_index);
    if (item->object.parent_object_index == NONE &&
        !item->object.flags.test(_object_in_limbo_bit) &&
        definition->item.flags.test(_item_maintain_z_up_bit) &&
        !realcmp(item->object.up.k, 1.0f))
    {
        vector3d left;
        item->object.up = *global_up3d;
        cross_product3d(&item->object.up, &item->object.forward, &left);
        cross_product3d(&left, &item->object.up, &item->object.forward);
        if (normalize3d(&item->object.forward) == 0.0f)
            item->object.forward = *global_forward3d;
        object_set_position(item_index, &item->object.relative_position, &item->object.forward, &item->object.up, &item->object.current_location);
    }
}

bool item_update(long item_index)
{
    item_datum * item = item_get(item_index);
    item_definition const * data = item_definition_get(item->definition_index);
    // The debug build records whether bitmap prediction is enabled for a linked or parented item.
    // It writes this flag at r1+81 but returns only the detonation state at r1+80.
    bool enabled = false;
    bool detonation_active = false;
    if (item->object.flags.test(_object_connected_to_map_bit))
    {
        assert_tag_debug_untracked_jul_11_2011(141, item->object.parent_object_index==NONE);
        assert_tag_debug_untracked_jul_11_2011(142, !TEST_FLAG(item->object.flags, _object_in_limbo_bit));
        item_fix_position(item_index);
        item_update_ignore_object_index(item_index);
        object_in_early_mover_physics_update(item_index);
        if (item->item.detonation_ticks > 0)
        {
            item->item.detonation_ticks -= 1;
            if (!game_is_predicted() && item->item.detonation_ticks == 0)
            {
                s_damage_owner parent;
                s_damage_reporting_info type;
                damage_reporting_info_build(&type, _damage_reporting_type_generic_explosion, _damage_reporting_modifier_none);
                object_get_damage_owner(item_index, &parent);

                if (data->item.detonation_damage.index != NONE)
                {
                    s_damage_data input;
                    real_point3d origin;
                    object_get_origin(item_index, &origin);
                    damage_data_new(&input, data->item.detonation_damage.index);
                    input.reporting = type;
                    input.damage_owner = parent;
                    input.scale = 1.0f;
                    object_get_location(item_index, &input.location);
                    input.origin = input.epicenter = origin;
                    area_of_effect_cause_damage(&input, NONE, static_cast<e_predictability>(5));
                }

                s_effect_vector effect;
                s_location source;
                object_get_origin(item_index, &effect.position);
                object_get_location(item_index, &source);
                effect.forward = *global_up3d;
                effect.name = _string_id_up;
                effect_new_unattached_from_markers_lite(data->item.detonation_effect.index, &parent, type, 1, &effect, NULL, &source, _effect_deterministic);
                object_delete(item_index);
            }
            detonation_active = true;
        }
        if (object_try_and_get_and_verify_type(item->object.linked_object_index, NONE) &&
            data->item.predicted_bitmaps.count > 0)
            enabled = true;
    }
    else
    {
        item->object.parent_object_index != NONE && data->item.predicted_bitmaps.count > 0 && (enabled = true);
    }

    if (!item->object.physics_flags.test(_object_physics_at_rest_bit))
        item->object.last_motion_time = game_time_get();
    if (item->object.havok_component_index != NONE && !item->object.physics_flags.test(_object_physics_at_rest_bit))
    {
        s_grounded_friction_update_input input;
        memset(&input, 0, sizeof(input));
        input.definition = item_get_grounded_friction_definition(item_index);
        item->grounded_friction.update(&input);
    }
    return detonation_active;
}

void item_update_ignore_object_index(long item_index)
{
    item_datum * item = item_get(item_index);
    if (havok_object_has_contact_points(item_index) ||
        item->object.physics_flags.test(_object_physics_in_water_bit) ||
        item->object.physics_flags.test(_object_physics_at_rest_bit))
        item->item.ignore_object_index = NONE;
}

void item_move(long item_index)
{
    object_in_early_mover_physics_move(item_index, false, false, NULL);
}

void item_attach_to_marker(long parent_index, long parent_marker, long item_index, long item_marker)
{
    item_adjust_scale_and_variant(item_index, parent_index);
}

void item_attach_to_node(long parent_index, long item_index, short node_index)
{
    item_adjust_scale_and_variant(item_index, parent_index);
}

void item_detach(long item_index)
{
    item_adjust_scale_and_variant(item_index, NONE);
}

bool dangerous_items_near_player(long * item_index)
{
    bool found = false;
    c_object_iterator<item_datum> iterator;
    iterator.begin(_object_type_mask_item, 1);
    while (iterator.next())
    {
        item_datum * item = iterator.get_datum();
        if (item->item.detonation_ticks > 0)
        {
            *item_index = iterator.get_index();
            found = true;
            break;
        }
    }
    return found;
}

void item_set_inventory_ownership(long item_index, long unit_index)
{
    item_datum * item = item_get(item_index);
    if (unit_index != NONE)
    {
        if (object_node_orientations_frozen(item_index))
            object_freeze_node_orientations(item_index, false);

        assert_tag_debug_untracked_jul_11_2011(341, item->object.parent_object_index==NONE);
        assert_tag_debug_untracked_jul_11_2011(342, !TEST_FLAG(item->object.flags, _object_in_limbo_bit));
        assert_tag_debug_untracked_jul_11_2011(343, item->item.inventory_state==_item_inventory_state_free);
        assert_tag_debug_untracked_jul_11_2011(344, item->item.inventory_unit_index==NONE);
        item->item.flags.set(_item_has_been_in_inventory_bit, true);
        item->item.inventory_state = _item_inventory_state_readied;
        item->item.inventory_unit_index = unit_index;
        item->previous_inventory_unit_index = unit_index;
        object_set_hidden(item_index, false);
        object_set_garbage(item_index, _object_garbage_none);
        item->item.flags.set(_item_does_not_accelerate_bit, false);
        location_invalidate(&item->object.current_location);

        bool is_grenade = game_get_grenade_type_index_from_item_definition(item->definition_index) != NONE;
        bool keep_simulation = (FLAG(object_get_type(item_index)) & _object_type_mask_equipment) && !is_grenade;
        if (!keep_simulation)
            simulation_action_object_delete(item_index);
    }
    else
    {
        long previous_unit_index = item->item.inventory_unit_index;
        assert_tag_debug_untracked_jul_11_2011(380, item->item.inventory_state!=_item_inventory_state_free);
        assert_tag_debug_untracked_jul_11_2011(381, previous_unit_index!=NONE);
        if (game_is_campaign_or_survival())
        {
            e_object_garbage_type garbage_type = _object_garbage_default;
            if (object_get_type(item_index) == _object_type_weapon)
            {
                if (!item->item.flags.test(_item_in_player_inventory_bit))
                {
                    // Keep the default lifetime for non-player items.
                }
                else if (!weapon_can_be_fired(item_index))
                {
                    // Empty weapons use the default lifetime.
                }
                else if (item->item.flags.test(_item_garbage_override_bit))
                {
                    // The item overrides the player weapon lifetime.
                }
                else
                    garbage_type = _object_garbage_player_weapon;
            }
            object_set_garbage(item_index, garbage_type);
        }
        else if (item->object.scenario_datum_index == NONE)
            object_set_garbage(item_index, _object_garbage_multiplayer_item);

        if (item->item.inventory_state == _item_inventory_state_hidden)
            item_show_inventory_unattached(item_index, previous_unit_index);
        item->item.flags.set(_item_in_player_inventory_bit, false);
        item->item.inventory_state = _item_inventory_state_free;
        item->item.inventory_unit_index = NONE;
        if (item->object.parent_object_index != NONE)
            object_detach(item_index);
        item_mark_relevance(item_index);

        {
            bool is_grenade = game_get_grenade_type_index_from_item_definition(item->definition_index) != NONE;
            bool keep_simulation = (FLAG(object_get_type(item_index)) & _object_type_mask_equipment) && !is_grenade;
            if (!keep_simulation)
                simulation_action_object_create(item_index);
        }
    }
    item_update_player_inventory(item_index);
    if (object_get_type(item_index) == _object_type_weapon)
        weapon_notify_inventory_ownership_changed(item_index);
}

void item_fix_position(long item_index)
{
    item_datum * item = item_get(item_index);
    if (item->item.flags.test(_item_fix_position_bit) &&
        item->object.parent_object_index == NONE && item->object.havok_component_index != NONE)
    {
        c_havok_component * component = get_havok_component(item->object.havok_component_index);
        if (component->get_rigid_body_count())
        {
            item_definition const * definition = item_definition_get(item->definition_index);
            bool succeeded = false;
            long maximum = (-2147483647L - 1L);
            real_matrix4x3 initial_transform;
            real_matrix4x3 destination;
            object_get_world_matrix(item_index, &initial_transform);
            for (long orientation = 0; !succeeded && orientation < 4; ++orientation)
            {
                real_matrix4x3 transform = initial_transform;
                switch (orientation)
                {
                case 0:
                    break;
                case 1:
                    transform.matrix3x3 = global_identity4x3->matrix3x3;
                    break;
                case 2:
                    transform.up = initial_transform.left;
                    cross_product3d(&transform.up, &transform.forward, &transform.left);
                    break;
                case 3:
                    transform.up = initial_transform.forward;
                    cross_product3d(&transform.left, &transform.up, &transform.forward);
                    break;
                default:
                    halt_tag_debug_untracked_jul_11_2011(526, "unreachable");
                    break;
                }

                if (!valid_real_matrix4x3(&transform))
                {
                    char const * name = "&transform";
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_real(transform.scale),
                        c_string_builder("%s had a bad scale %f", name, transform.scale));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_real_normal3d(&transform.forward),
                        c_string_builder("%s had a bad forward (%f,%f,%f)", name, transform.forward.i, transform.forward.j, transform.forward.k));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_real_normal3d(&transform.left),
                        c_string_builder("%s had a bad left (%f,%f,%f)", name, transform.left.i, transform.left.j, transform.left.k));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_real_normal3d(&transform.up),
                        c_string_builder("%s had a bad up (%f,%f,%f)", name, transform.up.i, transform.up.j, transform.up.k));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_real_point3d(&transform.position),
                        c_string_builder("%s had a bad position (%f,%f,%f)", name, transform.position.x, transform.position.y, transform.position.z));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_realcmp(dot_product3d(&transform.forward, &transform.left), 0.0f),
                        c_string_builder("%s had a forward (%f,%f,%f) not perpendicular to left (%f,%f,%f)", name, transform.forward.i, transform.forward.j, transform.forward.k, transform.left.i, transform.left.j, transform.left.k));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_realcmp(dot_product3d(&transform.up, &transform.left), 0.0f),
                        c_string_builder("%s had a up (%f,%f,%f) not perpendicular to left (%f,%f,%f)", name, transform.up.i, transform.up.j, transform.up.k, transform.left.i, transform.left.j, transform.left.k));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_realcmp(dot_product3d(&transform.forward, &transform.up), 0.0f),
                        c_string_builder("%s had a forward (%f,%f,%f) not perpendicular to up (%f,%f,%f)", name, transform.forward.i, transform.forward.j, transform.forward.k, transform.up.i, transform.up.j, transform.up.k));
                    vassert_tag_debug_untracked_jul_11_2011(530, valid_real_matrix4x3(&transform),
                        c_string_builder("%s: assert_valid_real_matrix4x3", name));
                }

                for (long direction_index = 0; direction_index < 5; ++direction_index)
                {
                    vector3d direction = *global_down3d;
                    if (direction_index > 0)
                    {
                        long dimension_index = (direction_index - 1) >> 1;
                        float sign = ((direction_index - 1) & 1) == 0 ? 1.0f : -1.0f;
                        assert_tag_debug_untracked_jul_11_2011(541, dimension_index==_x || dimension_index==_y);
                        static float const k_diagonal_component = 0.7071067811865475f;
                        direction = *global_zero_vector3d;
                        direction.k = -k_diagonal_component;
                        direction.n[dimension_index] = k_diagonal_component * sign;
                    }
                    {
                        vector3d offset;
                        static float const k_minimum_radius = 0.15f;
                        static float const k_radius_scale = 1.1f;
                        scale_vector3d(&direction, k_radius_scale * (definition->object.bounding_radius > k_minimum_radius ? definition->object.bounding_radius : k_minimum_radius), &offset);
                        real_matrix4x3 matrix = transform;
                        point_from_line3d(&matrix.position, &offset, -1.0f, &matrix.position);
                        real_matrix4x3 result;
                        long depth;
                        if (component->fix_rigid_body_position_along_vector(0, _havok_group_environment_only, &matrix, &offset, 3, &depth, &result) &&
                            depth > maximum)
                        {
                            maximum = depth;
                            destination = result;
                            succeeded = true;
                            break;
                        }
                    }
                }
            }
            if (succeeded)
                object_set_position(item_index, &destination.position, &destination.forward, &destination.up, NULL);
            else
                generate_event(_event_warning, "item_fix_position failed on object %s at (%.2f, %.2f, %.2f)",
                    object_describe(item_index), item->object.relative_position.x, item->object.relative_position.y, item->object.relative_position.z);
        }
        item->item.flags.set(_item_fix_position_bit, false);
    }
}

s_grounded_friction_definition * item_get_grounded_friction_definition(long item_index)
{
    item_datum * datum = item_get(item_index);
    item_definition const * definition = item_definition_get(datum->definition_index);
    long tag_index = definition->item.grounded_friction.index;
    s_grounded_friction_definition * friction = NULL;
    if (tag_index == NONE)
        tag_index = scenario_get_game_globals()->default_item_grounded_friction.index;
    if (tag_index != NONE)
        friction = static_cast<s_grounded_friction_definition *>(tag_get('grfr', tag_index));
    return friction;
}

void item_multiplayer_at_rest_state_initialize(long item_index)
{
    if (game_is_multiplayer())
    {
        e_object_type object_type = object_get_type(item_index);
        item_datum * item = item_get(item_index);
        bool changed = false;
        if (item->object.scenario_datum_index != NONE)
        {
            s_scenario_object const * datum = scenario_object_get(global_scenario_get(), object_type, item->object.scenario_datum_index);
            scenario_object_palette_entry const * entry = scenario_object_get_palette_entry(global_scenario_get(), datum);
            changed = entry->definition.index != item->definition_index;
        }
        else if (item->object.map_variant_index != NONE && game_engine_try_and_get_runtime_map_variant())
        {
            c_map_variant * variant = game_engine_get_runtime_map_variant();
            s_variant_object_datum const * datum = variant->get_variant_object_datum(item->object.map_variant_index);
            if (datum)
            {
                long definition_index = variant->get_variant_object_definition_index(item->object.map_variant_index, NULL);
                changed = definition_index != item->definition_index;
            }
        }
        if (changed)
        {
            object_set_at_rest(item_index, false);
            item->item.flags.set(_item_does_not_accelerate_bit, true);
            item->item.flags.set(_item_fix_position_bit, true);
        }
    }
}

void item_update_player_inventory(long item_index)
{
    item_datum * item = item_get(item_index);
    bool player = false;
    if (item->item.inventory_state != _item_inventory_state_free)
    {
        unit_datum * unit = unit_get(item->item.inventory_unit_index);
        player = unit->unit.player_index != NONE;
    }
    item->item.flags.set(_item_in_player_inventory_bit, player);
}

void item_hide_inventory(long item_index)
{
    item_datum * item = item_get(item_index);
    assert_tag_debug_untracked_jul_11_2011(682, item->item.inventory_state==_item_inventory_state_readied || item->item.inventory_state==_item_inventory_state_stowed);
    assert_tag_debug_untracked_jul_11_2011(683, !TEST_FLAG(item->object.flags, _object_hidden_bit) || unit_does_not_show_readied_weapon(item->item.inventory_unit_index));
    if (item->object.parent_object_index != NONE)
        object_detach(item_index);
    item->item.inventory_state = _item_inventory_state_hidden;
    object_set_hidden(item_index, true);
    object_set_in_limbo(item_index, true);
    object_activate(item_index);
}

void item_stow_inventory(long item_index, long unit_index, long unit_marker, long item_marker)
{
    item_datum * item = item_get(item_index);
    assert_tag_debug_untracked_jul_11_2011(712, item->item.inventory_state==_item_inventory_state_readied);
    assert_tag_debug_untracked_jul_11_2011(713, !TEST_FLAG(item->object.flags, _object_hidden_bit) || unit_does_not_show_readied_weapon(item->item.inventory_unit_index));
    if (item->object.parent_object_index != NONE)
        object_detach(item_index);
    item->item.inventory_state = _item_inventory_state_stowed;
    object_attach_to_marker(unit_index, unit_marker, item_index, item_marker);
}

void item_show_inventory_unattached(long item_index, long unit_index)
{
    item_datum * item = item_get(item_index);
    assert_tag_debug_untracked_jul_11_2011(734, item->item.inventory_state==_item_inventory_state_hidden);
    assert_tag_debug_untracked_jul_11_2011(735, TEST_FLAG(item->object.flags, _object_hidden_bit));
    assert_tag_debug_untracked_jul_11_2011(736, item->object.parent_object_index==NONE);
    object_definition_predict_low(item->definition_index);
    item->item.inventory_state = _item_inventory_state_readied;
    object_set_in_limbo(item_index, false);
    object_set_hidden(item_index, false);
}

void item_show_inventory(long item_index, long unit_index, long unit_marker, long item_marker)
{
    item_show_inventory_unattached(item_index, unit_index);
    item_get(item_index)->item.inventory_state = _item_inventory_state_readied;
    object_attach_to_marker(unit_index, unit_marker, item_index, item_marker);
    if (unit_does_not_show_readied_weapon(unit_index))
        object_set_hidden(item_index, true);
}

void item_unstow_inventory(long item_index, long unit_index, long unit_marker, long item_marker)
{
    item_datum * item = item_get(item_index);
    if (item->object.parent_object_index != NONE)
        object_detach(item_index);
    item->item.inventory_state = _item_inventory_state_readied;
    object_attach_to_marker(unit_index, unit_marker, item_index, item_marker);
    if (unit_does_not_show_readied_weapon(unit_index))
        object_set_hidden(item_index, true);
}

bool item_in_hand(long item_index)
{
    bool result = false;
    item_datum * item = item_get(item_index);
    if (item->item.inventory_state == _item_inventory_state_readied)
    {
        assert_tag_debug_untracked_jul_11_2011(806, item->item.inventory_unit_index!=NONE);
        assert_tag_debug_untracked_jul_11_2011(807, !TEST_FLAG(item->object.flags, _object_hidden_bit) || unit_does_not_show_readied_weapon(item->item.inventory_unit_index));
        result = true;
    }
    return result;
}

bool item_stowed(long item_index)
{
    bool result = false;
    item_datum * item = item_get(item_index);
    if (item->item.inventory_state == _item_inventory_state_stowed)
    {
        assert_tag_debug_untracked_jul_11_2011(823, item->item.inventory_unit_index!=NONE);
        assert_tag_debug_untracked_jul_11_2011(824, !TEST_FLAG(item->object.flags, _object_hidden_bit));
        result = true;
    }
    return result;
}

void item_accelerate(long item_index, vector3d const * acceleration, bool from_collision)
{
    item_datum * item = item_get(item_index);
    if (!item->item.flags.test(_item_does_not_accelerate_bit) && item->object.parent_object_index == NONE)
        object_apply_acceleration(item_index, NONE, NULL, acceleration, NULL);
}

void item_notify_acceleration(long item_index, vector3d const * acceleration)
{
    item_datum * item = item_get(item_index);
    vector3d previous;
    vector3d new_velocity;
    object_get_velocities(item_index, &previous, NULL);
    add_vectors3d(&previous, acceleration, &new_velocity);
    if (magnitude_squared3d(&new_velocity) > magnitude_squared3d(&previous))
        item->grounded_friction.notify_of_acceleration(acceleration, item_get_grounded_friction_definition(item_index));
}

void item_detonate(long item_index)
{
    item_datum * item = item_get(item_index);
    item_definition const * data = item_definition_get(item->definition_index);
    s_damage_owner owner;
    if (item->item.detonation_ticks == 0)
    {
        float delay = _real_random_range(get_random_seed_address(), "item-detonation-time", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 876,
            data->item.detonation_delay_min, data->item.detonation_delay_max);
        object_get_damage_owner(item_index, &owner);
        s_damage_reporting_info reporting;
        damage_reporting_info_build(&reporting, _damage_reporting_type_unknown, _damage_reporting_modifier_none);
        effect_new_from_object(data->item.detonating_effect.index, &owner, reporting, item_index, 0.0f, 0.0f, NULL, NULL, _effect_deterministic);
        item->item.detonation_ticks = static_cast<short>(game_seconds_to_ticks_round(delay));
    }
}

void item_get_position_even_if_in_inventory(long item_index, real_point3d * position)
{
    item_datum * item = item_get(item_index);
    if (item->item.inventory_state != _item_inventory_state_free)
        unit_get_head_position(item->item.inventory_unit_index, position);
    else
    {
        float radius;
        object_get_bounding_sphere(item_index, position, &radius);
    }
}

void item_mark_relevance(long item_index)
{
    item_datum * item = item_get(item_index);
    item->item.last_relevant_time = game_time_get();
    if (!game_is_campaign_or_survival())
        object_adjust_garbage_timer(item_index, object_garbage_time_get(_object_garbage_multiplayer_item));
}

void item_adjust_scale_and_variant(long item_index, long parent_index)
{
    item_datum * item = item_get(item_index);
    item_definition const * definition = item_definition_get(item->definition_index);
    long item_scale_setting = NONE;
    if (parent_index == NONE || parent_index == object_local_physics_object_get(item_index))
        item_scale_setting = 0;
    else if (item->item.inventory_state != _item_inventory_state_free)
    {
        unit_datum * parent = unit_get(item->item.inventory_unit_index);
        unit_definition const * data = unit_definition_get(parent->definition_index);
        bool state = item->item.inventory_state == _item_inventory_state_stowed;
        switch (data->unit.item_scale)
        {
        case 0: item_scale_setting = state ? 2 : 1; break;
        case 1: item_scale_setting = state ? 4 : 3; break;
        case 2: item_scale_setting = state ? 6 : 5; break;
        case 3: item_scale_setting = state ? 8 : 7; break;
        }
    }
    assert_tag_debug_untracked_jul_11_2011(969, item_scale_setting==NONE || VALID_INDEX(item_scale_setting, k_item_scale_setting_count));
    if (item_scale_setting != NONE && definition->item.scale[item_scale_setting] > 0.0f)
        object_set_scale(item_index, definition->item.scale[item_scale_setting], 0.0f);
    else
        object_set_scale(item_index, 1.0f, 0.0f);
}

#undef TEST_FLAG
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
