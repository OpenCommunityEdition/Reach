/* ---------- headers */

#include "omaha\scenario\wind_definitions.h"

#include "omaha\cseries\cseries.h"
#include "omaha\main\main_screenshot.h"
#include "omaha\scenario\wind.h"
#include "omaha\tag_files\tag_group_definitions.h"

#include <math.h>

/* ---------- constants */

enum
{
    k_wind_time_scale = 1 << 16,
    k_gust_offset_scale = 1 << 20,
};

/* ---------- globals */

static s_tag_struct_legacy_vtable wind_scalar_function_struct_legacy_vtable;
static s_tag_struct_manual_fixup_definition wind_scalar_function_struct_manual_fixup;
static s_tag_struct_legacy_vtable wind_block_struct_definition_legacy_vtable =
{
    NULL, s_wind_definition::postprocess, s_wind_definition::initialize_on_new, NULL, NULL, NULL, NULL
};
static s_tag_struct_manual_fixup_definition wind_block_struct_definition_manual_fixup;
s_tag_group_legacy_vtable legacy_wind_vtable;
s_tag_group_stream_definition legacy_wind_stream_definition;
s_tag_group_sync_definition legacy_wind_xsync_declaration;

static c_legacy_tag_struct_vtable_shim wind_scalar_function_struct_vtable_shim(
    &wind_scalar_function_struct_legacy_vtable, &wind_scalar_function_struct_manual_fixup);
static c_legacy_tag_struct_vtable_shim wind_block_struct_definition_vtable_shim(
    &wind_block_struct_definition_legacy_vtable, &wind_block_struct_definition_manual_fixup);
c_legacy_tag_group_vtable_shim legacy_wind_vtable_shim(
    &legacy_wind_vtable, &legacy_wind_stream_definition, &legacy_wind_xsync_declaration);

/* ---------- public code */

bool s_wind_definition::postprocess(long tag_index, void * data, bool for_editor)
{
    s_wind_definition * definition = static_cast<s_wind_definition *>(data);
    definition->gust_size = __min(__max(definition->gust_size, k_valid_real_epsilon), 1000.0f);
    return true;
}

bool s_wind_definition::initialize_on_new(void * data)
{
    s_wind_definition * definition = static_cast<s_wind_definition *>(data);
    long default_wind_index = tag_load(WIND_DEFINITION_TAG, "globals\\default_wind", 15);
    if (default_wind_index != NONE)
    {
        s_wind_definition const * default_wind = get(default_wind_index);
        definition->direction.clone(default_wind->direction);
        definition->speed.clone(default_wind->speed);
        definition->bend.clone(default_wind->bend);
        definition->oscillation.clone(default_wind->oscillation);
        definition->frequency.clone(default_wind->frequency);
        definition->gust_size = default_wind->gust_size;
        tag_reference_copy(&default_wind->wind_bitmap, &definition->wind_bitmap);
        tag_unload(default_wind_index);
    }
    return true;
}

void s_wind_definition::update(s_wind_values * values) const
{
    float time_delta = screenshot_get_frame_update_time_delta();
    time_delta = real_min(time_delta, 1024.0f);
    values->fractional_seconds += float(k_wind_time_scale) * time_delta;
    if (values->fractional_seconds > k_wind_time_scale)
    {
        long whole_seconds = values->fractional_seconds / k_wind_time_scale;
        values->fractional_seconds %= k_wind_time_scale;
        values->seconds += whole_seconds;
    }

    float elapsed_time = float(values->seconds) + float(values->fractional_seconds) / k_wind_time_scale;
    float value = direction.evaluate_scalar(elapsed_time, 0.5f);
    float angle = k_pi * value / 180.0f;
    float speed = this->speed.evaluate_scalar(elapsed_time, 0.5f) / 6.818182f;
    vector2d vector;
    vector.i = sin(angle);
    vector.j = cos(angle);

    float input = speed / 200.0f;
    float gain = bend.evaluate_scalar(input, 0.5f);
    float weight = oscillation.evaluate_scalar(input, 0.5f);
    float wind_frequency = frequency.evaluate_scalar(input, 0.5f);

    values->gust_offset_u += k_gust_offset_scale - vector.i * wind_frequency * time_delta * k_gust_offset_scale;
    values->gust_offset_v += k_gust_offset_scale - vector.j * wind_frequency * time_delta * k_gust_offset_scale;
    values->gust_offset_u &= k_gust_offset_scale - 1;
    values->gust_offset_v &= k_gust_offset_scale - 1;

    values->wind_constants[0].i = float(values->gust_offset_u) / k_gust_offset_scale;
    values->wind_constants[0].j = float(values->gust_offset_v) / k_gust_offset_scale;
    values->wind_constants[0].k = 1.0f / gust_size;
    values->wind_constants[0].l = 0.0f;
    values->wind_constants[1].i = vector.i * gain;
    values->wind_constants[1].j = vector.j * gain;
    values->wind_constants[1].k = weight;
    values->wind_constants[1].l = elapsed_time;
}
