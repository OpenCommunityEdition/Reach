/* ---------- headers */

#include "omaha\rasterizer\rasterizer_vertex_definitions.h"
#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\math\real_math.h"
#include "omaha\math\real_value_compression.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\structures\instanced_geometry_definitions.h"

#include <string.h>

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\rasterizer\\rasterizer_vertex_definitions.cpp"

/* ---------- constants */

enum
{
    UNSIGNED_CHAR_MAX = 255,
    k_unsigned_char_max = UNSIGNED_CHAR_MAX,
};

#define RVD_ASSERT(line, expr) assert_tag_debug_untracked_jul_11_2011(line, expr)
#define RVD_UNREACHABLE(line) halt_tag_debug_untracked_jul_11_2011(line, "unreachable")
#define RVD_HALT(line) halt_tag_debug_untracked_jul_11_2011(line, "halt()")
#define RVD_MIN(a, b) ((a) < (b) ? (a) : (b))
#define RVD_MAX(a, b) ((a) > (b) ? (a) : (b))
#define RVD_PIN(x, lo, hi) RVD_MIN(RVD_MAX(x, lo), hi)
#define RVD_BYTE_SWAP_DEFINITION_AT(line, type, count, ...) \
    template<> long const c_byte_swap_traits<type>::g_bs_codes_internal[] = { _begin_bs_array, count, __VA_ARGS__, _end_bs_array }; \
    template<> byte_swap_definition c_byte_swap_traits<type>::g_bs_definition_internal = { #type, sizeof(type), c_byte_swap_traits<type>::g_bs_codes_internal, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, line, 'bysw', false }; \
    template<> byte_swap_definition * c_byte_swap_traits<type>::g_bs_definition = c_byte_swap_traits<type>::get_bs_definition()

/* ---------- definitions */

typedef short s_rasterizer_short_vector2d[2];
typedef short s_rasterizer_short_vector4d[4];
typedef unsigned char s_rasterizer_byte_vector4d[4];
typedef vector2d real_vector2d;
typedef vector3d real_vector3d;
typedef vector4d real_vector4d;

/* ---------- globals */

long const g_rasterizer_to_d3d_vertex_usage_mapping[NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES] =
{
    0,  // _rasterizer_vertex_attribute_position
    2,  // _rasterizer_vertex_attribute_node_indices
    1,  // _rasterizer_vertex_attribute_node_weights
    5,  // _rasterizer_vertex_attribute_texcoord
    3,  // _rasterizer_vertex_attribute_normal
    7,  // _rasterizer_vertex_attribute_binormal
    6,  // _rasterizer_vertex_attribute_tangent
    5,  // _rasterizer_vertex_attribute_secondary_texcoord
    10, // _rasterizer_vertex_attribute_color
    10, // _rasterizer_vertex_attribute_vert_color
    0,  // _rasterizer_vertex_attribute_billboard_offset
    3,  // _rasterizer_vertex_attribute_billboard_axis
    2,  // _rasterizer_vertex_attribute_pca_cluster_id
    1,  // _rasterizer_vertex_attribute_pca_weights
};

RVD_BYTE_SWAP_DEFINITION_AT(1370, s_rasterizer_short_vector2d, 2, _2byte);
RVD_BYTE_SWAP_DEFINITION_AT(1377, s_rasterizer_short_vector4d, 4, _2byte);
RVD_BYTE_SWAP_DEFINITION_AT(1384, s_rasterizer_byte_vector4d, 4, _1byte);
RVD_BYTE_SWAP_DEFINITION_AT(1391, real_vector2d, 2, _4byte);
RVD_BYTE_SWAP_DEFINITION_AT(1398, real_vector3d, 3, _4byte);
RVD_BYTE_SWAP_DEFINITION_AT(1405, real_vector4d, 4, _4byte);

static byte_swap_definition const * const k_vertex_format_bs_definitions[k_number_of_rasterizer_vertex_formats] =
{
    &long_bs_definition,
    &c_byte_swap_traits<vector2d>::g_bs_definition_internal,
    &c_byte_swap_traits<vector3d>::g_bs_definition_internal,
    &c_byte_swap_traits<vector4d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_byte_vector4d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_byte_vector4d>::g_bs_definition_internal,
    &long_bs_definition,
    &c_byte_swap_traits<s_rasterizer_short_vector2d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_short_vector4d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_short_vector2d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_short_vector4d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_short_vector2d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_short_vector4d>::g_bs_definition_internal,
    &long_bs_definition,
    &long_bs_definition,
    &c_byte_swap_traits<s_rasterizer_short_vector2d>::g_bs_definition_internal,
    &c_byte_swap_traits<s_rasterizer_short_vector4d>::g_bs_definition_internal,
    &long_bs_definition,
    &long_bs_definition,
    &long_bs_definition,
};

static char const * const k_vertex_format_names[k_number_of_rasterizer_vertex_formats] =
{
    "real",
    "real_vector2d",
    "real_vector3d",
    "real_vector4d",
    "byte_vector4d",
    "byte_vector4d_normalized",
    "byte_argb_color",
    "short_vector2d",
    "short_vector4d",
    "short_vector2d_normalized",
    "short_vector4d_normalized",
    "word_vector2d_normalized",
    "word_vector4d_normalized",
    "10_11_11",
    "10_11_11_normalized",
    "real16_vector2d",
    "real16_vector4d",
    "2_10_10_10_normalized",
    "11_11_10",
    "10_10_10_2",
};

static rasterizer_vertex_declaration rasterizer_vertex_declaration_table[k_number_of_vertex_buffer_declarations] =
{
    { 0, { { -1, 0, 0, 0 } }, { { -1, 0, 0, 0 } } },
    { 1, { { 0, 3, 0, 0 }, { 3, 15, 5, 0 }, { 4, 14, 3, 0 }, { 6, 14, 6, 0 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 3, 1, 5, 0 }, { 4, 2, 3, 0 }, { 6, 2, 6, 0 }, { -1, 0, 0, 0 } } },
    { 2, { { 0, 12, 0, 0 }, { 3, 11, 5, 0 }, { 4, 14, 3, 0 }, { 6, 14, 6, 0 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 3, 1, 5, 0 }, { 4, 2, 3, 0 }, { 6, 2, 6, 0 }, { -1, 0, 0, 0 } } },
    { 3, { { 0, 12, 0, 0 }, { 3, 11, 5, 0 }, { 4, 14, 3, 0 }, { 6, 14, 6, 0 }, { 1, 4, 2, 0 }, { 2, 5, 1, 0 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 3, 1, 5, 0 }, { 4, 2, 3, 0 }, { 6, 2, 6, 0 }, { 1, 4, 2, 0 }, { 2, 5, 1, 0 }, { -1, 0, 0, 0 } } },
    { 4, { { 7, 11, 5, 1 }, { -1, 0, 0, 0 } }, { { 7, 1, 5, 1 }, { -1, 0, 0, 0 } } },
    { 5, { { 8, 6, 10, 0 }, { -1, 0, 0, 0 } }, { { 8, 6, 10, 0 }, { -1, 0, 0, 0 } } },
    { 6, { { 13, 4, 5, 3 }, { -1, 0, 0, 0 } }, { { 13, 4, 5, 3 }, { -1, 0, 0, 0 } } },
    { 7, { { 12, 0, 11, 0 }, { 13, 3, 5, 2 }, { -1, 0, 0, 0 } }, { { 12, 0, 11, 0 }, { 13, 3, 5, 2 }, { -1, 0, 0, 0 } } },
    { 8, { { -1, 0, 0, 0 } }, { { -1, 0, 0, 0 } } },
    { 9, { { 13, 5, 1, 1 }, { -1, 0, 0, 0 } }, { { 13, 5, 1, 1 }, { -1, 0, 0, 0 } } },
    { 10, { { 13, 5, 1, 1 }, { -1, 0, 0, 0 } }, { { 13, 5, 1, 1 }, { -1, 0, 0, 0 } } },
    { 11, { { 13, 17, 1, 1 }, { 13, 17, 1, 2 }, { 13, 17, 1, 3 }, { -1, 0, 0, 0 } }, { { 13, 17, 1, 1 }, { 13, 17, 1, 2 }, { 13, 17, 1, 3 }, { -1, 0, 0, 0 } } },
    { 12, { { 0, 1, 0, 0 }, { 3, 1, 5, 0 }, { 8, 6, 10, 0 }, { -1, 0, 0, 0 } }, { { 0, 1, 0, 0 }, { 3, 1, 5, 0 }, { 8, 6, 10, 0 }, { -1, 0, 0, 0 } } },
    { 13, { { 0, 2, 0, 0 }, { 8, 6, 10, 0 }, { -1, 0, 0, 0 } }, { { 0, 2, 0, 0 }, { 8, 6, 10, 0 }, { -1, 0, 0, 0 } } },
    { 14, { { 9, 2, 5, 2 }, { -1, 0, 0, 0 } }, { { 9, 2, 5, 2 }, { -1, 0, 0, 0 } } },
    { 15, { { 0, 2, 0, 0 }, { 3, 1, 5, 0 }, { 8, 6, 10, 0 }, { -1, 0, 0, 0 } }, { { 0, 2, 0, 0 }, { 3, 1, 5, 0 }, { 8, 6, 10, 0 }, { -1, 0, 0, 0 } } },
    { 0, { { 0 } }, { { 0 } } },
    { 0, { { 0 } }, { { 0 } } },
    { 0, { { 0 } }, { { 0 } } },
    { 0, { { 0 } }, { { 0 } } },
    { 20, { { 0, 14, 0, 1 }, { 0, 4, 10, 2 }, { 0, 4, 3, 1 }, { 8, 6, 10, 1 }, { -1, 0, 0, 0 } }, { { 0, 7, 0, 1 }, { -1, 0, 0, 0 } } },
    { 21, { { 0, 7, 0, 2 }, { -1, 0, 0, 0 } }, { { 0, 7, 0, 2 }, { -1, 0, 0, 0 } } },
    { 22, { { 0, 7, 0, 2 }, { -1, 0, 0, 0 } }, { { 0, 7, 0, 2 }, { -1, 0, 0, 0 } } },
    { 23, { { 0, 7, 0, 2 }, { -1, 0, 0, 0 } }, { { 0, 7, 0, 2 }, { -1, 0, 0, 0 } } },
    { 24, { { 0, 12, 0, 0 }, { 3, 11, 5, 0 }, { 4, 14, 3, 0 }, { -1, 0, 0, 0 } }, { { 0, 2, 0, 0 }, { 3, 1, 5, 0 }, { 4, 2, 3, 0 }, { -1, 0, 0, 0 } } },
    { 25, { { 0, 12, 0, 0 }, { 3, 11, 5, 0 }, { 4, 14, 3, 0 }, { -1, 0, 0, 0 } }, { { 0, 12, 0, 0 }, { 3, 11, 5, 0 }, { 4, 14, 3, 0 }, { -1, 0, 0, 0 } } },
    { 26, { { 0, 7, 0, 0 }, { 0, 7, 0, 0 }, { 0, 7, 0, 0 }, { -1, 0, 0, 0 } }, { { 0, 7, 0, 0 }, { 0, 7, 0, 0 }, { 0, 7, 0, 0 }, { -1, 0, 0, 0 } } },
    { 27, { { 0, 15, 0, 0 }, { -1, 0, 0, 0 } }, { { 0, 2, 0, 0 }, { 0, 2, 0, 0 }, { 0, 2, 0, 0 }, { -1, 0, 0, 0 } } },
    { 28, { { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { 0, 3, 0, 0 }, { -1, 0, 0, 0 } } },
    { 0, { { 0 } }, { { 0 } } },
    { 30, { { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { -1, 0, 0, 0 } }, { { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { 0, 16, 0, 0 }, { -1, 0, 0, 0 } } },
    { 31, { { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { -1, 0, 0, 0 } }, { { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { 0, 5, 0, 0 }, { -1, 0, 0, 0 } } },
    { 32, { { 0, 18, 0, 0 }, { 9, 4, 10, 0 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 9, 4, 10, 0 }, { -1, 0, 0, 0 } } },
    { 33, { { 0, 3, 0, 0 }, { 3, 3, 5, 0 }, { 3, 4, 5, 1 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 3, 3, 5, 0 }, { 3, 4, 5, 1 }, { -1, 0, 0, 0 } } },
    { 34, { { 0, 5, 0, 0 }, { 0, 18, 3, 0 }, { -1, 0, 0, 0 } }, { { 0, 5, 0, 0 }, { 0, 5, 3, 0 }, { -1, 0, 0, 0 } } },
    { 35, { { 0, 16, 0, 0 }, { 3, 3, 5, 0 }, { 3, 16, 5, 1 }, { 3, 16, 5, 2 }, { -1, 0, 0, 0 } }, { { 0, 16, 0, 0 }, { 3, 3, 5, 0 }, { 3, 16, 5, 1 }, { 3, 16, 5, 2 }, { -1, 0, 0, 0 } } },
    { 36, { { 0, 19, 0, 0 }, { 3, 11, 5, 0 }, { 4, 14, 3, 0 }, { 6, 14, 6, 0 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 3, 1, 5, 0 }, { 4, 2, 3, 0 }, { 6, 2, 6, 0 }, { -1, 0, 0, 0 } } },
    { 37, { { 0, 19, 0, 0 }, { 3, 11, 5, 0 }, { 4, 14, 3, 0 }, { 6, 14, 6, 0 }, { 1, 4, 2, 0 }, { 2, 5, 1, 0 }, { -1, 0, 0, 0 } }, { { 0, 3, 0, 0 }, { 3, 1, 5, 0 }, { 4, 2, 3, 0 }, { 6, 2, 6, 0 }, { 1, 4, 2, 0 }, { 2, 5, 1, 0 }, { -1, 0, 0, 0 } } },
};

/* ---------- public code */

void rasterizer_vertex_write_skip_bytes(
    rasterizer_vertex_register_mapping const * register_mapping,
    void ** data)
{
    RVD_ASSERT(589, register_mapping);
    RVD_ASSERT(590, data && *data);
}

void rasterizer_vertex_write_real_point3d(
    rasterizer_vertex_register_mapping const * register_mapping,
    real_point3d const * point,
    float w,
    void ** data)
{
    RVD_ASSERT(601, register_mapping);
    RVD_ASSERT(602, point);
    RVD_ASSERT(603, data && *data);

    long format = static_cast<signed char>(register_mapping->format);
    vector4d temp;
    set_real_vector4d(&temp, point->x, point->y, point->z, w);

    switch (format)
    {
    case _rasterizer_vertex_format_real_vector3d:
        *static_cast<real_point3d *>(*data) = *point;
        *data = static_cast<real_point3d *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_real_vector4d:
        *static_cast<vector4d *>(*data) = temp;
        *data = static_cast<vector4d *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_short_vector4d_normalized:
        *static_cast<short *>(*data) = compress_real_to_short_int16_clamp(temp.i);
        *data = static_cast<short *>(*data) + 1;
        *static_cast<short *>(*data) = compress_real_to_short_int16_clamp(temp.j);
        *data = static_cast<short *>(*data) + 1;
        *static_cast<short *>(*data) = compress_real_to_short_int16_clamp(temp.k);
        *data = static_cast<short *>(*data) + 1;
        *static_cast<short *>(*data) = compress_real_to_short_int16_clamp(temp.l);
        *data = static_cast<short *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_word_vector4d_normalized:
        *static_cast<unsigned short *>(*data) = compress_real_to_word_int16_clamp(temp.i);
        *data = static_cast<unsigned short *>(*data) + 1;
        *static_cast<unsigned short *>(*data) = compress_real_to_word_int16_clamp(temp.j);
        *data = static_cast<unsigned short *>(*data) + 1;
        *static_cast<unsigned short *>(*data) = compress_real_to_word_int16_clamp(temp.k);
        *data = static_cast<unsigned short *>(*data) + 1;
        *static_cast<unsigned short *>(*data) = compress_real_to_word_int16_clamp(temp.l);
        *data = static_cast<unsigned short *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_byte_vector4d:
        *static_cast<unsigned char *>(*data) = compress_real_to_int8_clamp(temp.i);
        *data = static_cast<unsigned char *>(*data) + 1;
        *static_cast<unsigned char *>(*data) = compress_real_to_int8_clamp(temp.j);
        *data = static_cast<unsigned char *>(*data) + 1;
        *static_cast<unsigned char *>(*data) = compress_real_to_int8_clamp(temp.k);
        *data = static_cast<unsigned char *>(*data) + 1;
        *static_cast<unsigned char *>(*data) = compress_real_to_int8_clamp(temp.l);
        *data = static_cast<unsigned char *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_11_11_10:
        *static_cast<unsigned long *>(*data) = compress_real_vector3d_to_UHenDN3(reinterpret_cast<vector3d const *>(point));
        *data = static_cast<unsigned long *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_10_10_10_2:
        *static_cast<unsigned long *>(*data) = compress_real_vector4d_normalized_to_UDec4(&temp);
        *data = static_cast<unsigned long *>(*data) + 1;
        break;

    default:
        RVD_UNREACHABLE(642);
        break;
    }
}

void rasterizer_vertex_read_real_point3d(
    rasterizer_vertex_register_mapping const * register_mapping,
    real_point3d * point,
    void ** data)
{
    RVD_ASSERT(653, register_mapping);
    RVD_ASSERT(654, point);
    RVD_ASSERT(655, data && *data);

    long format = static_cast<signed char>(register_mapping->format);
    switch (format)
    {
    case _rasterizer_vertex_format_real_vector3d:
        *point = *static_cast<real_point3d *>(*data);
        *data = static_cast<real_point3d *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_short_vector4d_normalized:
        point->x = uncompress_int16_to_real(*(*reinterpret_cast<short **>(data))++);
        point->y = uncompress_int16_to_real(*(*reinterpret_cast<short **>(data))++);
        point->z = uncompress_int16_to_real(*(*reinterpret_cast<short **>(data))++);
        break;

    case _rasterizer_vertex_format_11_11_10:
        uncompress_UHenDN3_to_real_vector3d(*(*reinterpret_cast<unsigned long **>(data))++, reinterpret_cast<vector3d *>(point));
        break;

    case _rasterizer_vertex_format_10_10_10_2:
    {
        vector4d point4d;
        uncompress_UDec4_to_real_vector4d_normalized(*(*reinterpret_cast<unsigned long **>(data))++, &point4d);
        set_real_point3d(point, point4d.i, point4d.j, point4d.k);
    }
    break;

    default:
        RVD_UNREACHABLE(685);
        break;
    }
}

void rasterizer_vertex_write_real_point2d(
    rasterizer_vertex_register_mapping const * register_mapping,
    real_point2d const * point,
    void ** data)
{
    RVD_ASSERT(697, register_mapping);
    RVD_ASSERT(698, point);
    RVD_ASSERT(699, data && *data);

    long format = static_cast<signed char>(register_mapping->format);
    void * real_data = *data;
    switch (format)
    {
    case _rasterizer_vertex_format_real_vector2d:
    {
        float * output = static_cast<float *>(real_data);
        *output++ = point->x;
        *output++ = point->y;
        real_data = output;
    }
    break;

    case _rasterizer_vertex_format_short_vector2d_normalized:
    {
        short * output = static_cast<short *>(real_data);
        *output++ = compress_real_to_short_int16_clamp(point->x);
        *output++ = compress_real_to_short_int16_clamp(point->y);
        real_data = output;
    }
    break;

    case _rasterizer_vertex_format_word_vector2d_normalized:
    {
        unsigned short * output = static_cast<unsigned short *>(real_data);
        *output++ = compress_real_to_word_int16_clamp(point->x);
        *output++ = compress_real_to_word_int16_clamp(point->y);
        real_data = output;
    }
    break;

    case _rasterizer_vertex_format_real16_vector2d:
    {
        unsigned short * output = static_cast<unsigned short *>(real_data);
        *output++ = real_to_half(point->x);
        *output++ = real_to_half(point->y);
        real_data = output;
    }
    break;

    default:
        RVD_UNREACHABLE(744);
        break;
    }
    *data = real_data;
}

void rasterizer_vertex_write_real_vector3d(
    rasterizer_vertex_register_mapping const * register_mapping,
    vector3d const * vector,
    void ** data)
{
    RVD_ASSERT(757, register_mapping);
    RVD_ASSERT(758, vector);
    RVD_ASSERT(759, data && *data);

    vector3d temp = *vector;
    temp.i = RVD_PIN(temp.i, -1.0f, 1.0f);
    temp.j = RVD_PIN(temp.j, -1.0f, 1.0f);
    temp.k = RVD_PIN(temp.k, -1.0f, 1.0f);

    long format = static_cast<signed char>(register_mapping->format);
    switch (format)
    {
    case _rasterizer_vertex_format_real_vector3d:
        *static_cast<vector3d *>(*data) = temp;
        *data = static_cast<vector3d *>(*data) + 1;
        break;

    case _rasterizer_vertex_format_10_11_11_normalized:
        *static_cast<unsigned long *>(*data) = compress_real_vector3d_normalized_to_DHenN3(&temp);
        *data = static_cast<unsigned long *>(*data) + 1;
        break;

    default:
        RVD_UNREACHABLE(779);
        break;
    }
}

void rasterizer_vertex_write_color(
    rasterizer_vertex_register_mapping const * register_mapping,
    unsigned long color,
    void ** data)
{
    RVD_ASSERT(790, register_mapping);
    RVD_ASSERT(791, data && *data);

    switch (static_cast<signed char>(register_mapping->format))
    {
    case _rasterizer_vertex_format_byte_argb_color:
        *static_cast<unsigned long *>(*data) = color;
        *data = static_cast<unsigned long *>(*data) + 1;
        break;

    default:
        RVD_UNREACHABLE(799);
        break;
    }
}

void rasterizer_vertex_write_node_indices(
    rasterizer_vertex_register_mapping const * register_mapping,
    unsigned char const * node_indices,
    void ** data)
{
    RVD_ASSERT(810, register_mapping);
    RVD_ASSERT(811, node_indices);
    RVD_ASSERT(812, data && *data);

    switch (static_cast<signed char>(register_mapping->format))
    {
    case _rasterizer_vertex_format_byte_vector4d:
    case _rasterizer_vertex_format_byte_vector4d_normalized:
    {
        RVD_ASSERT(820, node_indices[0]!=NONE);

        unsigned char * output = static_cast<unsigned char *>(*data);
        output[3] = node_indices[0];
        output[2] = node_indices[1] == k_unsigned_char_max ? 0 : node_indices[1];
        output[1] = node_indices[2] == k_unsigned_char_max ? 0 : node_indices[2];
        output[0] = node_indices[3] == k_unsigned_char_max ? 0 : node_indices[3];
        output += 4;
        *data = output;
    }
    break;

    default:
        RVD_UNREACHABLE(848);
        break;
    }
}

void rasterizer_vertex_write_node_weights(
    rasterizer_vertex_register_mapping const * register_mapping,
    float const * node_weights,
    void ** data)
{
    RVD_ASSERT(859, register_mapping);
    RVD_ASSERT(860, node_weights);
    RVD_ASSERT(861, data && *data);

    switch (static_cast<signed char>(register_mapping->format))
    {
    case _rasterizer_vertex_format_byte_vector4d:
    case _rasterizer_vertex_format_byte_vector4d_normalized:
    {
        unsigned char * output = static_cast<unsigned char *>(*data);
        output[3] = compress_real_to_int8_clamp(node_weights[0]);
        output[2] = compress_real_to_int8_clamp(node_weights[1]);
        output[1] = compress_real_to_int8_clamp(node_weights[2]);
        output[0] = compress_real_to_int8_clamp(node_weights[3]);
        output += 4;
        *data = output;
    }
    break;

    default:
        RVD_UNREACHABLE(895);
        break;
    }
}

void rasterizer_vertex_write(
    long declaration_index,
    s_raw_vertex const * vertex,
    void ** data)
{
    RVD_ASSERT(908, vertex);
    RVD_ASSERT(909, data && *data);

    for (long register_mapping_index = 0; register_mapping_index < k_maximum_vertex_register_mappings; register_mapping_index++)
    {
        rasterizer_vertex_register_mapping const * register_mapping =
            rasterizer_vertex_declaration_get_mapping(declaration_index, register_mapping_index, get_runtime_platform_type());
        if (static_cast<signed char>(register_mapping->attribute) >= 0)
        {
            switch (static_cast<signed char>(register_mapping->attribute))
            {
            case _rasterizer_vertex_attribute_position:
            {
                vector3d cross;
                cross_product3d(&vertex->normal, &vertex->tangent, &cross);
                normalize3d(&cross);
                real dot = dot_product3d(&cross, &vertex->binormal);
                real w = dot > 0.0f ? 1.0f : 0.0f;
                bool tangent_valid;
                if (!realcmp(dot, 1.0f) && !realcmp(dot, -1.0f))
                {
                    tangent_valid = false;
                    tangent_valid = true;
                }
                rasterizer_vertex_write_real_point3d(register_mapping, &vertex->position, w, data);
            }
            break;

            case _rasterizer_vertex_attribute_node_indices:
                rasterizer_vertex_write_node_indices(register_mapping, vertex->node_indices, data);
                break;

            case _rasterizer_vertex_attribute_node_weights:
                rasterizer_vertex_write_node_weights(register_mapping, vertex->node_weights, data);
                break;

            case _rasterizer_vertex_attribute_texcoord:
                rasterizer_vertex_write_real_point2d(register_mapping, &vertex->texcoord, data);
                break;

            case _rasterizer_vertex_attribute_normal:
                rasterizer_vertex_write_real_vector3d(register_mapping, &vertex->normal, data);
                break;

            case _rasterizer_vertex_attribute_binormal:
                rasterizer_vertex_write_real_vector3d(register_mapping, &vertex->binormal, data);
                break;

            case _rasterizer_vertex_attribute_tangent:
                rasterizer_vertex_write_real_vector3d(register_mapping, &vertex->tangent, data);
                break;

            case _rasterizer_vertex_attribute_secondary_texcoord:
                rasterizer_vertex_write_real_point2d(register_mapping, &vertex->lightmap_texcoord, data);
                break;

            case _rasterizer_vertex_attribute_color:
                rasterizer_vertex_write_color(register_mapping, 0xFFFFFFFF, data);
                break;

            case _rasterizer_vertex_attribute_vert_color:
                rasterizer_vertex_write_real_point3d(register_mapping, &vertex->vert_color, 0.0f, data);
                break;

            default:
                RVD_UNREACHABLE(966);
                break;
            }
        }
        else if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_skip_bytes)
        {
            vassert_tag_debug_untracked_jul_11_2011(971, static_cast<signed char>(register_mapping->format)>0, "register_mapping->format>0");
            memset(data, 0, static_cast<size_t>(static_cast<signed char>(register_mapping->format)));
            data = reinterpret_cast<void **>(reinterpret_cast<char *>(data) + static_cast<signed char>(register_mapping->format));
        }
        else if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_terminator)
        {
            break;
        }
    }
}

unsigned long rasterizer_vertex_register_get_size_platform(
    rasterizer_vertex_register_mapping const * register_mapping,
    e_runtime_platform_type runtime_platform)
{
    RVD_ASSERT(989, register_mapping);

    unsigned long size = 0;
    if (static_cast<signed char>(register_mapping->attribute) >= 0)
    {
        vassert_tag_debug_untracked_jul_11_2011(994, static_cast<signed char>(register_mapping->attribute)<NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES, "register_mapping->attribute<NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES");
        size = rasterizer_vertex_get_stride_from_format_platform(static_cast<signed char>(register_mapping->format), runtime_platform);
    }
    else if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_skip_bytes)
    {
        vassert_tag_debug_untracked_jul_11_2011(999, static_cast<signed char>(register_mapping->format)>0, "register_mapping->format>0");
        size = static_cast<unsigned long>(static_cast<signed char>(register_mapping->format));
    }
    else if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_terminator)
    {
        size = 0;
    }
    else
    {
        RVD_UNREACHABLE(1008);
    }
    return size;
}

unsigned char rasterizer_vertex_get_stride_from_declaration_platform(
    long declaration_index,
    e_runtime_platform_type runtime_platform)
{
    long stride = 0;
    long register_mapping_index;
    for (register_mapping_index = 0; register_mapping_index < k_maximum_vertex_register_mappings; register_mapping_index++)
    {
        rasterizer_vertex_register_mapping const * register_mapping =
            rasterizer_vertex_declaration_get_mapping(declaration_index, register_mapping_index, runtime_platform);
        stride += rasterizer_vertex_register_get_size_platform(register_mapping, runtime_platform);
        if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_terminator)
        {
            RVD_ASSERT(1029, register_mapping_index>0);
            break;
        }
    }
    RVD_ASSERT(1034, stride<=UNSIGNED_CHAR_MAX);
    return static_cast<unsigned char>(stride);
}

unsigned char rasterizer_vertex_get_stride_from_format_platform(
    long vertex_format,
    e_runtime_platform_type runtime_platform)
{
    (void)runtime_platform;

    long stride = 0;
    switch (vertex_format)
    {
    case _rasterizer_vertex_format_real:
        stride = 4;
        break;
    case _rasterizer_vertex_format_real_vector2d:
        stride = 8;
        break;
    case _rasterizer_vertex_format_real_vector3d:
        stride = 12;
        break;
    case _rasterizer_vertex_format_real_vector4d:
        stride = 16;
        break;
    case _rasterizer_vertex_format_byte_vector4d:
    case _rasterizer_vertex_format_byte_vector4d_normalized:
        stride = 4;
        break;
    case _rasterizer_vertex_format_short_vector2d:
    case _rasterizer_vertex_format_short_vector2d_normalized:
    case _rasterizer_vertex_format_word_vector2d_normalized:
        stride = 4;
        break;
    case _rasterizer_vertex_format_short_vector4d:
    case _rasterizer_vertex_format_short_vector4d_normalized:
    case _rasterizer_vertex_format_word_vector4d_normalized:
        stride = 8;
        break;
    case _rasterizer_vertex_format_10_11_11:
    case _rasterizer_vertex_format_10_11_11_normalized:
    case _rasterizer_vertex_format_2_10_10_10_normalized:
    case _rasterizer_vertex_format_11_11_10:
    case _rasterizer_vertex_format_10_10_10_2:
        stride = 4;
        break;
    case _rasterizer_vertex_format_byte_argb_color:
        stride = 4;
        break;
    case _rasterizer_vertex_format_real16_vector2d:
        stride = 4;
        break;
    case _rasterizer_vertex_format_real16_vector4d:
        stride = 8;
        break;
    default:
        RVD_UNREACHABLE(1114);
        break;
    }
    RVD_ASSERT(1117, stride<=UNSIGNED_CHAR_MAX);
    return static_cast<unsigned char>(stride);
}

unsigned long rasterizer_vertex_register_get_size(
    rasterizer_vertex_register_mapping const * register_mapping)
{
    RVD_ASSERT(1125, register_mapping);

    unsigned long size = 0;
    if (static_cast<signed char>(register_mapping->attribute) >= 0)
    {
        vassert_tag_debug_untracked_jul_11_2011(1130, static_cast<signed char>(register_mapping->attribute)<NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES, "register_mapping->attribute<NUMBER_OF_RASTERIZER_VERTEX_ATTRIBUTES");
        size = rasterizer_vertex_get_stride_from_format(static_cast<signed char>(register_mapping->format));
    }
    else if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_skip_bytes)
    {
        vassert_tag_debug_untracked_jul_11_2011(1135, static_cast<signed char>(register_mapping->format)>0, "register_mapping->format>0");
        size = static_cast<unsigned long>(static_cast<signed char>(register_mapping->format));
    }
    else if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_terminator)
    {
        size = 0;
    }
    else
    {
        RVD_UNREACHABLE(1144);
    }

    RVD_ASSERT(1147, size==rasterizer_vertex_register_get_size_platform(register_mapping, get_runtime_platform_type()));
    return size;
}

unsigned char rasterizer_vertex_get_stride_from_declaration(long declaration_index)
{
    long stride = 0;
    long register_mapping_index;
    for (register_mapping_index = 0; register_mapping_index < k_maximum_vertex_register_mappings; register_mapping_index++)
    {
        rasterizer_vertex_register_mapping const * register_mapping =
            rasterizer_vertex_declaration_get_mapping(declaration_index, register_mapping_index, get_runtime_platform_type());
        stride += rasterizer_vertex_register_get_size(register_mapping);
        if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_terminator)
        {
            RVD_ASSERT(1166, register_mapping_index>0);
            break;
        }
    }
    RVD_ASSERT(1171, stride<=UNSIGNED_CHAR_MAX);
    RVD_ASSERT(1172, stride==rasterizer_vertex_get_stride_from_declaration_platform(declaration_index, get_runtime_platform_type()));
    return static_cast<unsigned char>(stride);
}

unsigned char rasterizer_vertex_get_stride_from_format(long vertex_format)
{
    long stride = 0;
    switch (vertex_format)
    {
    case _rasterizer_vertex_format_real:
        stride = 4;
        break;
    case _rasterizer_vertex_format_real_vector2d:
        stride = 8;
        break;
    case _rasterizer_vertex_format_real_vector3d:
        stride = 12;
        break;
    case _rasterizer_vertex_format_real_vector4d:
        stride = 16;
        break;
    case _rasterizer_vertex_format_byte_vector4d:
    case _rasterizer_vertex_format_byte_vector4d_normalized:
        stride = 4;
        break;
    case _rasterizer_vertex_format_short_vector2d:
    case _rasterizer_vertex_format_short_vector2d_normalized:
    case _rasterizer_vertex_format_word_vector2d_normalized:
        stride = 4;
        break;
    case _rasterizer_vertex_format_short_vector4d:
    case _rasterizer_vertex_format_short_vector4d_normalized:
    case _rasterizer_vertex_format_word_vector4d_normalized:
        stride = 8;
        break;
    case _rasterizer_vertex_format_10_11_11:
    case _rasterizer_vertex_format_10_11_11_normalized:
    case _rasterizer_vertex_format_2_10_10_10_normalized:
    case _rasterizer_vertex_format_11_11_10:
    case _rasterizer_vertex_format_10_10_10_2:
        stride = 4;
        break;
    case _rasterizer_vertex_format_byte_argb_color:
        stride = 4;
        break;
    case _rasterizer_vertex_format_real16_vector2d:
        stride = 4;
        break;
    case _rasterizer_vertex_format_real16_vector4d:
        stride = 8;
        break;
    default:
        RVD_UNREACHABLE(1228);
        break;
    }
    RVD_ASSERT(1231, stride<=UNSIGNED_CHAR_MAX);
    RVD_ASSERT(1232, stride==rasterizer_vertex_get_stride_from_format_platform(vertex_format, get_runtime_platform_type()));
    return static_cast<unsigned char>(stride);
}

rasterizer_vertex_declaration const * rasterizer_vertex_get_declaration(long vertex_declaration_index)
{
    RVD_ASSERT(1304, vertex_declaration_index>=0 && vertex_declaration_index<k_number_of_vertex_buffer_declarations);
    RVD_ASSERT(1305, vertex_declaration_index!=_vertex_buffer_declaration_none);
    return &rasterizer_vertex_declaration_table[vertex_declaration_index];
}

rasterizer_vertex_declaration * rasterizer_vertex_get_declaration_modifiable(long vertex_declaration_index)
{
    RVD_ASSERT(1313, vertex_declaration_index>=0 && vertex_declaration_index<k_number_of_vertex_buffer_declarations);
    RVD_ASSERT(1314, vertex_declaration_index!=_vertex_buffer_declaration_none);
    return &rasterizer_vertex_declaration_table[vertex_declaration_index];
}

rasterizer_vertex_register_mapping const * rasterizer_vertex_declaration_get_mapping(
    long vertex_declaration_index,
    long register_mapping_index,
    e_runtime_platform_type runtime_platform)
{
    switch (runtime_platform)
    {
    case _runtime_platform_xenon:
        return &rasterizer_vertex_get_declaration(vertex_declaration_index)->xenon_mappings[register_mapping_index];
        break;
    case _runtime_platform_pc:
        return &rasterizer_vertex_get_declaration(vertex_declaration_index)->pc_mappings[register_mapping_index];
        break;
    default:
        RVD_HALT(1334);
        break;
    }
    return 0;
}

rasterizer_vertex_register_mapping * rasterizer_vertex_declaration_get_mapping_modifiable(
    long vertex_declaration_index,
    long register_mapping_index,
    e_runtime_platform_type runtime_platform)
{
    switch (runtime_platform)
    {
    case _runtime_platform_xenon:
        return &rasterizer_vertex_get_declaration_modifiable(vertex_declaration_index)->xenon_mappings[register_mapping_index];
        break;
    case _runtime_platform_pc:
        return &rasterizer_vertex_get_declaration_modifiable(vertex_declaration_index)->pc_mappings[register_mapping_index];
        break;
    default:
        RVD_HALT(1355);
        break;
    }
    return 0;
}

void rasterizer_vertex_byte_swap(long declaration_index, void * vertex, long vertex_size)
{
    RVD_ASSERT(1467, vertex);
    RVD_ASSERT(1469, rasterizer_vertex_get_stride_from_declaration(declaration_index)<=vertex_size);

    void * current_data = vertex;
    for (long register_mapping_index = 0; register_mapping_index < k_maximum_vertex_register_mappings; register_mapping_index++)
    {
        rasterizer_vertex_register_mapping const * register_mapping =
            rasterizer_vertex_declaration_get_mapping(declaration_index, register_mapping_index, get_runtime_platform_type());
        if (static_cast<signed char>(register_mapping->attribute) != _rasterizer_vertex_attribute_terminator)
        {
            if (static_cast<signed char>(register_mapping->attribute) >= 0)
            {
                vassert_tag_debug_untracked_jul_11_2011(1481, static_cast<signed char>(register_mapping->format)>=0 && static_cast<signed char>(register_mapping->format)<k_number_of_rasterizer_vertex_formats, "register_mapping->format>=0 && register_mapping->format<k_number_of_rasterizer_vertex_formats");
                byte_swap_data_explicit(
                    k_vertex_format_names[static_cast<signed char>(register_mapping->format)],
                    rasterizer_vertex_register_get_size(register_mapping),
                    k_vertex_format_bs_definitions[static_cast<signed char>(register_mapping->format)]->codes,
                    1,
                    current_data);
            }
            else if (static_cast<signed char>(register_mapping->attribute) == _rasterizer_vertex_attribute_skip_bytes)
            {
                vassert_tag_debug_untracked_jul_11_2011(1491, static_cast<signed char>(register_mapping->format)>0, "register_mapping->format>0");
            }
            current_data = offset_pointer(current_data, rasterizer_vertex_register_get_size(register_mapping));
        }
        else
        {
            break;
        }
    }
}

unsigned short real_to_half(float value)
{
    unsigned int i = *reinterpret_cast<unsigned int *>(&value);
    int s = (i >> 16) & 0x00008000;
    int e = ((i >> 23) & 0x000000ff) - (127 - 15);
    int m = i & 0x007fffff;

    if (e <= 0)
    {
        if (e < -10)
        {
            return 0;
        }
        m = (m | 0x00800000) >> (1 - e);
        if (m & 0x00001000)
        {
            m += 0x00002000;
        }
        return static_cast<unsigned short>(s | (m >> 13));
    }
    else if (e == 0xff - (127 - 15))
    {
        if (m == 0)
        {
            return static_cast<unsigned short>(s | 0x7c00);
        }
        else
        {
            return static_cast<unsigned short>((s | 0x7c00) | ((m & 1) | 2));
        }
    }
    else
    {
        if (m & 0x00001000)
        {
            m += 0x00002000;
            if (m & 0x00800000)
            {
                m = 0;
                e += 1;
            }
        }
        if (e > 30)
        {
            return static_cast<unsigned short>(s | 0x7c00);
        }
        return static_cast<unsigned short>(s | (e << 10) | (m >> 13));
    }
}
