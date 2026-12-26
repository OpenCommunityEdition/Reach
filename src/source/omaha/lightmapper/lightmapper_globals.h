#pragma once
#ifndef __LIGHTMAPPER_GLOBALS_H__
#define __LIGHTMAPPER_GLOBALS_H__

/* ---------- headers */

#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

struct s_lightmap_quality
{
    static bool postprocess_proc(long tag_index, void * element, bool for_editor);

    char name[32];
    unsigned long flags;
    long final_gather_pitch_sample;
    long final_gather_maximum_samples;
    float final_gather_deviance;
    long maximum_number_of_starting_photons;
    long multisample_count;
    long rays_per_solid_angle_for_area_lights;
    long rays_per_solid_angle_for_sky_lights;
    long rays_per_solid_angle_for_the_sun;
    long minimum_rays_for_the_sun;
    long maximum_rays_for_the_sun;
    float photon_scaler_for_extra_bsps;
};

struct s_lightmapper_globals
{
    s_lightmap_quality const * find_quality_setting(char const * name);

    float analytical_bounce_modifier;
    float non_analytical_bounce_modifier;
    s_tag_block quality_settings;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __LIGHTMAPPER_GLOBALS_H__

