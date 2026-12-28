#pragma once
#ifndef __EXIT_EXPERIENCE_PIPE_READER_COMPONENT_H__
#define __EXIT_EXPERIENCE_PIPE_READER_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\player_configuration.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\exit_experience_pipe_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\math\color_math.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;
class c_input_event_component;

class c_exit_experience_pipe_reader_component :
    public c_screen_pipe_client_component
{
public:
    c_exit_experience_pipe_reader_component(void);
    c_exit_experience_pipe_reader_component(c_exit_experience_pipe_reader_component const & other);
    virtual ~c_exit_experience_pipe_reader_component(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_driving_controller_index(void) const
    {
        c_enum<e_controller_index, short, k_no_controller, k_any_controller> result(k_no_controller);
        c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
        if (exit_experience_pipe != NULL)
        {
            result = exit_experience_pipe->get_driving_controller_index();
        }
        return result;
    }

    s_player_configuration const * get_player_configuration(void) const
    {
        s_player_configuration const * result = &m_default_player_configuration;
        c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
        if (exit_experience_pipe != NULL)
        {
            result = exit_experience_pipe->get_player_configuration();
        }
        return result;
    }

    void get_player_primary_model_tint_color(argb_color * out_color) const;
    void get_player_secondary_model_tint_color(argb_color * out_color) const;
    void get_player_tertiary_model_tint_color(argb_color * out_color) const;
    void get_player_quaternary_model_tint_color(argb_color * out_color) const;

    long get_item_count(void) const
    {
        long result = 0;
        c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
        if (exit_experience_pipe != NULL)
        {
            result = exit_experience_pipe->get_item_count();
        }
        return result;
    }

    long get_visible_item_count(void) const
    {
        long result = 0;
        c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
        if (exit_experience_pipe != NULL)
        {
            result = exit_experience_pipe->get_visible_item_count();
        }
        return result;
    }

    long get_current_item_index(void) const
    {
        long result = 0;
        c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
        if (exit_experience_pipe != NULL)
        {
            result = exit_experience_pipe->get_visible_item_count() - 1;
        }
        return result;
    }

    c_enum<c_exit_experience_pipe::e_state, unsigned char, 0, c_exit_experience_pipe::k_state_count> get_current_state(void) const;
    void get_current_item_sound_reference(s_tag_reference * out_sound_reference) const;
    c_cui_string_id get_item_name(long index) const;
    long get_item_value(long index) const;
    c_enum<c_exit_experience_pipe::e_state, unsigned char, 0, c_exit_experience_pipe::k_state_count> get_item_bonus_type(long index) const;
    long get_commendation_count(void) const;
    c_cui_string_id get_commendation_name(long index) const;
    long get_commendation_previous_value(long index) const;
    long get_commendation_new_value(long index) const;
    long get_challenge_count(void) const;
    c_cui_string_id get_challenge_name(long index) const;
    long get_challenge_value(long index) const;
    long get_achievements_count(void) const;
    long get_cookies_total(void) const;
    long get_cookies_previous_value(void) const;
    long get_cookies_new_value(void) const;
    long get_credits_previous_value(void) const;
    long get_credits_new_value(void) const;

    c_input_event_component * get_went_to_next_item_event(void) const
    {
        return m_went_to_next_item_event;
    }

    c_input_event_component * get_rank_increased_event(void) const
    {
        return m_rank_increased_event;
    }

    c_input_event_component * get_subrank_increased_event(void) const
    {
        return m_subrank_increased_event;
    }

    bool is_complete(void) const
    {
        bool complete = false;
        c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
        if (exit_experience_pipe != NULL)
        {
            complete = exit_experience_pipe->is_complete();
        }
        return complete;
    }

    void get_counting_sound_reference(s_tag_reference * out_sound_reference) const;

protected:
    c_exit_experience_pipe const * get_exit_experience_pipe(void) const;
    void destroy_events(void);
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_input_event_component * m_went_to_next_item_event;
    c_input_event_component * m_rank_increased_event;
    c_input_event_component * m_subrank_increased_event;
    s_player_configuration m_default_player_configuration;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_exit_experience_pipe_reader_component::get_current_item_sound_reference(s_tag_reference * out_sound_reference) const
{
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    assert_decomp(out_sound_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/exit_experience_pipe_reader_component.h", 256);
    tag_reference_initialize(out_sound_reference);
    if (get_mode() == _cui_component_mode_running && exit_experience_pipe != NULL)
    {
        *out_sound_reference = exit_experience_pipe->get_current_sound_reference();
    }
}

inline c_cui_string_id c_exit_experience_pipe_reader_component::get_item_name(long index) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_item_name(index);
    }
    return c_cui_string_id(result);
}

inline long c_exit_experience_pipe_reader_component::get_item_value(long index) const
{
    long result = 0;
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    if (exit_experience_pipe != NULL)
    {
        result = exit_experience_pipe->get_item_value(index);
    }
    return result;
}

inline void c_exit_experience_pipe_reader_component::get_counting_sound_reference(s_tag_reference * out_sound_reference) const
{
    c_exit_experience_pipe const * exit_experience_pipe = get_exit_experience_pipe();
    assert_decomp(out_sound_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/exit_experience_pipe_reader_component.h", 535);
    tag_reference_initialize(out_sound_reference);
    if (exit_experience_pipe != NULL && exit_experience_pipe->get_visible_item_count() > 0)
    {
        *out_sound_reference = exit_experience_pipe->get_counting_sound_reference();
    }
}

#endif // __EXIT_EXPERIENCE_PIPE_READER_COMPONENT_H__

