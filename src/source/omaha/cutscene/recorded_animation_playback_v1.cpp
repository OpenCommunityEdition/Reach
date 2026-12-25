/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cutscene\\recorded_animation_playback_v1.cpp"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cutscene\recorded_animation_initialize.h"
#include "omaha\cutscene\recorded_animation_playback_v1.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

static void apply_animation_seat(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_aiming_speed(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_control_flags(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_primary_weapon_index(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_secondary_weapon_index(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_throttle(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_facing_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_aiming_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_looking_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_angle_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);
static void apply_multi_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream);

/* ---------- globals */

long const animation_event_v1_bs_codes[2] = { _2byte, _2byte };
long const animation_seat_set_event_v1_bs_codes[1] = { _1byte };
long const aiming_speed_set_event_v1_bs_codes[1] = { _1byte };
long const control_flags_set_event_v1_bs_codes[1] = { _8byte };
long const primary_weapon_index_set_event_v1_bs_codes[1] = { _2byte };
long const secondary_weapon_index_set_event_v1_bs_codes[1] = { _2byte };
long const throttle_set_event_v1_bs_codes[2] = { _4byte, _4byte };
long const multi_vector_set_event_v1_bs_codes[3] = { _4byte, _4byte, _4byte };
long const angle_vector_set_event_v1_bs_codes[2] = { _4byte, _4byte };

/* ---------- private variables */

static void (*apply_funcs[NUMBER_OF_PLAYBACK_V1_EVENTS])(unit_control_data *, animation_event_v1 const *, char const **) =
{
    0,
    0,
    apply_animation_seat,
    apply_aiming_speed,
    apply_control_flags,
    apply_primary_weapon_index,
    apply_throttle,
    0,
    0,
    apply_facing_vector,
    apply_aiming_vector,
    apply_looking_vector,
    apply_multi_vector,
    apply_multi_vector,
    apply_multi_vector,
    apply_multi_vector,
    apply_secondary_weapon_index,
    apply_angle_vector,
    apply_angle_vector,
    apply_angle_vector,
    apply_angle_vector,
    apply_angle_vector,
    apply_angle_vector,
    apply_angle_vector,
};

/* ---------- public code */

void recorded_animation_initialize_event_stream_v1(animation_playback_controller * animation_state, unit_control_data * control, char const ** playback_stream, unsigned char unit_control_version)
{
    (void)animation_state;
    recorded_animation_initialize_unit_control(control, playback_stream, unit_control_version);
}

bool recorded_animation_apply_event_stream_v1(animation_playback_controller * animation_state, unit_control_data * control, long * ticks, char const ** playback_stream)
{
    bool success = true;

    (void)animation_state;

    assert_tag_debug_untracked_jul_11_2011(190, control);
    assert_tag_debug_untracked_jul_11_2011(191, ticks);
    assert_tag_debug_untracked_jul_11_2011(192, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(193, *playback_stream);

    {
        animation_event_v1 const * event = reinterpret_cast<animation_event_v1 const *>(*playback_stream);

        while (*ticks >= event->time_delta && event->type != _playback_v1_end)
        {
            assert_tag_debug_untracked_jul_11_2011(200, VALID_INDEX(event->type, NUMBEROF(apply_funcs)));

            if (apply_funcs[event->type] != 0)
            {
                apply_funcs[event->type](control, event, playback_stream);
            }
            else
            {
                *playback_stream += sizeof(animation_event_v1);
            }

            *ticks -= event->time_delta;
            event = reinterpret_cast<animation_event_v1 const *>(*playback_stream);
        }

        success = event->type != _playback_v1_end || *ticks != event->time_delta;
    }

    return success;
}

void byte_swap_recording_stream_v1(void * data, long size, unsigned char unit_control_version)
{
    (void)data;
    (void)size;
    (void)unit_control_version;
}

/* ---------- private code */

static void apply_animation_seat(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    animation_seat_set_event_v1 const * event = reinterpret_cast<animation_seat_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(28, control);
    assert_tag_debug_untracked_jul_11_2011(28, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(28, anim_event_v1->type==_playback_v1_animation_seat_set);
    assert_tag_debug_untracked_jul_11_2011(28, playback_stream);

    control->animation_seat = event->animation_seat;
    *playback_stream += sizeof(animation_seat_set_event_v1);
}

static void apply_aiming_speed(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    aiming_speed_set_event_v1 const * event = reinterpret_cast<aiming_speed_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(29, control);
    assert_tag_debug_untracked_jul_11_2011(29, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(29, anim_event_v1->type==_playback_v1_aiming_speed_set);
    assert_tag_debug_untracked_jul_11_2011(29, playback_stream);

    control->aiming_speed = event->aiming_speed;
    *playback_stream += sizeof(aiming_speed_set_event_v1);
}

static void apply_control_flags(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    control_flags_set_event_v1 const * event = reinterpret_cast<control_flags_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(30, control);
    assert_tag_debug_untracked_jul_11_2011(30, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(30, anim_event_v1->type==_playback_v1_control_flags_set);
    assert_tag_debug_untracked_jul_11_2011(30, playback_stream);

    control->control_flags = event->control_flags;
    *playback_stream += sizeof(control_flags_set_event_v1);
}

static void apply_primary_weapon_index(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    primary_weapon_index_set_event_v1 const * event = reinterpret_cast<primary_weapon_index_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(36, control);
    assert_tag_debug_untracked_jul_11_2011(37, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(38, anim_event_v1->type==_playback_v1_primary_weapon_index_set);
    assert_tag_debug_untracked_jul_11_2011(39, playback_stream);

    control->weapon_set.weapon_indices[_unit_weapon_set_primary] = static_cast<char>(event->weapon_index);
    *playback_stream += sizeof(primary_weapon_index_set_event_v1);
}

static void apply_secondary_weapon_index(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    secondary_weapon_index_set_event_v1 const * event = reinterpret_cast<secondary_weapon_index_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(47, control);
    assert_tag_debug_untracked_jul_11_2011(48, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(49, anim_event_v1->type==_playback_v1_secondary_weapon_index_set);
    assert_tag_debug_untracked_jul_11_2011(50, playback_stream);

    control->weapon_set.weapon_indices[_unit_weapon_set_secondary] = static_cast<char>(event->weapon_index);
    *playback_stream += sizeof(secondary_weapon_index_set_event_v1);
}

static void apply_throttle(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    throttle_set_event_v1 const * event = reinterpret_cast<throttle_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(60, control);
    assert_tag_debug_untracked_jul_11_2011(61, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(62, anim_event_v1->type==_playback_v1_throttle_set);
    assert_tag_debug_untracked_jul_11_2011(63, playback_stream);

    control->throttle.i = event->throttle.i;
    control->throttle.j = event->throttle.j;
    control->throttle.k = 0.0f;
    *playback_stream += sizeof(throttle_set_event_v1);
}

static void apply_facing_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    facing_vector_set_event_v1 const * event = reinterpret_cast<facing_vector_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(71, control);
    assert_tag_debug_untracked_jul_11_2011(71, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(71, anim_event_v1->type==_playback_v1_facing_vector_set);
    assert_tag_debug_untracked_jul_11_2011(71, playback_stream);

    control->facing_vector = event->facing_vector;
    *playback_stream += sizeof(facing_vector_set_event_v1);
}

static void apply_aiming_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    aiming_vector_set_event_v1 const * event = reinterpret_cast<aiming_vector_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(72, control);
    assert_tag_debug_untracked_jul_11_2011(72, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(72, anim_event_v1->type==_playback_v1_aiming_vector_set);
    assert_tag_debug_untracked_jul_11_2011(72, playback_stream);

    control->aiming_vector = event->aiming_vector;
    *playback_stream += sizeof(aiming_vector_set_event_v1);
}

static void apply_looking_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    looking_vector_set_event_v1 const * event = reinterpret_cast<looking_vector_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(73, control);
    assert_tag_debug_untracked_jul_11_2011(73, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(73, anim_event_v1->type==_playback_v1_looking_vector_set);
    assert_tag_debug_untracked_jul_11_2011(73, playback_stream);

    control->looking_vector = event->looking_vector;
    *playback_stream += sizeof(looking_vector_set_event_v1);
}

static void apply_angle_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    angle_vector_set_event_v1 const * event = reinterpret_cast<angle_vector_set_event_v1 const *>(anim_event_v1);
    vector3d vector;

    assert_tag_debug_untracked_jul_11_2011(83, control);
    assert_tag_debug_untracked_jul_11_2011(84, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(85, anim_event_v1->type>=_playback_v1_facing_angles_set && anim_event_v1->type<=_playback_v1_facing_aiming_looking_angles_set);
    assert_tag_debug_untracked_jul_11_2011(86, playback_stream);

    vector3d_from_euler_angles2d(&vector, &event->angles);

    if (event->type != _playback_v1_aiming_looking_angles_set || event->type == _playback_v1_facing_angles_set)
    {
        control->facing_vector = vector;
    }

    if (event->type != _playback_v1_facing_looking_angles_set || event->type == _playback_v1_aiming_angles_set)
    {
        control->aiming_vector = vector;
    }

    if (event->type != _playback_v1_facing_aiming_angles_set || event->type == _playback_v1_looking_angles_set)
    {
        control->looking_vector = vector;
    }

    *playback_stream += sizeof(angle_vector_set_event_v1);
}

static void apply_multi_vector(unit_control_data * control, animation_event_v1 const * anim_event_v1, char const ** playback_stream)
{
    multi_vector_set_event_v1 const * event = reinterpret_cast<multi_vector_set_event_v1 const *>(anim_event_v1);

    assert_tag_debug_untracked_jul_11_2011(113, control);
    assert_tag_debug_untracked_jul_11_2011(114, anim_event_v1);
    assert_tag_debug_untracked_jul_11_2011(115, anim_event_v1->type>=_playback_v1_facing_aiming_vector_set&&anim_event_v1->type<=_playback_v1_facing_aiming_looking_vector_set);
    assert_tag_debug_untracked_jul_11_2011(116, playback_stream);

    if (event->type != _playback_v1_aiming_looking_vector_set)
    {
        control->facing_vector = event->vector;
    }

    if (event->type != _playback_v1_facing_looking_vector_set)
    {
        control->aiming_vector = event->vector;
    }

    if (event->type != _playback_v1_facing_aiming_vector_set)
    {
        control->looking_vector = event->vector;
    }

    *playback_stream += sizeof(multi_vector_set_event_v1);
}
