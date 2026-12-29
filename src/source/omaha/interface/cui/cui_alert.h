#pragma once
#ifndef __CUI_ALERT_H__
#define __CUI_ALERT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_screen_pipe.h"
#include "omaha\interface\cui\cui_screen_reference.h"
#include "omaha\interface\user_interface_widget_group.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

enum
{
    k_cui_alert_screen_name = 0x20072,
    k_cui_alert_pipe_id = 0x100009,
    k_cui_alert_pipe_version = 0x100009
};

/* ---------- definitions */

class c_cui_screen_manager;
class c_cui_update_context;
struct s_cui_screen_parameters;

struct s_cui_alert_parameters
{
    static unsigned int const k_max_title_length = 256;
    static unsigned int const k_max_message_length = 256;

    s_cui_alert_parameters(void);

    long error_name;
    long title_string;
    long message_string;
    c_enum<e_gui_error_category, unsigned char, _gui_error_category_default, k_gui_error_category_count> error_category;
    c_enum<e_gui_error_icon, unsigned char, _gui_error_icon_default, k_gui_error_icon_count> error_icon;
    bool allow_auto_dismissal;
    bool uses_spinner;
    wchar_t custom_title[k_max_title_length];
    wchar_t custom_message[k_max_message_length];
};

class c_cui_alert_parameters :
    public s_cui_alert_parameters
{
public:
    c_cui_alert_parameters(void);
    c_cui_alert_parameters(s_cui_alert_parameters const & parameters) :
        s_cui_alert_parameters(parameters)
    {
    }
};

class c_cui_alert_pipe :
    public c_cui_screen_pipe
{
    friend class c_close_alert_component;
    friend class c_alert_pipe_client_component;
    friend class c_alert_data_component;

public:
    c_cui_alert_pipe(void);
    c_cui_alert_pipe(s_cui_alert_parameters const & parameters) :
        c_cui_screen_pipe(),
        m_parameters(parameters)
    {
    }

private:
    c_cui_alert_parameters m_parameters;
};

class c_cui_alert_reference :
    public c_cui_screen_reference
{
public:
    bool create_by_tag_index(
        c_cui_screen_manager * screen_manager,
        long screen_tag_index,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_alert_parameters const * alert_parameters);
    bool create_by_name(
        c_cui_screen_manager * screen_manager,
        long screen_name,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_alert_parameters const * alert_parameters);
    bool create(
        c_cui_screen_manager * screen_manager,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_alert_parameters const * alert_parameters);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

extern void cui_alert_parameters_set_defaults(s_cui_alert_parameters * parameters);
extern bool cui_alert_parameters_load(long alert_name, s_cui_alert_parameters * out_parameters);
extern bool cui_alert_reference_create(
    c_cui_alert_reference * alert_reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    long alert_name);
extern bool cui_alert_reference_create(
    c_cui_alert_reference * alert_reference,
    c_cui_update_context * update_context,
    e_controller_index controller_index,
    s_cui_alert_parameters const * alert_parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_ALERT_H__

