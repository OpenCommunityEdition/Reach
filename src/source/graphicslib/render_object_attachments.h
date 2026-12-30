#pragma once
#ifndef __RENDER_OBJECT_ATTACHMENTS_H__
#define __RENDER_OBJECT_ATTACHMENTS_H__

/* ---------- headers */

#include "omaha\render\render_objects.h"
#include "omaha\models\render_models.h"
#include "omaha\math\color_math.h"

/* ---------- constants */

/* ---------- definitions */

enum e_lens_flare_attachment_types;
enum e_change_color_reference;

struct s_render_object_attachment
{
    char type;
    unsigned char unknown_01[3];
    long index;
};

class c_lights_view
{
public:
    static c_lights_view * get(void);
    void add_cheap_screenspace_light_to_draw_list(real_point3d position, float radius, rgb_color color, float falloff);
};

class c_light_volume_gpu
{
public:
    static void render_transparent_callback(void const * data, long object_index, short attachment_index, short flags);
};

/* ---------- prototypes */

extern short first_person_get_markers_by_string_id(e_output_user_index user_index, long marker_id, object_marker * markers, long maximum_marker_count);
extern void widgets_render_opaque(long object_index, long pass);
extern void widgets_render_unattached(long pass);
extern void widgets_object_submit_transparents(long object_index);
extern void widgets_render_debug(long object_index);
extern long main_render_get_player_window_count(void);
extern bool object_get_change_color(long object_index, e_change_color_reference reference, rgb_color * color);
extern long lens_flares_create(long tag_index, e_lens_flare_attachment_types type, long object_index, unsigned short id,
    real_point3d const * position, vector3d const * forward, rgb_color const * color, float age, float scale,
    float size, bool first_person, e_output_user_index user_index);

/* ---------- globals */

extern bool render_objects_enabled;

/* ---------- public code */

#endif // __RENDER_OBJECT_ATTACHMENTS_H__

