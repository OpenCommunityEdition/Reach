/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cutscene\\recorded_animation_playback.cpp"

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cutscene\recorded_animation_initialize.h"
#include "omaha\cutscene\recorded_animation_playback.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\units\units.h"

/* ---------- constants */

#define UNSIGNED_CHAR_MAX 255

enum
{
    k_vector_controller_yaw_half_range = 1000,
    k_vector_controller_yaw_full_range = 2000,
};

/* ---------- definitions */

/* ---------- prototypes */

static void apply_animation_seat(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);
static void apply_aiming_speed(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);
static void apply_control_flags(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);
static void apply_primary_weapon_index(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);
static void apply_secondary_weapon_index(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);
static void apply_throttle(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);
static void update_controller_char(vector_char_difference_data const * event_data, direction_playback_controller * control);
static void update_controller_short(vector_short_difference_data const * event_data, direction_playback_controller * control);
static void uncompress_vector_from_controller(vector3d * vector, direction_playback_controller const * controller);
static void apply_vector_char_difference(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);
static void apply_vector_short_difference(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream);

/* ---------- globals */

long const animation_seat_event_data_bs_codes[1] = { _1byte };
long const aiming_speed_event_data_bs_codes[1] = { _1byte };
long const control_flags_event_data_bs_codes[1] = { _8byte };
long const primary_weapon_index_event_data_bs_codes[1] = { _2byte };
long const secondary_weapon_index_event_data_bs_codes[1] = { _2byte };
long const throttle_event_data_bs_codes[2] = { _4byte, _4byte };
long const vector_char_difference_data_bs_codes[2] = { _1byte, _1byte };
long const vector_short_difference_data_bs_codes[2] = { _2byte, _2byte };

/* ---------- private variables */

static void (*apply_funcs[NUMBER_OF_PLAYBACK_EVENTS])(animation_playback_controller *, unit_control_data *, animation_event_header const *, char const **) =
{
    0,
    0,
    apply_animation_seat,
    apply_aiming_speed,
    apply_control_flags,
    apply_primary_weapon_index,
    apply_throttle,
    apply_vector_char_difference,
    apply_vector_char_difference,
    apply_vector_char_difference,
    apply_vector_char_difference,
    apply_vector_char_difference,
    apply_vector_char_difference,
    apply_vector_char_difference,
    apply_vector_char_difference,
    apply_vector_short_difference,
    apply_vector_short_difference,
    apply_vector_short_difference,
    apply_vector_short_difference,
    apply_vector_short_difference,
    apply_vector_short_difference,
    apply_vector_short_difference,
    apply_vector_short_difference,
    apply_secondary_weapon_index,
};

/* ---------- public code */

void recorded_animation_initialize_event_stream(animation_playback_controller * animation_state, unit_control_data * control, char const ** playback_stream, unsigned char unit_control_version)
{
    recorded_animation_initialize_unit_control(control, playback_stream, unit_control_version);
    *animation_state = *reinterpret_cast<animation_playback_controller const *>(*playback_stream);
    *playback_stream += sizeof(animation_playback_controller);
}

void recorded_animation_initialize_event_stream_with_size(animation_playback_controller * animation_state, unit_control_data * control, char const ** playback_stream)
{
    *control = *reinterpret_cast<unit_control_data const *>(*playback_stream);
    *playback_stream += sizeof(unit_control_data);
    *animation_state = *reinterpret_cast<animation_playback_controller const *>(*playback_stream);
    *playback_stream += sizeof(animation_playback_controller);
}

bool recorded_animation_apply_event_stream(animation_playback_controller * animation_state, unit_control_data * control, long * ticks, char const ** playback_stream)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(299, control);
    assert_tag_debug_untracked_jul_11_2011(300, ticks);
    assert_tag_debug_untracked_jul_11_2011(301, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(302, *playback_stream);

    {
        animation_event_header const * header;
        unsigned short time_delta = 0;

        while (true)
        {
            unsigned short step = 0;

            header = reinterpret_cast<animation_event_header const *>(*playback_stream);

            switch (header->event_time_type)
            {
            case _time_delta_zero:
                time_delta = 0;
                step = static_cast<unsigned short>(sizeof(animation_event_header));
                break;
            case _time_delta_one:
                time_delta = 1;
                step = static_cast<unsigned short>(sizeof(animation_event_header));
                break;
            case _time_delta_byte:
                time_delta = *reinterpret_cast<unsigned char const *>(*playback_stream + sizeof(animation_event_header));
                step = static_cast<unsigned short>(sizeof(animation_event_header) + sizeof(unsigned char));
                assert_tag_debug_untracked_jul_11_2011(325, time_delta>1&&time_delta<=UNSIGNED_CHAR_MAX);
                break;
            case _time_delta_word:
                time_delta = *reinterpret_cast<unsigned short const *>(*playback_stream + sizeof(animation_event_header));
                step = static_cast<unsigned short>(sizeof(animation_event_header) + sizeof(unsigned short));
                assert_tag_debug_untracked_jul_11_2011(330, time_delta>UNSIGNED_CHAR_MAX);
                break;
            default:
                halt_tag_debug_untracked_jul_11_2011(333, "unreachable");
                break;
            }

            if (*ticks >= time_delta && header->event_type != _playback_end)
            {
                *playback_stream += step;

                assert_tag_debug_untracked_jul_11_2011(339, header->event_type<NUMBEROF(apply_funcs));

                if (apply_funcs[header->event_type] != 0)
                {
                    apply_funcs[header->event_type](animation_state, control, header, playback_stream);
                }

                *ticks -= time_delta;
            }
            else
            {
                break;
            }
        }

        success = header->event_type != _playback_end || *ticks != time_delta;
    }

    return success;
}

void byte_swap_recording_stream(void * data, long size, unsigned char unit_control_version)
{
    (void)data;
    (void)size;
    (void)unit_control_version;
}

/* ---------- private code */

static void apply_animation_seat(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    (void)animation_state;
    animation_seat_event_data const * event_data = reinterpret_cast<animation_seat_event_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(26, control);
    assert_tag_debug_untracked_jul_11_2011(26, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(26, header);
    assert_tag_debug_untracked_jul_11_2011(26, header->event_type==_playback_animation_seat_set);

    control->animation_seat = event_data->animation_seat;
    *playback_stream += sizeof(animation_seat_event_data);
}

static void apply_aiming_speed(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    (void)animation_state;
    aiming_speed_event_data const * event_data = reinterpret_cast<aiming_speed_event_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(27, control);
    assert_tag_debug_untracked_jul_11_2011(27, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(27, header);
    assert_tag_debug_untracked_jul_11_2011(27, header->event_type==_playback_aiming_speed_set);

    control->aiming_speed = event_data->aiming_speed;
    *playback_stream += sizeof(aiming_speed_event_data);
}

static void apply_control_flags(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    (void)animation_state;
    control_flags_event_data const * event_data = reinterpret_cast<control_flags_event_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(28, control);
    assert_tag_debug_untracked_jul_11_2011(28, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(28, header);
    assert_tag_debug_untracked_jul_11_2011(28, header->event_type==_playback_control_flags_set);

    control->control_flags = event_data->control_flags;
    *playback_stream += sizeof(control_flags_event_data);
}

static void apply_primary_weapon_index(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    (void)animation_state;
    primary_weapon_index_event_data const * event_data = reinterpret_cast<primary_weapon_index_event_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(32, control);
    assert_tag_debug_untracked_jul_11_2011(33, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(34, header);
    assert_tag_debug_untracked_jul_11_2011(35, header->event_type==_playback_primary_weapon_index_set);

    control->weapon_set.weapon_indices[_unit_weapon_set_primary] = static_cast<char>(event_data->weapon_index);
    *playback_stream += sizeof(primary_weapon_index_event_data);
}

static void apply_secondary_weapon_index(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    (void)animation_state;
    secondary_weapon_index_event_data const * event_data = reinterpret_cast<secondary_weapon_index_event_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(43, control);
    assert_tag_debug_untracked_jul_11_2011(44, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(45, header);
    assert_tag_debug_untracked_jul_11_2011(46, header->event_type==_playback_secondary_weapon_index_set);

    control->weapon_set.weapon_indices[_unit_weapon_set_secondary] = static_cast<char>(event_data->weapon_index);
    *playback_stream += sizeof(secondary_weapon_index_event_data);
}

static void apply_throttle(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    (void)animation_state;
    throttle_event_data const * event_data = reinterpret_cast<throttle_event_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(56, control);
    assert_tag_debug_untracked_jul_11_2011(57, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(58, header);
    assert_tag_debug_untracked_jul_11_2011(59, header->event_type==_playback_throttle_set);

    control->throttle.i = event_data->throttle.i;
    control->throttle.j = event_data->throttle.j;
    control->throttle.k = 0.0f;
    *playback_stream += sizeof(throttle_event_data);
}

static void update_controller_char(vector_char_difference_data const * event_data, direction_playback_controller * control)
{
    control->yaw += event_data->delta_yaw;
    if (control->yaw > k_vector_controller_yaw_half_range)
    {
        control->yaw -= k_vector_controller_yaw_half_range;
    }
    else if (control->yaw < -k_vector_controller_yaw_half_range)
    {
        control->yaw += k_vector_controller_yaw_half_range;
    }

    control->pitch += event_data->delta_pitch;
}

static void update_controller_short(vector_short_difference_data const * event_data, direction_playback_controller * control)
{
    control->yaw += event_data->delta_yaw;
    if (control->yaw > k_vector_controller_yaw_half_range)
    {
        control->yaw -= k_vector_controller_yaw_half_range;
    }
    else if (control->yaw < -k_vector_controller_yaw_half_range)
    {
        control->yaw += k_vector_controller_yaw_half_range;
    }

    control->pitch += event_data->delta_pitch;
}

static void uncompress_vector_from_controller(vector3d * vector, direction_playback_controller const * controller)
{
    euler_angles2d angles;

    angles.yaw = static_cast<float>(controller->yaw) * k_full_circle / static_cast<float>(k_vector_controller_yaw_full_range);
    angles.pitch = static_cast<float>(controller->pitch) * k_full_circle / static_cast<float>(k_vector_controller_yaw_full_range);
    vector3d_from_euler_angles2d(vector, &angles);
}

static void apply_vector_char_difference(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    vector_char_difference_data const * event_data = reinterpret_cast<vector_char_difference_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(123, control);
    assert_tag_debug_untracked_jul_11_2011(124, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(125, header);
    assert_tag_debug_untracked_jul_11_2011(126, header->event_type>=_playback_vector_char_difference_set&&header->event_type-_playback_vector_char_difference_set<FLAG(NUMBER_OF_CONTROL_VECTORS));

    {
        short flags = static_cast<short>(header->event_type - _playback_vector_char_difference_set);

        if (TEST_BIT(flags, _control_vector_facing_bit))
        {
            update_controller_char(event_data, &animation_state->facing_control);
            uncompress_vector_from_controller(&control->facing_vector, &animation_state->facing_control);
        }

        if (TEST_BIT(flags, _control_vector_aiming_bit))
        {
            if (TEST_BIT(flags, _control_vector_facing_bit))
            {
                animation_state->aiming_control = animation_state->facing_control;
                control->aiming_vector = control->facing_vector;
            }
            else
            {
                update_controller_char(event_data, &animation_state->aiming_control);
                uncompress_vector_from_controller(&control->aiming_vector, &animation_state->aiming_control);
            }
        }

        if (TEST_BIT(flags, _control_vector_looking_bit))
        {
            if (TEST_BIT(flags, _control_vector_facing_bit))
            {
                animation_state->looking_control = animation_state->facing_control;
                control->looking_vector = control->facing_vector;
            }
            else if (TEST_BIT(flags, _control_vector_aiming_bit))
            {
                animation_state->looking_control = animation_state->aiming_control;
                control->looking_vector = control->aiming_vector;
            }
            else
            {
                update_controller_char(event_data, &animation_state->looking_control);
                uncompress_vector_from_controller(&control->looking_vector, &animation_state->looking_control);
            }
        }
    }

    *playback_stream += sizeof(vector_char_difference_data);
}

static void apply_vector_short_difference(animation_playback_controller * animation_state, unit_control_data * control, animation_event_header const * header, char const ** playback_stream)
{
    vector_short_difference_data const * event_data = reinterpret_cast<vector_short_difference_data const *>(*playback_stream);

    assert_tag_debug_untracked_jul_11_2011(183, control);
    assert_tag_debug_untracked_jul_11_2011(184, playback_stream);
    assert_tag_debug_untracked_jul_11_2011(185, header);
    assert_tag_debug_untracked_jul_11_2011(186, header->event_type>=_playback_vector_short_difference_set&&header->event_type-_playback_vector_short_difference_set<FLAG(NUMBER_OF_CONTROL_VECTORS));

    {
        short flags = static_cast<short>(header->event_type - _playback_vector_short_difference_set);

        if (TEST_BIT(flags, _control_vector_facing_bit))
        {
            update_controller_short(event_data, &animation_state->facing_control);
            uncompress_vector_from_controller(&control->facing_vector, &animation_state->facing_control);
        }

        if (TEST_BIT(flags, _control_vector_aiming_bit))
        {
            if (TEST_BIT(flags, _control_vector_facing_bit))
            {
                animation_state->aiming_control = animation_state->facing_control;
                control->aiming_vector = control->facing_vector;
            }
            else
            {
                update_controller_short(event_data, &animation_state->aiming_control);
                uncompress_vector_from_controller(&control->aiming_vector, &animation_state->aiming_control);
            }
        }

        if (TEST_BIT(flags, _control_vector_looking_bit))
        {
            if (TEST_BIT(flags, _control_vector_facing_bit))
            {
                animation_state->looking_control = animation_state->facing_control;
                control->looking_vector = control->facing_vector;
            }
            else if (TEST_BIT(flags, _control_vector_aiming_bit))
            {
                animation_state->looking_control = animation_state->aiming_control;
                control->looking_vector = control->aiming_vector;
            }
            else
            {
                update_controller_short(event_data, &animation_state->looking_control);
                uncompress_vector_from_controller(&control->looking_vector, &animation_state->looking_control);
            }
        }
    }

    *playback_stream += sizeof(vector_short_difference_data);
}
