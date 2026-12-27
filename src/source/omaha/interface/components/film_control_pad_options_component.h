#pragma once
#ifndef __FILM_CONTROL_PAD_OPTIONS_COMPONENT_H__
#define __FILM_CONTROL_PAD_OPTIONS_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\saved_film_manager.h"

/* ---------- constants */

/* ---------- definitions */

class c_input_event_component;
class c_cui_update_context;

class c_film_control_pad_options_component :
    public c_cui_object_component
{
public:
    enum e_option
    {
        _option_skip_back = 0,
        _option_skip_forward = 1,
        _option_play = 2,
        _option_pause = 3,
        _option_replay = 4,
        _option_take_screenshot = 5,
        _option_stop_recording = 6,
        _option_stop_preview = 7,
        _option_record_clip = 8,
        _option_eject = 9,
        k_option_count = 10
    };

    typedef c_enum_no_init<e_option, char, _option_skip_back, k_option_count, s_default_enum_string_resolver> t_option_enum;
    typedef c_enum<e_controller_index, short, k_no_controller, 255, s_default_enum_string_resolver> t_controller_index_enum;

    struct s_item
    {
        long name;
        t_option_enum type;
        long image_index;
        bool enabled;
    };

    c_film_control_pad_options_component(void);
    c_film_control_pad_options_component(c_film_control_pad_options_component const & other);
    virtual ~c_film_control_pad_options_component(void);

    t_controller_index_enum get_driving_controller_index(void) const;
    void set_driving_controller_index(t_controller_index_enum controller_index);
    long get_item_count(void) const;
    c_cui_string_id get_item_name(long element_index) const;
    t_option_enum get_item_type(long element_index) const;
    long get_item_image_index(long element_index) const;
    bool get_item_enabled(long element_index) const;
    c_input_event_component * get_stopped_recording_event(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    unsigned long test_items(void);
    unsigned long test_enabled(void);
    void update_items(void);
    void clear_items(void);
    void add_item(long name, e_option type, long image_index, bool enabled, bool visible);

    e_controller_index m_driving_controller_index;
    long m_item_count;
    s_item m_items[k_option_count];
    c_input_event_component * m_stopped_recording_event;
    e_saved_film_snippet_state m_last_snippet_state;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FILM_CONTROL_PAD_OPTIONS_COMPONENT_H__

