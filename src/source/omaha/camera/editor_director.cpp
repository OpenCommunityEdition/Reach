/* ---------- headers */

#include "omaha\camera\editor_director.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\camera\camera_globals.h"
#include "omaha\camera\flying_camera.h"
#include "omaha\camera\observer.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_mapping.h"
#include "omaha\game\players.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\real_math.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"

/* ---------- constants */

/* ---------- definitions */

#ifndef TAG_BLOCK_GET_ELEMENT
#define TAG_BLOCK_GET_ELEMENT(block, index, type) static_cast<type *>(tag_block_get_element_with_size((block), (index), sizeof(type)))
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- private variables */

static long const g_speed_multiples[5] =
{
    1,
    5,
    20,
    40,
    100
};

static real_point3d desired_camera_position;
static euler_angles2d desired_camera_orientation;
static long speed_multiplier_index;
static float speed_scale = 1.0f;
static bool use_desired_position = false;
static char const * editor_director_scripted_mode_strings[2] =
{
    "exiting",
    "entering"
};

/* ---------- public code */

c_editor_director::c_editor_director(void)
{
}

e_director_mode c_editor_director::get_type(void) const
{
    return _director_mode_editor;
}

bool c_editor_director::should_draw_hud_normal(void) const
{
    return false;
}

bool c_editor_director::should_draw_hud_saved_film(void) const
{
    return false;
}

c_editor_director::c_editor_director(e_output_user_index user_index) :
    c_director(user_index)
{
    set_camera_mode(_camera_mode_flying, 0.0f);
    c_flying_camera * camera = static_cast<c_flying_camera *>(get_camera());
    vector3d forward = *global_forward3d;
    if (get_output_user_index() == player_mapping_first_active_output_user() && use_desired_position)
    {
        vector3d_from_euler_angles2d(&forward, &desired_camera_orientation);
        camera->set_position(&desired_camera_position);
        use_desired_position = false;
    }
    else if (global_scenario_get()->starting_locations.count != 0 && global_scenario_get()->starting_locations.address != NULL)
    {
        scenario_player_starting_location * start_pos = TAG_BLOCK_GET_ELEMENT(&global_scenario_get()->starting_locations, 0, scenario_player_starting_location);
        vector3d_from_angle(&forward, start_pos->facing);
        camera->set_position(&start_pos->position);
    }
    camera->set_forward(&forward);
    camera->set_lock_in_xy_plane(true);
    camera->set_collision(false);
    m_unit_focus = NONE;
    m_is_scripted = false;
    m_use_roll = false;
}

void c_editor_director::update(float dt)
{
    c_director::update(dt);
}

void c_editor_director::handle_deleted_object(long object_index)
{
    c_director::handle_deleted_object(object_index);
    if (m_unit_focus == object_index)
    {
        m_unit_focus = NONE;
    }
}

void c_editor_director::get_focus(real_point3d * position, euler_angles2d * angles)
{
    if (position)
    {
        *position = get_last_observer_command()->focus_position;
    }
    if (angles)
    {
        euler_angles2d_from_vector3d(angles, &get_last_observer_command()->forward);
    }
}

void c_editor_director::move_to_point(real_point3d const * position)
{
    real_point3d point;
    point_from_line3d(position, &get_last_observer_command()->forward, -2.5f, &point);
    get_camera()->set_position(&point);
}

void c_editor_director::set_position(real_point3d const * position, euler_angles2d const * angles)
{
    vector3d forward;
    vector3d_from_euler_angles2d(&forward, angles);
    get_camera()->set_position(position);
    get_camera()->set_forward(&forward);
}

void c_editor_director::set_position_and_roll(real_point3d const * position, euler_angles3d const * angles)
{
    real_matrix4x3 matrix;
    matrix4x3_rotation_from_angles(&matrix, angles->yaw, angles->pitch, angles->roll);

    float roll;
    if (fabs(fabs(matrix.forward.k) - 1.0f) >= k_real_epsilon)
    {
        roll = arctangent(matrix.left.k, matrix.up.k);
    }
    else
    {
        roll = 0.0f;
    }

    get_camera()->set_position(position);
    get_camera()->set_forward(&matrix.forward);
    get_camera()->set_roll(roll);
}

void c_editor_director::set_focus(real_point3d const * position, euler_angles2d const * angles)
{
    set_position(position, angles);
}

void c_editor_director::bump_speed(void)
{
    speed_multiplier_index = (speed_multiplier_index + 1) % NUMBEROF(g_speed_multiples);
    float camera_speed = get_speed();
    if (camera_speed > 10.0f)
    {
        output_message("speed is now %dx", static_cast<long>(camera_speed));
    }
    else
    {
        output_message("speed is now %.1fx", camera_speed);
    }
}

float c_editor_director::get_speed(void)
{
    return g_director_camera_speed_scale * static_cast<float>(g_speed_multiples[speed_multiplier_index]) * speed_scale;
}

bool c_editor_director::use_roll(bool enable)
{
    bool old_value = m_use_roll;
    m_use_roll = enable;
    get_camera()->enable_roll(enable);
    if (!m_use_roll)
    {
        get_camera()->set_roll(0.0f);
    }
    return old_value;
}

void c_editor_director::set_unit_focus(long unit_index)
{
    m_unit_focus = unit_index;
}

long c_editor_director::get_unit_focus(void) const
{
    return m_unit_focus;
}

void c_editor_director::set_scripted(bool scripted)
{
    if (scripted)
    {
        set_camera_mode(_camera_mode_scripted, 0.0f);
    }
    else
    {
        set_camera_mode(_camera_mode_flying, 0.0f);
        c_flying_camera * camera = static_cast<c_flying_camera *>(get_camera());
        camera->set_position(&get_last_observer_command()->focus_position);
        camera->set_forward(&get_last_observer_command()->forward);
        camera->set_lock_in_xy_plane(true);
    }
    m_is_scripted = scripted;
    output_message("%s scripted camera mode", editor_director_scripted_mode_strings[scripted]);
}

bool c_editor_director::get_scripted(void) const
{
    return m_is_scripted;
}

bool editor_director_valid(void)
{
    e_output_user_index user_index = player_mapping_first_active_output_user();
    bool valid = false;
    if (VALID_INDEX(user_index, k_number_of_output_users))
    {
        c_director * director = director_get(user_index);
        valid = director->get_type() == _director_mode_editor;
    }
    return valid;
}

c_editor_director * get_editor_director(void)
{
    c_editor_director * director = static_cast<c_editor_director *>(director_get(player_mapping_first_active_output_user()));
    assert_decomp(director->get_type()==_director_mode_editor, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\camera\\editor_director.cpp", 326);
    return director;
}

void editor_director_set_position(real_point3d const * position, euler_angles2d const * orientation)
{
    if (!editor_director_valid())
    {
        desired_camera_position = *position;
        desired_camera_orientation = *orientation;
        use_desired_position = true;
    }
    else
    {
        get_editor_director()->set_position(position, orientation);
        use_desired_position = false;
    }
}

void editor_director_save_position(void)
{
    e_output_user_index user_index = player_mapping_first_active_output_user();
    if (VALID_INDEX(user_index, k_number_of_output_users) && global_structure_bsp_active_mask_get() != 0)
    {
        euler_angles2d_from_vector3d(&desired_camera_orientation, &observer_get_camera(user_index)->forward);
        desired_camera_position = observer_get_camera(user_index)->position;
        use_desired_position = true;
    }
}

/* ---------- private code */
