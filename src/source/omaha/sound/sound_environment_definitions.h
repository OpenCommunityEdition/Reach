#pragma once
#ifndef __SOUND_ENVIRONMENT_DEFINITIONS_H__
#define __SOUND_ENVIRONMENT_DEFINITIONS_H__

/* ---------- headers */

#include "omaha\sound\game_sound_definitions.h"
#include "omaha\sound\sound_dsp_settings_definitions.h"

/* ---------- constants */

enum
{
    SOUND_ENVIRONMENT_TAG = 'snde',
};

/* ---------- definitions */

struct s_tag_field;
struct s_tag_struct_definition;
class c_tag_allocator;
template<typename t_type> class c_basic_buffer;

struct sound_environment
{
    real_decibel room_intensity_db;
    real_decibel room_intensity_hf_db;
    float room_rolloff_factor;
    float decay_time;
    float decay_hf_ratio;
    real_decibel reflections_intensity_db;
    float reflections_delay;
    real_decibel reverb_intensity_db;
    float reverb_delay;
    float diffusion;
    float density;
    float hf_reference;
    s_sound_lowpass_settings lowpass_settings;
};

class c_sound_environment_vtable
{
public:
    static s_tag_struct_definition * get_fixup_source_definition_proc(void);
    static bool fixup_old_struct_proc(
        c_basic_buffer<void> & source_struct,
        s_tag_struct_definition const * source_struct_definition,
        c_basic_buffer<void> & dest_struct,
        s_tag_struct_definition const * dest_struct_definition,
        c_tag_allocator * allocator,
        bool source_from_disk);
};

/* ---------- prototypes */

extern bool convert_old_sound_environment(
    unsigned long group_tag,
    s_tag_field const * old_field,
    long old_count,
    long old_element_size,
    void * old_element,
    s_tag_field const * new_field,
    long new_count,
    long new_element_size,
    void * new_element);

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_ENVIRONMENT_DEFINITIONS_H__

