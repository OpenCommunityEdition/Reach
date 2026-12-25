#ifndef __CHANNEL_BASE_H__
#define __CHANNEL_BASE_H__
#pragma once

/* ---------- headers */

#include "omaha\animations\animation_constants.h"
#include "omaha\animations\animation_data.h"
#include "omaha\animations\animation_id.h"
#include "omaha\animations\mixing_board\mixing_board_slider.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

struct render_model_definition;
class c_model_animation;
class c_model_animation_graph;

class c_base_channel_settings
{
public:
    long graph_index; // 0x0
    long impulse_name; // 0x4
    c_animation_id primary_animation_id; // 0x8
    c_animation_playback_flags playback_flags; // 0xC
    c_animation_graph_location graph_location; // 0x10
};

class c_channel_base
{
public:
    c_channel_base(void);
    ~c_channel_base(void);
    void initialize(void);
    void reset(void);
    bool initialized(void) const;
    bool valid(void) const;
    bool autoplay_enabled(void) const;
    bool looping_enabled(void) const;
    long get_graph_index(void) const;
    long get_impulse_name(void) const;
    c_animation_id get_animation_id(void) const;
    c_animation_playback_flags const & get_playback_flags(void) const;
    c_animation_playback_flags & access_playback_flags(void);
    void set_playback_flags(c_animation_playback_flags new_flags);
    c_mixing_board_slider * get_channel_slider(void);
    c_mixing_board_slider const * get_const_channel_slider(void) const;
    c_model_animation const * get_animation(void) const;
    c_model_animation * get_writable_animation(void);
    long get_node_count(void) const;
    c_model_animation_graph const * get_graph(void) const;
    c_model_animation_graph * get_writable_graph(void);
    void append_debug_string(char const * prefix, char const * suffix, char * debug_string, int string_size) const;
    c_big_flags_typed_no_init<long, 256> const * prepare_node_mask_flags(render_model_definition const * model, long node_orientations_count) const;
    void get_base_channel_nodes_moved_by_animation(c_big_flags_typed_no_init<long, 256> * node_flags) const;
    bool animation_allows_interpolation_in(void) const;
    bool animation_allows_interpolation_out(void) const;
    bool animation_allows_transition_adjustments(void) const;
    bool animation_contains_data(e_internal_data_type data_type) const;
    bool get_animation_data(c_animation_data * animation_data) const;
    void get_keyframe_translation(float real_frame_index, short adjusted_node_index, short node_index, real_point3d * result) const;
    void set_parent_slider(long index, e_mixing_board_parent_slider_type slider_type);
    long get_frame_count(void) const;
    float get_authored_duration(void) const;
    static float get_authored_rate(void);
    void get_base_channel_settings(c_base_channel_settings * settings) const;

protected:
    void set_animation_id(c_animation_id animation_id);
    void internal_apply_weighted_node_orientations(c_animation_id animation_id, float frame_index, render_model_definition const * model, float weight, c_big_flags_typed_no_init<long, 256> const * node_mask, long node_orientations_count, real_orientation * out_node_orientations, void (*profile_callback)(long, c_model_animation_graph const *, c_animation_id, unsigned long const *, float), long profile_user_data, bool force_subframe_interpolation);
    bool setup_channel_base(c_base_channel_settings const * settings);

    long m_graph_index; // 0x0
    long m_impulse_name; // 0x4
    c_animation_id m_animation_id; // 0x8
    c_animation_playback_flags m_playback_flags; // 0xC
    c_animation_graph_location m_graph_location; // 0x10
    c_mixing_board_slider m_slider; // 0x12
    bool m_initialized; // 0x1E
};

/* ---------- prototypes */

/* ---------- globals */

extern c_animation_state_change_flags const k_animation_state_change_zero_flags;
extern c_animation_playback_flags const k_animation_playback_zero_flags;
extern c_animation_playback_flags const k_animation_playback_default_flags;
extern c_animation_playback_flags const k_animation_playback_default_looping_flags;
extern c_animation_playback_flags const k_animation_playback_default_blend_screen_flags;
extern c_animation_playback_flags const k_animation_playback_default_transition_flags;

/* ---------- public code */

#endif // __CHANNEL_BASE_H__

