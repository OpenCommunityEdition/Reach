#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\animations\\animation.cpp"

/* ---------- headers */

#include "omaha\animations\animation.h"
#include "omaha\animations\animation_inline.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\tag_files\string_ids.h"

#include <string.h>

/* ---------- constants */

const real k_animation_frames_per_second = 30.0f;
const real k_animation_seconds_per_frame = 1.0f / 30.0f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_shared_model_animation::clear(void)
{
    m_node_count = static_cast<unsigned char>(NONE);
    m_frame_count = NONE;
    m_animation_type = _animation_type_base;
    m_frame_info_type = _animation_frame_info_type_none;
    m_desired_compression = _animation_compression_medium;
    m_current_compression = _animation_compression_medium;
    m_internal_flags.clear();
    m_node_list_checksum = NONE;
    m_production_checksum = 0;
    m_previous_variant_sibling = NONE;
    m_next_variant_sibling = NONE;
    m_compressor_version = 0;
    m_importer_version = 0;
    m_resource_group = NONE;
    m_resource_group_member = NONE;
    m_heading = *global_zero_vector3d;
    m_heading_angle = 0.0f;
    m_total_angular_offset = 0.0f;
    tag_block_resize(&m_frame_events, 0);
    tag_block_resize(&m_sound_events, 0);
    tag_block_resize(&m_effect_events, 0);
    tag_block_resize(&m_dialogue_events, 0);
    tag_block_resize(&m_script_events, 0);
    tag_block_resize(&m_object_space_parent_nodes, 0);
    tag_block_resize(&m_foot_tracking, 0);
    tag_block_resize(&m_object_space_offset_nodes, 0);
    tag_block_resize(&m_forward_inverse_kinematic_anchors, 0);
    tag_block_resize(&m_object_functions, 0);
    tag_block_resize(&m_velocity_boundaries, 0);
    tag_block_resize(&m_fik_anchor_nodes, 0);
    tag_block_resize(&m_animation_data, 0);
}

void c_model_animation::clear(void)
{
    m_name = NONE;
    m_user_flags.clear();
    m_override_blend_in_time = 0.0f;
    m_parent_animation = NONE;
    m_weight = 0.0f;
    m_next_animation = NONE;
    m_loop_frame_index = 0;
    m_production_flags.clear();
    m_composite_index = NONE;
    clear_shared_animation_reference();
    clear_shared_animation();
}

void c_model_animation::reset_to_default_compression_settings(void)
{
    set_desired_compression_setting(_animation_compression_medium);
    char const * name = get_name_string();

    if (strstr(name, string_id_get_string_const(_string_id_first_person)) &&
        strstr(name, string_id_get_string_const(_string_id_idle)))
    {
        set_desired_compression_setting(_animation_compression_uncompressed);
    }

    if (get_animation_type() != _animation_type_overlay)
    {
        if (get_blend_screen_index() != NONE ||
            strstr(name, "suspension") ||
            strstr(name, "steering") ||
            strstr(name, "aim") ||
            strstr(name, "look") ||
            strstr(name, "acc_") ||
            strstr(name, "overlays") ||
            strstr(name, "pitch_and_turn") ||
            strstr(name, "facial_animation") ||
            strstr(name, "phonemes") ||
            strstr(name, "emotions") ||
            strstr(name, "mouth_closed") ||
            strstr(name, "moving") ||
            strstr(name, "ground_speed") ||
            strstr(name, "closing") ||
            strstr(name, "opening"))
        {
            set_desired_compression_setting(_animation_compression_uncompressed);
        }
    }
}

c_animation_compression_setting c_model_animation::get_default_compression_settings(void) const
{
    c_animation_compression_setting setting(_animation_compression_medium);
    char const * name = get_name_string();

    if (strstr(name, string_id_get_string_const(_string_id_first_person)) &&
        strstr(name, string_id_get_string_const(_string_id_idle)))
    {
        setting = _animation_compression_uncompressed;
    }

    if (get_animation_type() != _animation_type_overlay)
    {
        if (get_blend_screen_index() != NONE ||
            strstr(name, "suspension") ||
            strstr(name, "steering") ||
            strstr(name, "aim") ||
            strstr(name, "look") ||
            strstr(name, "acc_") ||
            strstr(name, "overlays") ||
            strstr(name, "pitch_and_turn") ||
            strstr(name, "facial_animation") ||
            strstr(name, "phonemes") ||
            strstr(name, "emotions") ||
            strstr(name, "mouth_closed") ||
            strstr(name, "moving") ||
            strstr(name, "ground_speed") ||
            strstr(name, "closing") ||
            strstr(name, "opening"))
        {
            setting = _animation_compression_uncompressed;
        }
    }

    return setting;
}

bool c_model_animation::create_shared_animation(void)
{
    assert_tag_debug_untracked_jul_11_2011(164, m_shared_model_animation.count==0);
    bool success = false;
    long new_index = tag_block_add_element(&m_shared_model_animation);
    success = new_index != NONE;
    return success;
}

c_shared_model_animation * c_model_animation::get_writable_shared_animation(void)
{
    assert_tag_debug_untracked_jul_11_2011(176, m_shared_model_animation.count==1);
    c_shared_model_animation * shared_animation = NULL;
    shared_animation = static_cast<c_shared_model_animation *>(tag_block_get_element_with_size(&m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    return shared_animation;
}

void c_model_animation::clear_shared_animation(void)
{
    assert_tag_debug_untracked_jul_11_2011(185, m_shared_model_animation.count==1);
    c_shared_model_animation * shared_animation = NULL;
    shared_animation = static_cast<c_shared_model_animation *>(tag_block_get_element_with_size(&m_shared_model_animation, 0, sizeof(c_shared_model_animation)));
    shared_animation->clear();
}

void c_model_animation::remove_shared_animation(void)
{
    tag_block_resize(&m_shared_model_animation, 0);
}

void c_model_animation::clear_shared_animation_reference(void)
{
    tag_reference_clear(&m_shared_animation_reference.graph_reference);
    m_shared_animation_reference.animation_index = NONE;
}

void c_model_animation::set_shared_animation_reference(long graph_index, long animation_index)
{
    assert_tag_debug_untracked_jul_11_2011(207, graph_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(208, animation_index!=NONE);
    tag_reference_set_from_tag_index(&m_shared_animation_reference.graph_reference, graph_index);
    m_shared_animation_reference.animation_index = static_cast<short>(animation_index);
}

char const * c_model_animation::get_name_string(void) const
{
    return string_id_get_string_const(get_name());
}

real c_model_animation::get_frame_position_from_blend_marker_and_fraction(long marker_index, real fraction) const
{
    real blend_position = 0.0f;
    real range_start = 0.0f;
    real range_end = static_cast<real>(get_frame_count());
    long total_events = get_total_keyframe_events();

    for (long event_index = 0; event_index < total_events; event_index++)
    {
        s_frame_event const * event = get_keyframe_event(event_index);
        if (event->type == _animation_frame_event_blend_range_marker)
        {
            marker_index--;
            if (marker_index == 0)
            {
                range_start = static_cast<real>(event->frame_index);
            }
            if (marker_index == -1)
            {
                range_end = static_cast<real>(event->frame_index);
                break;
            }
        }
    }

    blend_position = (range_end - range_start) * fraction;
    blend_position = blend_position + range_start;
    return blend_position;
}

real c_model_animation::get_blend_range_frame_count(real frame_position, real * out_range_start, real * out_range_end, long * out_marker_count) const
{
    real range_start = 0.0f;
    real range_end = static_cast<real>(get_frame_count());

    if (out_marker_count)
    {
        *out_marker_count = 0;
    }

    long total_events = get_total_keyframe_events();
    for (long event_index = 0; event_index < total_events; event_index++)
    {
        s_frame_event const * event = get_keyframe_event(event_index);
        if (event->type == _animation_frame_event_blend_range_marker)
        {
            if (static_cast<real>(event->frame_index) < frame_position)
            {
                if (static_cast<real>(event->frame_index) > range_start)
                {
                    range_start = static_cast<real>(event->frame_index);
                }
                if (out_marker_count)
                {
                    (*out_marker_count)++;
                }
            }
            if (static_cast<real>(event->frame_index) < range_end && static_cast<real>(event->frame_index) >= frame_position)
            {
                range_end = static_cast<real>(event->frame_index);
            }
        }
    }

    if (out_range_start)
    {
        *out_range_start = range_start;
    }
    if (out_range_end)
    {
        *out_range_end = range_end;
    }

    return range_end - range_start;
}

bool c_model_animation::get_blend_range_marker_and_playback_fraction(real frame_position, long * elapsed_marker_count, real * elapsed_playback_fraction) const
{
    bool success = false;
    real range_start = 0.0f;
    real range_end = static_cast<real>(get_frame_count());

    assert_tag_debug_untracked_jul_11_2011(320, elapsed_marker_count);
    assert_tag_debug_untracked_jul_11_2011(321, elapsed_playback_fraction);

    *elapsed_marker_count = 0;
    get_blend_range_frame_count(frame_position, &range_start, &range_end, elapsed_marker_count);
    if (range_end > range_start)
    {
        *elapsed_playback_fraction = (frame_position - range_start) / (range_end - range_start);
        success = true;
    }

    return success;
}

long c_model_animation::get_total_keyframe_events(void) const
{
    return get_frame_events().address ? get_frame_events().count : 0;
}

s_frame_event const * c_model_animation::get_keyframe_event(long index) const
{
    assert_tag_debug_untracked_jul_11_2011(343, index>=0 && index<get_frame_events().count);
    assert_tag_debug_untracked_jul_11_2011(344, get_frame_events().address);
    s_frame_event const * event = static_cast<s_frame_event const *>(tag_block_get_element_with_size(&get_frame_events(), index, sizeof(s_frame_event)));
    return event;
}

long c_model_animation::get_total_sound_events(void) const
{
    return get_sound_events().address ? get_sound_events().count : 0;
}

s_sound_event const * c_model_animation::get_sound_event(long index) const
{
    assert_tag_debug_untracked_jul_11_2011(356, index>=0 && index<get_sound_events().count);
    assert_tag_debug_untracked_jul_11_2011(357, get_sound_events().address);
    s_sound_event const * event = static_cast<s_sound_event const *>(tag_block_get_element_with_size(&get_sound_events(), index, sizeof(s_sound_event)));
    return event;
}

long c_model_animation::get_total_effect_events(void) const
{
    return get_effect_events().address ? get_effect_events().count : 0;
}

s_effect_event const * c_model_animation::get_effect_event(long index) const
{
    assert_tag_debug_untracked_jul_11_2011(369, index>=0 && index<get_effect_events().count);
    assert_tag_debug_untracked_jul_11_2011(370, get_effect_events().address);
    s_effect_event const * event = static_cast<s_effect_event const *>(tag_block_get_element_with_size(&get_effect_events(), index, sizeof(s_effect_event)));
    return event;
}

long c_model_animation::get_total_dialogue_events(void) const
{
    return get_dialogue_events().address ? get_dialogue_events().count : 0;
}

s_dialogue_event const * c_model_animation::get_dialogue_event(long index) const
{
    assert_tag_debug_untracked_jul_11_2011(381, index>=0 && index<get_dialogue_events().count);
    assert_tag_debug_untracked_jul_11_2011(382, get_dialogue_events().address);
    s_dialogue_event const * event = static_cast<s_dialogue_event const *>(tag_block_get_element_with_size(&get_dialogue_events(), index, sizeof(s_dialogue_event)));
    return event;
}

short c_model_animation::find_first_key_of_type(c_animation_frame_event_type type) const
{
    for (long event_index = 0; event_index < get_frame_events().count; event_index++)
    {
        s_frame_event const * event = static_cast<s_frame_event const *>(tag_block_get_element_with_size(&get_frame_events(), event_index, sizeof(s_frame_event)));
        if (event->type == type)
        {
            return event->frame_index;
        }
    }

    return NONE;
}

short c_model_animation::find_next_key_of_type(c_animation_frame_event_type type, short frame_index, bool wrap) const
{
    short next_frame_index = NONE;

    for (long event_index = 0; event_index < get_frame_events().count; event_index++)
    {
        s_frame_event const * event = static_cast<s_frame_event const *>(tag_block_get_element_with_size(&get_frame_events(), event_index, sizeof(s_frame_event)));
        if (event->type == type && event->frame_index > frame_index)
        {
            next_frame_index = event->frame_index;
            break;
        }
    }

    if (wrap && next_frame_index == NONE)
    {
        next_frame_index = find_first_key_of_type(type);
    }

    return next_frame_index;
}

short c_model_animation::find_most_recent_key_of_type(c_animation_frame_event_type type, real playback_ratio, bool wrap, real * out_frame_delta) const
{
    real nearest_delta = k_real_min;
    short best_frame = NONE;
    real current_frame_position = get_frame_position_from_playback_ratio(playback_ratio);
    long keyframe_count = get_frame_events().count;

    for (long event_index = 0; event_index < keyframe_count; event_index++)
    {
        s_frame_event const * event = get_keyframe_event(event_index);
        if (event->type == type)
        {
            real delta = static_cast<real>(event->frame_index) - current_frame_position;
            if (wrap && delta > 0.0f)
            {
                delta -= static_cast<real>(get_frame_count());
            }
            if (delta <= 0.0f && delta > nearest_delta)
            {
                nearest_delta = delta;
                best_frame = event->frame_index;
            }
        }
    }

    if (out_frame_delta)
    {
        *out_frame_delta = nearest_delta;
    }

    return best_frame;
}

short c_model_animation::find_first_sound_event(long * out_sound_index) const
{
    if (get_sound_events().count > 0)
    {
        s_sound_event const * event = static_cast<s_sound_event const *>(tag_block_get_element_with_size(&get_sound_events(), 0, sizeof(s_sound_event)));
        if (out_sound_index)
        {
            *out_sound_index = event->sound_index;
        }
        return event->frame_index;
    }

    return 0;
}

short c_model_animation::find_first_match_key(c_animation_frame_event_type * out_type) const
{
    for (long event_index = 0; event_index < get_frame_events().count; event_index++)
    {
        s_frame_event const * event = static_cast<s_frame_event const *>(tag_block_get_element_with_size(&get_frame_events(), event_index, sizeof(s_frame_event)));
        if (event->type == _animation_frame_event_match_a ||
            event->type == _animation_frame_event_match_b ||
            event->type == _animation_frame_event_match_c ||
            event->type == _animation_frame_event_match_d)
        {
            if (out_type)
            {
                *out_type = static_cast<e_animation_frame_event_types>(event->type);
            }
            return event->frame_index;
        }
    }

    return NONE;
}

real c_model_animation::get_last_frame_index(void) const
{
    return static_cast<real>(get_frame_count() - 1);
}

real c_model_animation::get_frame_position_from_playback_ratio(real playback_ratio) const
{
    real frame_count = static_cast<real>(get_frame_count());
    real frame_position = PIN(playback_ratio * frame_count, 0.0f, frame_count - k_real_epsilon);
    return frame_position;
}

real c_model_animation::get_playback_ratio_from_frame_position(real frame_position) const
{
    real frame_count = static_cast<real>(get_frame_count());
    real ratio = 1.0f;

    if (frame_count > 0.0f)
    {
        ratio = PIN(frame_position / frame_count, 0.0f, 1.0f);
    }

    return ratio;
}

real c_model_animation::get_authored_duration(void) const
{
    real duration = static_cast<real>(get_frame_count()) * k_animation_seconds_per_frame;
    return duration;
}

real c_model_animation::get_average_angular_rate(void) const
{
    real average_angular_rate = 0.0f;
    real frame_count = static_cast<real>(get_frame_count());

    if (frame_count > 0.0f)
    {
        average_angular_rate = fabs(get_total_angular_offset() / frame_count * k_animation_frames_per_second);
    }

    return average_angular_rate;
}

/* ---------- private code */

