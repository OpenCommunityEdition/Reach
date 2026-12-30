#pragma once
#ifndef __RENDER_RAIN_SHEETS_H__
#define __RENDER_RAIN_SHEETS_H__

/* ---------- headers */

#include <xtl.h>
#include <xnamath.h>
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

struct s_rain_parameters;

struct s_rain_sheet_vertex
{
    vector4d position;
};

struct s_rain_sheet_parameters
{
    unsigned char m_pad_00[0x04];
    real weight;
    unsigned char m_pad_08[0x30];
    vector3d wind_velocity;
    unsigned char m_pad_44[0x70];
    real sheet_scroll_speed;
    unsigned char m_pad_B8[0x0C];
    long texture_tag_index;
    real scroll_multiplier;
    real sheet_width;
    real sheet_spacing;
    real sheet_opacity;
    real sheet_tiling;
    real layer_scale;
    real wind_tilt;
};

struct s_rain_sheet_instance
{
    union
    {
        struct
        {
    unsigned char m_pad_00[0x36];
    unsigned short flags;
    unsigned short mesh_index;
    unsigned char m_pad_3A[0xA0 - 0x3A];
        };
        struct
        {
            unsigned char m_reserved_00[0x64];
            real_point3d center;
            float radius;
        };
    };
};

class c_rain_sheets
{
public:
    c_rain_sheets(void);
    static void frame_advance_all(float elapsed_time);
    void render_rain_sheets(
        real_point3d const * camera_position,
        vector3d const * wind_direction,
        vector3d const * camera_up,
        short_rectangle2d const * viewport_bounds,
        short_rectangle2d const * screen_bounds,
        real_matrix4x3 const * world_to_view,
        float elapsed_time,
        float const (*const projection_matrix)[4]);

private:
    static void set_rasterizer_state(long rain_sheet_texture_tag_index);
    void handle_sideway_movement(
        real_point3d const * camera_position,
        vector3d const * wind_direction,
        s_rain_parameters const * parameters,
        vector4d * out_sideway_offsets);
    void render_vertical_rain_sheets(void);

    float m_scroll_offset;
    float m_sideway_offset;
    long m_last_wind_negative;
    long m_wrap_count;
};

/* ---------- prototypes */

extern void render_debug_rain_fog(bool enabled);
extern vector4d * XMMATRIX_to_real_vector4d(XMVECTOR source, vector4d * destination);
extern vector4d * XMVECTOR_to_real_vector4d(XMVECTOR source, vector4d * destination);
extern void update_vertex_buffer(s_rain_sheet_vertex * vertices, float depth);
extern void preprocess_data(real_matrix4x3 const * world_to_view, float const (*const projection_matrix)[4], XMMATRIX * out_view_matrix, XMMATRIX * out_projection_matrix);

/* ---------- globals */

/* ---------- public code */

#endif // __RENDER_RAIN_SHEETS_H__

