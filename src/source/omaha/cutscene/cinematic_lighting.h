#pragma once
#ifndef __CINEMATIC_LIGHTING_H__
#define __CINEMATIC_LIGHTING_H__

/* ---------- headers */

#include "omaha\render\lighting_interface.h"

#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\render\lightmap_sample.h"

/* ---------- constants */

/* ---------- definitions */

struct s_cinematic_light_globals
{
    struct s_dynamic_light_state
    {
        long flags;
        long object_index;
        long light_index;
    };

    struct s_sh_light_state
    {
        long flags;
        long object_index;
        union
        {
            render_lighting render_state;
            struct
            {
        unsigned char pad_008[0x20 - 0x8];
        s_lightmap_sample lighting;
        unsigned char pad_0C0[0x100 - 0xC0];
            };
        };
        float direct_light_scale;
        float indirect_light_scale;
        float direct_specular_scale;
        float indirect_specular_scale;
        long lighting_index;
        real_matrix4x3 camera;

        void initialize(void);
    };

    long dynamic_light_count;
    s_static_array<s_dynamic_light_state, 16> dynamic_lights;
    long sh_light_count;
    s_static_array<s_sh_light_state, 64> sh_lights;

    long * dynamic_light_allocate(long object_index, long flags);
    void dynamic_lights_destroy_all(bool force);
    void dynamic_light_destroy(long state_index, bool force);
    void destroy_object_dynamic_lights(long object_index, bool force);
    long sh_light_get(long object_index, bool allocate);
    s_sh_light_state * get_sh_light_state(long state_index);
    void sh_lights_destroy_all(bool force);
    void sh_light_destroy(long state_index, bool force);
    void destroy_object_sh_lights(long object_index, bool force);
};

/* ---------- prototypes */

extern void cinematic_lighting_rebuild_all(void);
extern void cinematic_lights_initialize_for_shot(long shot_index);
extern void cinematic_lights_destroy_shot(void);
extern void cinematic_light_object(long object_index, long marker_name, long palette_index, short camera_index);
extern void cinematic_light_object_off(long object_index);
extern void cinematic_lighting_update_dynamic_light_direction(char const * name, long light_index, float yaw, float pitch, float distance);
extern void cinematic_lighting_update_vmf_light(char const * name, float yaw, float pitch, float intensity, float red, float green, float blue, float bandwidth);
extern void cinematic_lighting_update_analytical_light(char const * name, float yaw, float pitch, float intensity, float red, float green, float blue);
extern void cinematic_lighting_update_ambient_light(char const * name, float intensity, float red, float green, float blue);
extern void cinematic_lighting_update_scales(char const * name, float direct, float indirect, float direct_specular, float indirect_specular);
extern void cinematic_lights_destroy(void);

/* ---------- globals */

/* ---------- public code */

#endif // __CINEMATIC_LIGHTING_H__

