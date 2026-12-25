#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_environment_definitions.cpp"

/* ---------- headers */

#include "omaha\sound\sound_environment_definitions.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\sound\sound_dsp_settings_definitions.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_struct_fixup.h"

/* ---------- constants */

#define SLIDER_FIELD_TAG 'sled'
#define DECIBEL_FIELD_TAG '+dB+'

/* ---------- definitions */

#define SLIDER_FIELD(name, slider) \
    { _field_custom, name, &slider, (void const *)SLIDER_FIELD_TAG }, \
    { _field_real, name, &slider, (void const *)SLIDER_FIELD_TAG }

#define DECIBEL_SLIDER_FIELD(name, slider) \
    { _field_custom, name, &slider, (void const *)SLIDER_FIELD_TAG }, \
    { _field_real, name, &slider, (void const *)DECIBEL_FIELD_TAG }

#define FORCED_LOWPASS_EXPLANATION \
    "This will override obstruction and occlusion if you set the cutoff frequency to a non-zero value. Use the individual classes' \"forced lowpass wet mix\" value to alter the mix."

/* ---------- prototypes */

/* ---------- globals */

extern s_tag_group sound_environment_v1_group;
extern s_tag_group sound_environment_group;
extern c_tag_group_vtable<c_sound_environment_vtable> sound_environment_vtable;
extern c_tag_struct_vtable<c_sound_environment_vtable> sound_environment_block_struct_struct_vtable;

s_tag_reference_definition global_sound_environment_reference = { 0, SOUND_ENVIRONMENT_TAG, NULL };

static s_tag_field_slider_definition room_intensity_slider = { -100.0f, 0.0f, 0.01f };
static s_tag_field_slider_definition room_intensity_hf_slider = { -100.0f, 0.0f, 0.01f };
static s_tag_field_slider_definition room_rolloff_slider = { 0.0f, 10.0f, 0.1f };
static s_tag_field_slider_definition decay_time_slider = { 0.1f, 20.0f, 0.001f };
static s_tag_field_slider_definition decay_hf_ratio_slider = { 0.1f, 2.0f, 0.001f };
static s_tag_field_slider_definition reflections_intensity_slider = { -100.0f, 10.0f, 0.01f };
static s_tag_field_slider_definition reflections_delay_slider = { 0.0f, 0.3f, 0.001f };
static s_tag_field_slider_definition reverb_intensity_slider = { -100.0f, 20.0f, 0.01f };
static s_tag_field_slider_definition reverb_delay_slider = { 0.0f, 0.1f, 0.001f };
static s_tag_field_slider_definition diffusion_slider = { 0.0f, 10.0f, 0.01f };
static s_tag_field_slider_definition density_slider = { 0.0f, 1.0f, 0.01f };
static s_tag_field_slider_definition hf_reference_slider = { 20.0f, 20000.0f, 1.0f };
static s_tag_field_slider_definition cutoff_frequency_slider = { 0.0f, 20000.0f, 1.0f };
static s_tag_field_slider_definition output_gain_slider = { -64.0f, 12.0f, 0.01f };

static s_tag_field sound_environment_definition_fields_v1[] =
{
    { _field_explanation, "Reverb Settings", "", NULL },
    DECIBEL_SLIDER_FIELD("room intensity:dB#intensity of the room effect", room_intensity_slider),
    DECIBEL_SLIDER_FIELD("room intensity hf:dB#intensity of the room effect above the reference high frequency", room_intensity_hf_slider),
    SLIDER_FIELD("room rolloff (0 to 10)#how quickly the room effect rolls off, from 0.0 to 10.0", room_rolloff_slider),
    SLIDER_FIELD("decay time (.1 to 20):seconds", decay_time_slider),
    SLIDER_FIELD("decay hf ratio (.1 to 2)", decay_hf_ratio_slider),
    DECIBEL_SLIDER_FIELD("reflections intensity:dB[-100,10]", reflections_intensity_slider),
    SLIDER_FIELD("reflections delay (0 to .3):seconds", reflections_delay_slider),
    DECIBEL_SLIDER_FIELD("reverb intensity:dB[-100,20]", reverb_intensity_slider),
    SLIDER_FIELD("reverb delay (0 to .1):seconds", reverb_delay_slider),
    SLIDER_FIELD("diffusion", diffusion_slider),
    SLIDER_FIELD("density", density_slider),
    SLIDER_FIELD("hf reference(20 to 20,000):Hz#for hf values, what frequency defines hf, from 20 to 20,000", hf_reference_slider),
    { _field_explanation, "Forced Lowpass", FORCED_LOWPASS_EXPLANATION, NULL },
    SLIDER_FIELD("cutoff frequency:Hz", cutoff_frequency_slider),
    SLIDER_FIELD("output gain:dB", output_gain_slider),
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition sound_environment_definition_field_v1_set[] =
{
    declare_legacy_field_set(sound_environment_definition_fields_v1, "sound_environment_definition_fields_v1", sizeof(sound_environment), 0, -1, convert_old_sound_environment),
    declare_legacy_field_set(sound_environment_definition_fields_v1, "sound_environment_definition_fields_v1", sizeof(sound_environment), 0, -1, NULL),
};

s_tag_group_legacy_vtable legacy_sound_environment_v1_vtable = { NULL, NULL, NULL, NULL };
s_tag_group_stream_definition legacy_sound_environment_v1_stream_definition = { NULL, NULL };
s_tag_group_sync_definition legacy_sound_environment_v1_xsync_declaration = { 0, 0, NULL };
c_legacy_tag_group_vtable_shim legacy_sound_environment_v1_vtable_shim(
    &legacy_sound_environment_v1_vtable,
    &legacy_sound_environment_v1_stream_definition,
    &legacy_sound_environment_v1_xsync_declaration);

static s_tag_struct_legacy_vtable sound_environment_v1_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition sound_environment_v1_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim sound_environment_v1_block_struct_definition_vtable_shim(
    &sound_environment_v1_block_struct_definition_legacy_vtable,
    &sound_environment_v1_block_struct_definition_manual_fixup);

static s_tag_struct_definition sound_environment_v1_block_struct_definition =
{
    "sound_environment_v1",
    "sound_environment_v1_group",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    88,
    { 0x4cd177fc, 0x8f1042d4, 0xbed5960a, 0x5bfbbabb },
    sound_environment_definition_field_v1_set[NUMBEROF(sound_environment_definition_field_v1_set) - 1].fields,
    sound_environment_definition_field_v1_set[NUMBEROF(sound_environment_definition_field_v1_set) - 1].struct_size,
    sound_environment_definition_field_v1_set[NUMBEROF(sound_environment_definition_field_v1_set) - 1].size_string,
    sound_environment_definition_field_v1_set[NUMBEROF(sound_environment_definition_field_v1_set) - 1].alignment_bits,
    0xffffffff,
    -1,
    NULL,
    NUMBEROF(sound_environment_definition_field_v1_set) - 1,
    sound_environment_definition_field_v1_set,
    NUMBEROF(sound_environment_definition_field_v1_set),
    NUMBEROF(sound_environment_definition_field_v1_set) > 1 ? &sound_environment_definition_field_v1_set[NUMBEROF(sound_environment_definition_field_v1_set) - 2] : NULL,
    false,
    &sound_environment_v1_block_struct_definition_vtable_shim,
};

static s_tag_block_definition sound_environment_v1_block =
{
    "sound_environment_v1",
    "sound_environment_v1_block",
    1,
    "1",
    &sound_environment_v1_block_struct_definition,
};

s_tag_group sound_environment_v1_group =
{
    "sound_environment_v1",
    2,
    SOUND_ENVIRONMENT_TAG,
    0xffffffff,
    1,
    false,
    &legacy_sound_environment_v1_vtable_shim,
    &sound_environment_v1_block,
};

static s_tag_field sound_environment_block_fields[] =
{
    { _field_explanation, "Reverb Settings", "", NULL },
    { _field_struct, "reverb settings", &global_sound_reverb_block, NULL },
    { _field_explanation, "Forced Lowpass", FORCED_LOWPASS_EXPLANATION, NULL },
    { _field_struct, "lowpass settings", &global_sound_lowpass_block, NULL },
    { _field_terminator, NULL, NULL, NULL },
};

static s_tag_struct_definition sound_environment_block_struct =
{
    "sound_environment_block_struct",
    "sound_environment_block_struct",
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    124,
    { 0x9ab4b8f2, 0x64524bec, 0x9d4f14ba, 0x2a6d23a4 },
    sound_environment_block_fields,
    sizeof(sound_environment),
    "sizeof(sound_environment)",
    0,
    0xffffffff,
    -1,
    NULL,
    0,
    NULL,
    0,
    NULL,
    false,
    &sound_environment_block_struct_struct_vtable,
};

static s_tag_block_definition sound_environment_block =
{
    "sound_environment_block",
    "sound_environment_block",
    1,
    "1",
    &sound_environment_block_struct,
};

s_tag_group sound_environment_group =
{
    "sound_environment",
    2,
    SOUND_ENVIRONMENT_TAG,
    0xffffffff,
    1,
    false,
    &sound_environment_vtable,
    &sound_environment_block,
};

c_tag_group_vtable<c_sound_environment_vtable> sound_environment_vtable;
c_tag_struct_vtable<c_sound_environment_vtable> sound_environment_block_struct_struct_vtable;

/* ---------- public code */

bool convert_old_sound_environment(
    unsigned long group_tag,
    s_tag_field const * old_field,
    long old_count,
    long old_element_size,
    void * old_element,
    s_tag_field const * new_field,
    long new_count,
    long new_element_size,
    void * new_element)
{
    bool success = convert_legacy_sound_real_field_tag(
        group_tag,
        old_field,
        old_count,
        old_element_size,
        old_element,
        new_field,
        new_count,
        new_element_size,
        new_element);

    if (success)
    {
        sound_environment * environment = static_cast<sound_environment *>(new_element);

        environment->reflections_intensity_db += convert_real_to_decibels_direct(10.0f);
        environment->reverb_intensity_db += convert_real_to_decibels_direct(20.0f);
    }

    return success;
}

s_tag_struct_definition * c_sound_environment_vtable::get_fixup_source_definition_proc(void)
{
    return sound_environment_v1_block.struct_definition;
}

bool c_sound_environment_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source_struct,
    s_tag_struct_definition const * source_struct_definition,
    c_basic_buffer<void> & dest_struct,
    s_tag_struct_definition const * dest_struct_definition,
    c_tag_allocator * allocator,
    bool source_from_disk)
{
    sound_environment * source = source_struct.checked_cast();
    sound_environment * destination = dest_struct.checked_cast();

    *destination = *source;

    return true;
}

/* ---------- private code */
