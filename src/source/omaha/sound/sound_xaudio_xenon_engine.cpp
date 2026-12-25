#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_xaudio_xenon_engine.cpp"

/* ---------- headers */

#include "omaha\sound\sound_xaudio_xenon_engine.h"
#include "omaha\sound\game_sound.h"
#include "omaha\math\color_math.h"
#include "omaha\math\integer_math.h"
#include "omaha\rasterizer\rasterizer_primitives.h"
#include "omaha\render\render_debug.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include <algorithm>

/* ---------- constants */

#define MAKE_METER_PIXEL32(red, green, blue) \
    (0xFF000000 | ((long)PIN(red, 0.0f, 255.0f) << 16) | ((long)PIN(green, 0.0f, 255.0f) << 8) | (long)(blue))

/* ---------- globals */

static XAUDIOFXTABLEENTRY const k_xaudio_effects[k_xaudio_effect_count] =
{
    { 0, XAudioQuerySourceEffectSize, XAudioCreateSourceEffect },
    { 1, XAudioQueryRouterEffectSize, XAudioCreateRouterEffect },
    { 2, XAudioQueryNativeRenderEffectSize, XAudioCreateNativeRenderEffect },
    { 3, XAudioQueryReverbEffectSize, XAudioCreateReverbEffect },
    { k_peak_meter_effect_id, QuerySizePeakMeterEffect, CreatePeakMeterEffect },
};

static PEAKMETEREFFECTINIT const k_peak_meter_effect_init =
{
    { k_peak_meter_effect_id, NULL },
    k_peak_meter_channel_count,
    k_peak_meter_stored_frame_count,
};

static XAUDIOFXINIT const * g_mastering_voice_effects[] =
{
    &k_peak_meter_effect_init.EffectInit,
};

static XAUDIOVOICEFXCHAIN const k_mastering_voice_effect_chain =
{
    NUMBEROF(g_mastering_voice_effects),
    g_mastering_voice_effects,
};

/* ---------- public code */

bool sound_xaudio_engine_initialize(void)
{
    XAUDIOFXTABLE effects = {};
    effects.EffectCount = k_xaudio_effect_count;
    effects.pEffects = k_xaudio_effects;

    XAUDIOMASTERINGVOICEINIT master_voice = {};
    master_voice.pEffectChain = &k_mastering_voice_effect_chain;

    XAUDIOENGINEINIT engine_init = {};
    engine_init.pEffectTable = &effects;
    engine_init.pMasteringVoiceInit = &master_voice;
    engine_init.ThreadUsage = 4;
    engine_init.SpeakerConfig = 5;
    engine_init.MaxVoiceCount = k_xaudio_maximum_voice_count;

    HRESULT hr = XAudioInitialize(&engine_init);
    assert_tag_debug_untracked_jul_11_2011(77, hr==S_OK);

    if (hr == S_OK)
    {
        XAudioSetDebugFlags(63);
        XAudioSetDebugPrintLevel(1);
    }

    return hr == S_OK;
}

bool sound_xaudio_engine_get_peak_meter(s_peak_meter_state * out_peak_meter_state)
{
    assert_tag_debug_untracked_jul_11_2011(100, out_peak_meter_state);

    bool success = false;
    IXAudioVoice * mastering_voice;
    HRESULT hr = XAudioGetMasteringVoice(&mastering_voice);

    if (hr == S_OK)
    {
        PEAKMETEREFFECTDATA peak_meter_data;
        XAUDIOFXPARAM effect_param = {};
        effect_param.Data.BufferSize = sizeof(peak_meter_data);
        effect_param.Data.pBuffer = &peak_meter_data;
        hr = mastering_voice->GetEffectParam(0, 0, XAUDIOFXPARAMTYPE_DATA, &effect_param);

        if (hr == S_OK && peak_meter_data.bActive)
        {
            for (long channel_index = 0; channel_index < k_speaker_count; channel_index++)
            {
                unsigned long frames_since_clip = peak_meter_data.dwCurrentFrame - peak_meter_data.dwLastClippedFrame[channel_index];
                out_peak_meter_state->seconds_since_clip[channel_index] = (float)frames_since_clip * (256.0f / 48000.0f);
            }

            std::copy(peak_meter_data.fAverage, peak_meter_data.fAverage + k_speaker_count, out_peak_meter_state->average.begin());
            std::copy(peak_meter_data.fPeak, peak_meter_data.fPeak + k_speaker_count, out_peak_meter_state->peak.begin());
            std::copy(peak_meter_data.fRms, peak_meter_data.fRms + k_speaker_count, out_peak_meter_state->rms.begin());

            success = true;
        }
    }

    return success;
}

void sound_xaudio_engine_render_debug(void)
{
    s_peak_meter_state state;

    if (sound_xaudio_engine_get_peak_meter(&state))
    {
        short_rectangle2d title_safe_bounds;
        c_rasterizer::get_fullscreen_render_title_safe_pixel_bounds(&title_safe_bounds);

        long const x_offsets[k_speaker_count] =
        {
            0,
            title_safe_bounds.x1 - title_safe_bounds.x0 - k_meter_spacing,
            (title_safe_bounds.x1 - title_safe_bounds.x0) / 2 - k_meter_center_offset - k_clip_light_height,
            (title_safe_bounds.x1 - title_safe_bounds.x0) / 2 + k_meter_width - k_clip_light_height,
            0,
            title_safe_bounds.x1 - title_safe_bounds.x0 - k_meter_spacing,
        };
        long const y_offsets[k_speaker_count] =
        {
            0,
            0,
            (title_safe_bounds.y1 - title_safe_bounds.y0 - k_meter_height) / 2,
            (title_safe_bounds.y1 - title_safe_bounds.y0 - k_meter_height) / 2,
            title_safe_bounds.y1 - title_safe_bounds.y0 - k_meter_height,
            title_safe_bounds.y1 - title_safe_bounds.y0 - k_meter_height,
        };
        long const value_offsets[] =
        {
            offsetof(s_peak_meter_state, peak),
            offsetof(s_peak_meter_state, rms),
        };
        bool const show_meter[] =
        {
            debug_speaker_output_peak,
            debug_speaker_output_rms,
        };

        for (long meter_index = 0; meter_index < NUMBEROF(show_meter); meter_index++)
        {
            if (show_meter[meter_index])
            {
                for (long channel_index = 0; channel_index < k_speaker_count; channel_index++)
                {
                    float decibels = -64.0f;
                    float value = (*reinterpret_cast<s_static_array<float, k_speaker_count> const *>(reinterpret_cast<char const *>(&state) + value_offsets[meter_index]))[channel_index];

                    if (value > 0.0f)
                    {
                        decibels = PIN(XAudioVolumeToDecibels(value), -64.0f, 0.0f);
                    }

                    float amplitude = value;
                    long bar_height = (long)MIN(k_meter_height / 2.0f, amplitude * k_meter_height);

                    real_point2d quad_points[4] =
                    {
                        { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height) },
                        { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing + k_meter_width), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height) },
                        { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing + k_meter_width), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height - bar_height) },
                        { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height - bar_height) },
                    };
                    unsigned long quad_colors[4] =
                    {
                        0xFF00FF00,
                        0xFF00FF00,
                        MAKE_METER_PIXEL32(MIN(amplitude / 0.5f, 1.0f) * 255.0f, 255.0f, 0),
                        MAKE_METER_PIXEL32(MIN(amplitude / 0.5f, 1.0f) * 255.0f, 255.0f, 0),
                    };
                    render_debug_screenspace_quad(false, quad_points, quad_colors);

                    if (amplitude > 0.5f)
                    {
                        long hot_height = (long)(amplitude * k_meter_height);
                        real_point2d quad_points[4] =
                        {
                            { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height / 2) },
                            { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing + k_meter_width), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height / 2) },
                            { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing + k_meter_width), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height - hot_height) },
                            { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing), (float)(title_safe_bounds.y0 + y_offsets[channel_index] + k_meter_height - hot_height) },
                        };
                        unsigned long quad_colors[4] =
                        {
                            0xFFFFFF00,
                            0xFFFFFF00,
                            MAKE_METER_PIXEL32(amplitude * 255.0f, 1.0f - amplitude * 255.0f, 0),
                            MAKE_METER_PIXEL32(amplitude * 255.0f, 1.0f - amplitude * 255.0f, 0),
                        };
                        render_debug_screenspace_quad(false, quad_points, quad_colors);
                    }

                    {
                        bool show_clip = true;
                        float time_since_clip = state.seconds_since_clip[channel_index];
                        argb_color color = *global_real_argb_red;

                        if (time_since_clip <= 10.0f)
                        {
                            // recently clipped: leave the light at full brightness
                        }
                        else
                        {
                            color.red = PIN(1.0f - (time_since_clip - 10.0f) / 4.0f, 0.0f, 1.0f);
                        }

                        if (show_clip)
                        {
                            real_point2d quad_points[4] =
                            {
                                { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing), (float)(title_safe_bounds.y0 + y_offsets[channel_index]) },
                                { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing + k_meter_width), (float)(title_safe_bounds.y0 + y_offsets[channel_index]) },
                                { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing + k_meter_width), (float)(title_safe_bounds.y0 + y_offsets[channel_index] - k_clip_light_height) },
                                { (float)(title_safe_bounds.x0 + x_offsets[channel_index] + meter_index * k_meter_spacing), (float)(title_safe_bounds.y0 + y_offsets[channel_index] - k_clip_light_height) },
                            };
                            unsigned long quad_colors[4] =
                            {
                                real_argb_color_to_pixel32(&color),
                                real_argb_color_to_pixel32(&color),
                                real_argb_color_to_pixel32(&color),
                                real_argb_color_to_pixel32(&color),
                            };
                            render_debug_screenspace_quad(false, quad_points, quad_colors);
                        }
                    }
                }
            }
        }
    }
}

/* ---------- private code */
