#ifndef __CUI_DIALOG_H__
#define __CUI_DIALOG_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\interface\cui\cui_screen_reference.h"

/* ---------- constants */

enum
{
    k_cui_dialog_screen_name = 0x000800D7,
    k_cui_dialog_pipe_type = 0x0010003C,
    k_cui_dialog_option_count_max = 4,
    k_cui_dialog_default_key_legend_string = 0x00020075
};

enum e_gui_dialog_b_button_action
{
    _gui_dialog_b_button_action_dismisses = 0,
    _gui_dialog_b_button_action_disabled = 1,
    _gui_dialog_b_button_action_first_activates = 2,
    _gui_dialog_b_button_action_second_activates = 3,
    _gui_dialog_b_button_action_third_activates = 4,
    _gui_dialog_b_button_action_fourth_activates = 5,
    k_gui_dialog_b_button_action_count
};

/* ---------- definitions */

class c_dialog_result_message;
class c_cui_screen_manager;
class c_cui_update_context;
enum e_controller_index;
struct s_cui_screen_parameters;
struct s_cui_dialog_result;

struct s_cui_dialog_result
{
    s_cui_dialog_result(void);

    long dialog_name;
    c_cui_input_event selection_event;
    long selection_index;
    long selection_value;
};

class c_cui_dialog_result :
    public s_cui_dialog_result
{
public:
    c_cui_dialog_result(void);
};

struct s_cui_dialog_parameters
{
    static unsigned long const k_max_option_count = 4;
    unsigned char m_data_00[0x30];
    long user_data;
    bool (*dialog_result_callback)(c_dialog_result_message const *);
};

class c_cui_dialog_parameters : public s_cui_dialog_parameters
{
public:
    c_cui_dialog_parameters(void);
    c_cui_dialog_parameters(s_cui_dialog_parameters const & parameters);
};

class c_cui_dialog_pipe : public c_cui_screen_pipe
{
public:
    c_cui_dialog_pipe(void);
    c_cui_dialog_pipe(s_cui_dialog_parameters const & parameters);

    friend class c_cui_dialog_reference;
    friend class c_dialog_pipe_client_component;
    friend class c_close_dialog_component;
    friend class c_dialog_pipe_writer_component;

private:
    c_cui_dialog_parameters m_parameters;
    c_cui_dialog_result m_result;
};

class c_cui_dialog_reference : public c_cui_screen_reference
{
public:
    c_cui_dialog_reference(void);
    long get_name(void) const;
    bool create(c_cui_screen_manager * screen_manager, s_cui_screen_parameters const * screen_parameters, s_cui_dialog_parameters const * dialog_parameters);
    bool create_by_tag_index(c_cui_screen_manager * screen_manager, long tag_index, s_cui_screen_parameters const * screen_parameters, s_cui_dialog_parameters const * dialog_parameters);
    bool create_by_name(c_cui_screen_manager * screen_manager, long screen_name, s_cui_screen_parameters const * screen_parameters, s_cui_dialog_parameters const * dialog_parameters);
    bool get_result(s_cui_dialog_result * out_result);

protected:
    c_cui_dialog_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern void cui_dialog_parameters_set_defaults(s_cui_dialog_parameters * parameters);
extern void cui_dialog_result_set_defaults(s_cui_dialog_result * result);
extern bool cui_dialog_parameters_load(long dialog_id, s_cui_dialog_parameters * out_parameters);
extern bool cui_dialog_reference_create(c_cui_dialog_reference * reference, c_cui_update_context * update_context, e_controller_index controller_index, long dialog_name);
extern long cui_dialog_parameters_get_option_index(s_cui_dialog_parameters const * parameters, long option_name);
extern c_dialog_result_message cui_dialog_result_make_message(s_cui_dialog_result const * result);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_DIALOG_H__
