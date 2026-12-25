#pragma once
#ifndef __ANIMATION_CODECS_H__
#define __ANIMATION_CODECS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct real_orientation;
struct s_animation_codec_header;
struct s_payload_node_codec_pairs_array;
class c_model_animation;
class c_model_animation_graph;

typedef void (*codec_component_decompressor)(s_animation_codec_header const * __restrict data_header, long node_index, long frame_index_a, long frame_index_b, float blend_t, float blend_v, real_orientation * __restrict output);
typedef void (*codec_runtime_orientation_solver)(s_animation_codec_header const * __restrict data_header, long frame_index_a, long frame_index_b, float blend_t, float blend_v, s_payload_node_codec_pairs_array * rotation_pairs, s_payload_node_codec_pairs_array * translation_pairs, s_payload_node_codec_pairs_array * scale_pairs, real_orientation * __restrict output);
typedef bool (*codec_animation_compressor)(unsigned char codec, c_model_animation_graph const * graph, c_model_animation * animation, void * parameters);
typedef void (*codec_animation_byteswapper)(s_animation_codec_header * header, long animation_data_size, bool swapping_to_native_endian_format);
typedef void (*codec_animation_dumper)(s_animation_codec_header const * header, char const * name);

class c_codec_description
{
public:
    char const * name;
    codec_component_decompressor rotation_decompressor;
    codec_component_decompressor translation_decompressor;
    codec_component_decompressor scale_decompressor;
    codec_component_decompressor rotation_subframe_decompressor;
    codec_component_decompressor translation_subframe_decompressor;
    codec_component_decompressor scale_subframe_decompressor;
    codec_runtime_orientation_solver runtime_whole_frame_orientation_solver;
    codec_runtime_orientation_solver runtime_sub_frame_orientation_solver;
    codec_animation_compressor compressor;
    codec_animation_byteswapper byteswapper;
    codec_animation_dumper dumper;
};

/* ---------- prototypes */

extern c_codec_description const * get_codec_description(long type);

/* ---------- globals */

/* ---------- public code */

#endif // __ANIMATION_CODECS_H__

