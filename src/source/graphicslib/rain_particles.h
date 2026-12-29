#pragma once
#ifndef __RAIN_PARTICLES_H__
#define __RAIN_PARTICLES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_rain_parameters;
struct s_rain_occlusion_parameter;

/* ---------- prototypes */

extern void update_rain_particles(s_rain_parameters * parameters, s_rain_occlusion_parameter * occlusion, float dt);
extern void render_splash_ripples(s_rain_parameters * parameters, s_rain_occlusion_parameter * occlusion, float dt);
extern void render_rain_particles(s_rain_parameters * parameters, s_rain_occlusion_parameter * occlusion, float dt);

/* ---------- globals */

extern bool g_render_rain_particles;
extern bool g_render_splash_particles;
extern bool g_render_splash_ripples;

/* ---------- public code */

#endif // __RAIN_PARTICLES_H__

