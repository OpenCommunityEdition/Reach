#pragma once
#ifndef __RENDER_CLOUD_H__
#define __RENDER_CLOUD_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void get_analytical_light_cloud_texture_parameter(float * scale, float * speed, float * direction);
extern void fill_analytical_light_cloud_constant(union vector4d * constant, float scale, float speed, float direction);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_CLOUD_H__

