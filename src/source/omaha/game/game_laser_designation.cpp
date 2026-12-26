#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\game_laser_designation.cpp"

/* ---------- headers */

#include "omaha\game\game_laser_designation.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\camera\director.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_engine.h"
#include "omaha\game\game_engine_default.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\interface\chud\chud.h"
#include "omaha\interface\chud\chud_navpoints.h"
#include "omaha\items\equipment_types.h"
#include "omaha\math\real_math.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\objects\objects.h"
#include "omaha\physics\collision_constants.h"
#include "omaha\physics\collisions.h"
#include "omaha\simulation\game_interface\simulation_game_action.h"
#include "omaha\simulation\game_interface\simulation_game_bipeds.h"
#include "omaha\simulation\game_interface\simulation_game_events.h"
#include "omaha\sound\game_sound.h"
#include "omaha\text\static_wchar_string.h"
#include "omaha\units\bipeds.h"
#include "omaha\units\units.h"

/* ---------- constants */

static float const k_laser_designation_maximum_range = 100.0f;
static float const k_laser_designation_laser_radius = 0.1f;

/* ---------- definitions */

/* ---------- prototypes */

static long find_unit_locked_on_index(s_lasing_datum * lasing_datum, long unit_index);

/* ---------- globals */

bool g_objective_allow_laser_designation_selection_of_objectives = true;
bool g_laser_designation_requires_equipment = true;
float g_laser_designation_laser_point_fade_out_seconds = 5.0f;
bool g_laser_designation_control_enable = false;
bool g_laser_designation_control_as_toggle = false;
bool g_laser_designation_allow_firing_at_own_laser = false;
t_restricted_allocation_manager<4, NULL, NULL, &__tls_set_g_lasing_data_allocator> g_lasing_data_allocator;
__declspec(thread) s_data_array * g_lasing_data;

/* ---------- public code */

void __tls_set_g_lasing_data_allocator(void * new_address)
{
    data_set_new_base_address(&g_lasing_data, static_cast<s_data_array *>(new_address));
}

void laser_designation_initialize(void)
{
    g_lasing_data = data_new("lasing", k_maximum_lasing_data, sizeof(s_lasing_datum), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 61, &g_lasing_data_allocator);
}

void laser_designation_dispose(void)
{
    data_dispose(g_lasing_data, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 67);
}

void laser_designation_initialize_for_new_map(void)
{
    data_make_valid(g_lasing_data);
}

void laser_designation_dispose_from_old_map(void)
{
    data_make_invalid(g_lasing_data);
}

void laser_designation_enable_laser(long unit_index, bool enable)
{
    if (enable)
    {
        laser_designation_info_add(unit_index);
    }
    else
    {
        long lasing_index = laser_designation_info_get_index(unit_index);

        if (lasing_index != NONE)
        {
            s_lasing_datum * lasing_datum = lasing_get(lasing_index);

            lasing_datum->fade_out_time = game_time_get() + game_seconds_to_ticks_round(g_laser_designation_laser_point_fade_out_seconds);
        }
    }

    if (game_is_authoritative())
    {
        simulation_action_object_update<e_simulation_biped_update_flag>(unit_index, _simulation_biped_update_laser_designation_bit);
    }
}

void laser_designation_notify_locked_on(long unit_index, long weapon_owner_unit_index)
{
    assert_tag_debug_untracked_jul_11_2011(171, weapon_owner_unit_index!=NONE);

    biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

    if (biped->laser_designation_index != NONE)
    {
        s_lasing_datum * lasing_datum = lasing_get(biped->laser_designation_index);
        long locked_on_index = find_unit_locked_on_index(lasing_datum, weapon_owner_unit_index);

        if (locked_on_index == NONE)
        {
            long free_slot_index = find_unit_locked_on_index(lasing_datum, NONE);

            if (free_slot_index != NONE)
            {
                lasing_datum->locked_on_unit_indices[free_slot_index] = weapon_owner_unit_index;
            }
            else
            {
                generate_event(_event_warning, "game:laser_designation: ran out of slots in lock on table");
            }
        }
    }
}

static long find_unit_locked_on_index(s_lasing_datum * lasing_datum, long unit_index)
{
    long locked_on_index = NONE;

    for (long index = 0; index < k_maximum_units_locked_on_laser; index++)
    {
        if (lasing_datum->locked_on_unit_indices[index] == unit_index)
        {
            locked_on_index = index;
            break;
        }
    }

    return locked_on_index;
}

void laser_designation_biped_update(long biped_index)
{
    biped_datum * biped = static_cast<biped_datum *>(object_get_and_verify_type(biped_index, _object_type_mask_biped));
    bool control_pressed = biped->unit.control_flags.test(_unit_control_laser_designation_bit);

    if (g_laser_designation_control_enable && laser_designation_biped_is_laser_equipped(biped_index))
    {
        if (g_laser_designation_control_as_toggle)
        {
            if (control_pressed && !biped->laser_designation_control_was_pressed)
            {
                bool is_lasing = laser_designation_is_lasing_button_pressed(biped_index);

                laser_designation_state_request(biped_index, !is_lasing);
            }
        }
        else if (control_pressed != biped->laser_designation_control_was_pressed)
        {
            laser_designation_state_request(biped_index, control_pressed);
        }
    }

    biped->laser_designation_control_was_pressed = control_pressed;
}

void laser_designation_state_request(long unit_index, bool enable)
{
    if (!handle_laser_designation_objective_selection(unit_index, enable))
    {
        laser_designation_enable_laser(unit_index, enable);
        if (game_is_predicted())
        {
            s_simulation_biped_laser_designation_event_data event_data;

            event_data.enable = enable;
            simulation_event_generate_for_authority(_simulation_event_type_biped_laser_designation, 1, &unit_index, sizeof(event_data), &event_data);
        }
    }
}

bool handle_laser_designation_objective_selection(long unit_index, bool enable)
{
    bool handled = false;

    if (enable)
    {
        biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

        if (!laser_designation_is_lasing_button_pressed(unit_index) && current_game_engine() && g_objective_allow_laser_designation_selection_of_objectives)
        {
            handled = current_game_engine()->handle_player_laser_designation(biped->unit.player_index);
        }
    }

    return handled;
}

bool laser_designation_biped_is_laser_equipped(long biped_index)
{
    bool equipped = false;

    if (g_laser_designation_requires_equipment)
    {
        long equipment_index = unit_get_current_equipment(biped_index);

        if (equipment_index != NONE)
        {
            object_datum const * equipment = static_cast<object_datum const *>(object_get_and_verify_type(equipment_index, _object_type_mask_equipment));

            if (equipment_definition_has_type(equipment->object.definition_index, _equipment_type_laser_designation))
            {
                equipped = true;
            }
        }
    }
    else
    {
        equipped = true;
    }

    return equipped;
}

void laser_designation_pre_object_update(void)
{
    c_lasing_iterator lasing_iterator;

    lasing_iterator.begin();
    while (lasing_iterator.next())
    {
        s_lasing_datum * lasing_datum = lasing_iterator.get_datum();

        memset(lasing_datum->locked_on_unit_indices, NONE, sizeof(lasing_datum->locked_on_unit_indices));
    }
}

void laser_designation_post_object_update(void)
{
    c_lasing_iterator lasing_iterator;

    lasing_iterator.begin();
    while (lasing_iterator.next())
    {
        s_lasing_datum * lasing_datum = lasing_iterator.get_datum();

        if (lasing_datum->fade_out_time == 0.0f)
        {
            real_point3d camera_position;
            vector3d camera_forward;
            vector3d vector;
            collision_result collision;

            director_game_camera_deterministic(lasing_datum->unit_index, &camera_position, &camera_forward);
            scale_vector3d(&camera_forward, k_laser_designation_maximum_range, &vector);

            bool hit = collision_test_vector(_collision_test_for_laser_designation, &camera_position, &vector, lasing_datum->unit_index, NONE, &collision);

            lasing_datum->object_index = NONE;
            if (hit)
            {
                lasing_datum->point = collision.point;
                if (collision.type == _collision_result_object && static_cast<object_datum const *>(object_get(collision.object_index))->object.flags.test(_object_can_be_laser_designated_bit))
                {
                    real_point3d object_origin;

                    lasing_datum->object_index = collision.object_index;
                    object_get_origin_interpolated(collision.object_index, &object_origin);
                    vector_from_points3d(&object_origin, &collision.point, &lasing_datum->object_offset);
                }
            }
        }
        else if (lasing_datum->fade_out_time < game_time_get())
        {
            laser_designation_info_delete(lasing_datum->unit_index);
        }
    }
}

void laser_designation_handle_deleted_object(long object_index)
{
    c_lasing_iterator lasing_iterator;

    lasing_iterator.begin();
    while (lasing_iterator.next())
    {
        s_lasing_datum * lasing_datum = lasing_iterator.get_datum();

        if (lasing_datum->object_index == object_index)
        {
            real_point3d object_origin;

            object_get_origin_interpolated(object_index, &object_origin);
            point_from_line3d(&object_origin, &lasing_datum->object_offset, 1.0f, &lasing_datum->point);
            lasing_datum->object_index = NONE;
        }
    }

    if (object_get_type(object_index) == _object_type_biped)
    {
        laser_designation_info_delete(object_index);
    }
}

void laser_designation_info_add(long unit_index)
{
    if (unit_index != NONE)
    {
        biped_datum * biped = static_cast<biped_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

        if (biped->laser_designation_index == NONE)
        {
            biped->laser_designation_index = datum_new(g_lasing_data);
        }

        if (biped->laser_designation_index != NONE)
        {
            s_lasing_datum * lasing_datum = lasing_get(biped->laser_designation_index);

            lasing_datum->unit_index = unit_index;
            lasing_datum->object_index = NONE;
            lasing_datum->fade_out_time = 0;
            memset(lasing_datum->locked_on_unit_indices, NONE, sizeof(lasing_datum->locked_on_unit_indices));
        }
        else
        {
            generate_event(_event_error, "objects: not enough slots in the laser designation table");
        }
    }
}

void laser_designation_info_delete(long unit_index)
{
    if (unit_index != NONE)
    {
        biped_datum * biped = static_cast<biped_datum *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

        if (biped->laser_designation_index != NONE)
        {
            datum_delete(g_lasing_data, biped->laser_designation_index);
            biped->laser_designation_index = NONE;
        }
    }
}

void laser_designation_submit_navpoints(e_output_user_index user_index)
{
    c_static_wchar_string<16> service_tag;
    c_lasing_iterator lasing_iterator;

    lasing_iterator.begin();
    while (lasing_iterator.next())
    {
        s_lasing_datum const * lasing_datum = lasing_iterator.get_datum();
        biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(lasing_datum->unit_index, _object_type_mask_biped));

        if (biped->unit.player_index != NONE)
        {
            player_datum const * lasing_player = player_get(biped->unit.player_index);
            player_datum const * viewer_player = player_get(player_mapping_get_player_by_output_user(user_index));

            if (viewer_player && lasing_player && lasing_player->unit_index != NONE && viewer_player->unit_index != NONE)
            {
                bool is_locked_on = false;

                if (lasing_player->unit_index == viewer_player->unit_index)
                {
                    for (long index = 0; index < k_maximum_units_locked_on_laser; index++)
                    {
                        if (lasing_datum->locked_on_unit_indices[index] != NONE)
                        {
                            is_locked_on = true;
                        }
                    }
                }

                unit_datum const * lasing_unit = static_cast<unit_datum const *>(object_get_and_verify_type(lasing_player->unit_index, _object_type_mask_unit));
                unit_datum const * viewer_unit = static_cast<unit_datum const *>(object_get_and_verify_type(viewer_player->unit_index, _object_type_mask_unit));

                if (!game_team_is_enemy(viewer_unit->unit.team, lasing_unit->unit.team))
                {
                    c_chud_navpoint navpoint;

                    navpoint.alpha = 1.0f;
                    navpoint.flags.clear();
                    navpoint.flags.set(_chud_navpoint_name_bit, true);
                    navpoint.flags.set(_chud_navpoint_show_on_motion_sensor_bit, true);
                    navpoint.icon_type = _chud_navpoint_icon_type_none;
                    navpoint.color_type = is_locked_on ? _chud_navpoint_color_type_laser_designation_locked_on : _chud_navpoint_color_type_laser_designation;
                    navpoint.arrow_type = is_locked_on ? _chud_navpoint_arrow_type_laser_designation_locked_on : _chud_navpoint_arrow_type_laser_designation;
                    navpoint.navpoint_identifier = lasing_iterator.get_index();
                    laser_designation_get_laser_point(lasing_player->unit_index, &navpoint.position_worldspace);
                    service_tag.set(lasing_player->current_configuration.client.appearance.service_tag);
                    service_tag.copy_to(navpoint.navpoint_text, NUMBEROF(navpoint.navpoint_text));
                    chud_submit_navpoint(user_index, &navpoint);
                }
            }
        }
    }
}

bool laser_designation_is_laser_on(long unit_index)
{
    return laser_designation_info_get_index(unit_index) != NONE;
}

bool laser_designation_is_lasing_button_pressed(long unit_index)
{
    bool button_pressed = false;

    if (unit_index != NONE)
    {
        biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

        if (biped->laser_designation_index != NONE)
        {
            s_lasing_datum const * lasing_datum = lasing_get(biped->laser_designation_index);

            button_pressed = lasing_datum->fade_out_time == 0;
        }
    }

    return button_pressed;
}

float laser_designation_get_laser_radius(void)
{
    return k_laser_designation_laser_radius;
}

bool laser_designation_get_laser_point(long unit_index, real_point3d * position)
{
    bool found = false;

    assert_tag_debug_untracked_jul_11_2011(485, position);

    if (unit_index != NONE)
    {
        biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

        if (biped->laser_designation_index != NONE)
        {
            s_lasing_datum const * lasing_datum = lasing_get(biped->laser_designation_index);

            if (lasing_datum->object_index != NONE)
            {
                real_point3d object_origin;

                object_get_origin_interpolated(lasing_datum->object_index, &object_origin);
                point_from_line3d(&object_origin, &lasing_datum->object_offset, 1.0f, position);
            }
            else
            {
                *position = lasing_datum->point;
            }
            found = true;
        }
    }

    return found;
}

bool laser_designation_get_laser_object(long unit_index, long * out_object_index)
{
    bool found = false;

    assert_tag_debug_untracked_jul_11_2011(517, out_object_index);

    if (unit_index != NONE)
    {
        biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

        if (biped->laser_designation_index != NONE)
        {
            s_lasing_datum const * lasing_datum = lasing_get(biped->laser_designation_index);

            *out_object_index = lasing_datum->object_index;
            found = true;
        }
    }

    return found;
}

void hs_laser_designation_allow_object_to_be_lased(long object_index, bool allow)
{
    bool success = false;

    if (object_index != NONE)
    {
        object_datum * object = static_cast<object_datum *>(object_try_and_get_and_verify_type(object_index, NONE));

        if (object)
        {
            object->object.flags.set(_object_can_be_laser_designated_bit, allow);
            success = true;
        }
    }

    if (!success)
    {
        generate_event(_event_warning, "hs_laser_designation_allow_object_to_be_lased failed.  Check that the object parameter is valid in this scenario.");
    }
}

bool hs_laser_designation_is_object_being_lased(long object_index)
{
    bool lased = false;

    if (object_index == NONE)
    {
        generate_event(_event_warning, "hs_laser_designation_is_object_being_lased failed.  Check that the object parameter is valid in this scenario.");
    }

    if (object_index != NONE)
    {
        c_lasing_iterator lasing_iterator;

        lasing_iterator.begin();
        while (lasing_iterator.next())
        {
            s_lasing_datum const * lasing_datum = lasing_iterator.get_datum();

            if (lasing_datum->object_index == object_index)
            {
                lased = true;
                break;
            }
        }
    }

    return lased;
}

void c_lasing_iterator::begin(void)
{
    c_data_iterator<s_lasing_datum>::begin(g_lasing_data);
}

bool c_lasing_iterator::next(void)
{
    bool valid = c_data_iterator<s_lasing_datum>::next();

    while (valid && get_datum()->unit_index == NONE)
    {
        valid = c_data_iterator<s_lasing_datum>::next();
    }

    return valid;
}

long laser_designation_info_get_index(long unit_index)
{
    long lasing_index = NONE;

    if (unit_index != NONE)
    {
        biped_datum const * biped = static_cast<biped_datum const *>(object_get_and_verify_type(unit_index, _object_type_mask_biped));

        lasing_index = biped->laser_designation_index;
    }

    return lasing_index;
}

/* ---------- private code */
