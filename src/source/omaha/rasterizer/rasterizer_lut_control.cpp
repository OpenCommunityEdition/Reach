#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_LUT_control.cpp"

/* ---------- headers */

#include <xtl.h>
#include <math.h>
#include "omaha\rasterizer\rasterizer_lut_control.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_player_profile.h"

/* ---------- prototypes */

float get_linear_buffer_value_from_true_sRGB(long value, long maximum, float gamma);
float get_linear_buffer_value_from_piecewise_linear_sRGB(long value, long maximum, float gamma);
float get_linear_buffer_value_from_7e3(long value, long maximum, float gamma);

/* ---------- globals */

float gamma_adjustment[] = { 0.76f, 0.88f, 1.0f, 1.12f, 1.24f };
float black_level_adjustment[5];

/* ---------- public code */

bool c_rasterizer_LUT_control::same_curve_as(c_rasterizer_LUT_control const & other) const
{
    return buffer_format == other.buffer_format &&
        buffer_gamma == other.buffer_gamma &&
        display_gamma == other.display_gamma &&
        brightness == other.brightness &&
        black_level.red == other.black_level.red &&
        black_level.green == other.black_level.green &&
        black_level.blue == other.black_level.blue &&
        white_level.red == other.white_level.red &&
        white_level.green == other.white_level.green &&
        white_level.blue == other.white_level.blue;
}

void c_rasterizer_LUT_control::compute_LUT(_D3DGAMMARAMP & ramp)
{
    brightness = PIN(brightness, 0, 4);

    float (*get_linear_buffer_value)(long, long, float) = NULL;
    switch (buffer_format)
    {
    case _buffer_format_true_sRGB:
        get_linear_buffer_value = get_linear_buffer_value_from_true_sRGB;
        break;
    case _buffer_format_piecewise_linear_sRGB:
        get_linear_buffer_value = get_linear_buffer_value_from_piecewise_linear_sRGB;
        break;
    case _buffer_format_7e3:
        get_linear_buffer_value = get_linear_buffer_value_from_7e3;
        break;
    }
    assert_tag_debug_untracked_jul_11_2011(90, get_linear_buffer_value != NULL);

    float inverse_display_gamma = 1.0f / (display_gamma * gamma_adjustment[brightness]);
    real_rgb_color adjusted_black_level;
    adjusted_black_level.red = black_level.red + black_level_adjustment[brightness];
    adjusted_black_level.green = black_level.green + black_level_adjustment[brightness];
    adjusted_black_level.blue = black_level.blue + black_level_adjustment[brightness];

    real_rgb_color color_scale;
    color_scale.red = white_level.red - adjusted_black_level.red;
    color_scale.green = white_level.green - adjusted_black_level.green;
    color_scale.blue = white_level.blue - adjusted_black_level.blue;

    real_rgb_color linear_rgb;
    real_rgb_color gamma_color;
    for (long index = 0; index < 256; ++index)
    {
        float linear_buffer_value = get_linear_buffer_value(index, 255, buffer_gamma);
        real_rgb_color_scale(&color_scale, linear_buffer_value, &linear_rgb);
        real_rgb_colors_add(&linear_rgb, &adjusted_black_level, &linear_rgb);

        gamma_color.red = pow(PIN(linear_rgb.red, 0.0f, 1.0f), inverse_display_gamma);
        gamma_color.green = pow(PIN(linear_rgb.green, 0.0f, 1.0f), inverse_display_gamma);
        gamma_color.blue = pow(PIN(linear_rgb.blue, 0.0f, 1.0f), inverse_display_gamma);

        ramp.red[index] = (unsigned short)PIN((long)(gamma_color.red * 65535.0f), 0, 65535);
        ramp.green[index] = (unsigned short)PIN((long)(gamma_color.green * 65535.0f), 0, 65535);
        ramp.blue[index] = (unsigned short)PIN((long)(gamma_color.blue * 65535.0f), 0, 65535);
    }
}

float get_linear_buffer_value_from_true_sRGB(long value, long maximum, float gamma)
{
    return pow((float)value / (float)maximum, gamma);
}

float get_linear_buffer_value_from_piecewise_linear_sRGB(long value, long maximum, float gamma)
{
    float input = (float)value / (float)maximum;
    float darkest = (input - 0.0f) * 0.249266863f;
    float dark = (input - 0.124509797f) * 0.498533726f;
    float light = (input - 0.249509797f) * 0.997067451f;
    float high = (input - 0.500245094f) * 1.9941349f;
    return MAX(MAX(darkest, dark), MAX(light, high));
}

float get_linear_buffer_value_from_7e3(long value, long maximum, float gamma)
{
    long mantissa = value & 127;
    long exponent = (value >> 7) & 7;
    return ldexp(MIN(exponent, 1) + mantissa / 128.0f, MAX(exponent, 1) - 8);
}

void c_rasterizer_LUT_control::compute_LUT(_D3DPWLGAMMA & ramp)
{
    float (*get_linear_buffer_value)(long, long, float) = NULL;
    switch (buffer_format)
    {
    case _buffer_format_true_sRGB:
        get_linear_buffer_value = get_linear_buffer_value_from_true_sRGB;
        break;
    case _buffer_format_piecewise_linear_sRGB:
        get_linear_buffer_value = get_linear_buffer_value_from_piecewise_linear_sRGB;
        break;
    case _buffer_format_7e3:
        get_linear_buffer_value = get_linear_buffer_value_from_7e3;
        break;
    }
    assert_tag_debug_untracked_jul_11_2011(138, get_linear_buffer_value != NULL);

    float inverse_display_gamma = 1.0f / (display_gamma * gamma_adjustment[brightness]);
    real_rgb_color adjusted_black_level;
    adjusted_black_level.red = black_level.red + black_level_adjustment[brightness];
    adjusted_black_level.green = black_level.green + black_level_adjustment[brightness];
    adjusted_black_level.blue = black_level.blue + black_level_adjustment[brightness];

    real_rgb_color color_scale;
    color_scale.red = white_level.red - adjusted_black_level.red;
    color_scale.green = white_level.green - adjusted_black_level.green;
    color_scale.blue = white_level.blue - adjusted_black_level.blue;

    ramp.red[0].Base = ramp.green[0].Base = ramp.blue[0].Base = 0;
    real_rgb_color linear_rgb;
    real_rgb_color gamma_color;
    for (long index = 0; index < 128; ++index)
    {
        float linear_buffer_value = get_linear_buffer_value(index * 8, 1023, buffer_gamma);
        real_rgb_color_scale(&color_scale, linear_buffer_value, &linear_rgb);
        real_rgb_colors_add(&linear_rgb, &adjusted_black_level, &linear_rgb);

        gamma_color.red = pow(PIN(linear_rgb.red, 0.0f, 1.0f), inverse_display_gamma);
        gamma_color.green = pow(PIN(linear_rgb.green, 0.0f, 1.0f), inverse_display_gamma);
        gamma_color.blue = pow(PIN(linear_rgb.blue, 0.0f, 1.0f), inverse_display_gamma);

        ramp.red[index].Base = (unsigned short)PIN((long)(gamma_color.red * 65535.0f), 0, 65535);
        ramp.green[index].Base = (unsigned short)PIN((long)(gamma_color.green * 65535.0f), 0, 65535);
        ramp.blue[index].Base = (unsigned short)PIN((long)(gamma_color.blue * 65535.0f), 0, 65535);

        if (index > 0)
        {
            ramp.red[index - 1].Delta = (unsigned short)(ramp.red[index].Base - ramp.red[index - 1].Base);
            ramp.green[index - 1].Delta = (unsigned short)(ramp.green[index].Base - ramp.green[index - 1].Base);
            ramp.blue[index - 1].Delta = (unsigned short)(ramp.blue[index].Base - ramp.blue[index - 1].Base);
        }
    }

    // The final segment uses the red base for all three channels.
    ramp.red[127].Delta = (unsigned short)(65535 - ramp.red[127].Base);
    ramp.green[127].Delta = (unsigned short)(65535 - ramp.red[127].Base);
    ramp.blue[127].Delta = (unsigned short)(65535 - ramp.red[127].Base);
}

