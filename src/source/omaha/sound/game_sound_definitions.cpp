#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\game_sound_definitions.cpp"

/* ---------- headers */

#include "omaha\sound\game_sound_definitions.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\math\matrix_math.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include <math.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_tag_struct_legacy_vtable sound_playback_parameter_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sound_playback_parameter_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sound_playback_parameter_definition_vtable_shim(&sound_playback_parameter_definition_legacy_vtable, &sound_playback_parameter_definition_manual_fixup);

/* ---------- public code */

float real_decibels_to_gain(real_decibel gain_db)
{
    return power_10(gain_db.to_real() / 20.0f);
}

float power_10(float exponent)
{
    return exp(exponent * k_ln10_gain);
}

real_decibel convert_real_to_decibels_direct(float gain_in_decibels)
{
    real_decibel gain_db;
    gain_db.db = gain_in_decibels;
    return gain_db;
}

real_decibel pin_gain_db(real_decibel gain_db)
{
    return PIN(gain_db, k_minimum_sound_gain_db, k_maximum_sound_gain_db);
}

real_decibel real_decibel_interpolate(e_sound_gain_scale_type scale_type, real_decibel start_gain, real_decibel end_gain, float t)
{
    real_decibel scaled_gain_db = end_gain;

    switch (scale_type)
    {
    case _sound_gain_scale_linear:
        {
            scaled_gain_db.db = interpolate_linear(start_gain.to_real(), end_gain.to_real(), t);
        }
        break;
    case _sound_gain_scale_power:
        {
            float source_gain = real_decibels_to_gain(start_gain);
            float target_gain = real_decibels_to_gain(end_gain);
            float scale = source_gain < target_gain ? square_root(t) : 1.0f - square_root(1.0f - t);
            float gain = interpolate_linear(source_gain, target_gain, scale);
            scaled_gain_db = real_gain_to_decibels(gain);
        }
        break;
    case _sound_gain_scale_inverse_power:
        {
            float source_gain = real_decibels_to_gain(start_gain);
            float target_gain = real_decibels_to_gain(end_gain);
            float scale = source_gain < target_gain ? 1.0f - square_root(1.0f - t) : square_root(t);
            float gain = interpolate_linear(source_gain, target_gain, scale);
            scaled_gain_db = real_gain_to_decibels(gain);
        }
        break;
    case _sound_gain_scale_intensity:
        {
            float source_gain = real_decibels_to_gain(start_gain);
            float target_gain = real_decibels_to_gain(end_gain);
            float gain = interpolate_linear(source_gain, target_gain, t);
            scaled_gain_db = real_gain_to_decibels(gain);
        }
        break;
    case _sound_gain_scale_ease_in_out:
        {
            float source_gain = real_decibels_to_gain(start_gain);
            float target_gain = real_decibels_to_gain(end_gain);
            float gain = interpolate_linear(source_gain, target_gain, ease_in_ease_out(t));
            scaled_gain_db = real_gain_to_decibels(gain);
        }
        break;
    default:
        halt_tag_debug_untracked_jul_11_2011(96, "halt()");
        break;
    }

    return scaled_gain_db;
}

real_decibel scale_real_decibel(e_sound_gain_scale_type scale_type, real_decibel gain_db, float scale)
{
    scale = PIN(scale, 0.0f, 1.0f);
    return real_decibel_interpolate(scale_type, k_minimum_sound_gain_db, gain_db, scale);
}

real_decibel real_decibel_difference(real_decibel start, real_decibel end)
{
    real_decibel difference = end;
    difference.db -= start.db;
    return difference;
}

real_decibel real_gain_to_decibels(float gain)
{
    float valid_gain = PIN(gain, 0.0f, 1.0f);
    float decibels;

    if (gain > 0.0f)
    {
        decibels = 20.0f * log10(valid_gain);
        decibels = PIN(decibels, k_minimum_sound_gain_db.to_real(), k_maximum_sound_gain_db.to_real());
    }
    else
    {
        decibels = k_minimum_sound_gain_db.to_real();
    }

    real_decibel gain_db;
    gain_db.db = decibels;
    return pin_gain_db(gain_db);
}

float sound_playback_parameter_get_value(s_sound_playback_parameter const * parameter, unsigned long * in_out_random_seed, float scale)
{
    assert_tag_debug_untracked_jul_11_2011(146, parameter);
    assert_tag_debug_untracked_jul_11_2011(147, in_out_random_seed);

    float scale_value = interpolate_linear(parameter->scale_lower_bound, parameter->scale_upper_bound, scale);
    float random_value = parameter->random_base + _real_random_range(in_out_random_seed, NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 150, -parameter->random_variance, parameter->random_variance);

    return scale_value + random_value;
}

void sound_location_set_forward(s_sound_location * sound_location, vector3d const * forward)
{
    vector3d normalized_forward = *forward;
    normalize3d_with_default(&normalized_forward, global_forward3d);
    quaternion_from_unit_vectors(&sound_location->orientation, global_forward3d, &normalized_forward);

    matrix3x3 matrix;
    matrix3x3_rotation_from_quaternion(&matrix, &sound_location->orientation);
    float cos_angle = dot_product3d(&normalized_forward, &matrix.forward);
    assert_tag_debug_untracked_jul_11_2011(170, _realcmp(cos_angle, 1.0f, k_valid_real_epsilon));
}

void sound_location_set_identity_forward(s_sound_location * sound_location)
{
    assert_tag_debug_untracked_jul_11_2011(179, sound_location);
    sound_location->orientation = *global_identity_quaternion;
}

/* ---------- private code */
