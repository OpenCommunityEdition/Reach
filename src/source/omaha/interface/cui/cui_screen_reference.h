#pragma once
#ifndef __CUI_SCREEN_REFERENCE_H__
#define __CUI_SCREEN_REFERENCE_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_screen_pipe.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_screen_pipe;
class c_cui_screen_manager;
class c_cui_screen_widget;
struct s_cui_screen_parameters;

class c_cui_screen_reference
{
public:
    c_cui_screen_reference(void);
    c_cui_screen_reference(c_cui_screen_reference const &) : m_endpoint() {}
    ~c_cui_screen_reference(void);
    bool is_valid(void) const;
    void destroy(void);

protected:
    bool create_by_tag_index(
        c_cui_screen_manager * screen_manager,
        long screen_tag_index,
        s_cui_screen_parameters const * screen_parameters,
        long pipe_name,
        long pipe_type_name,
        void const * pipe_data);
    bool create_by_name(
        c_cui_screen_manager * screen_manager,
        long screen_name,
        s_cui_screen_parameters const * screen_parameters,
        long pipe_name,
        long pipe_type_name,
        void const * pipe_data);
    c_cui_screen_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data) = 0;
    bool initialize_screen(
        c_cui_screen_manager * screen_manager,
        c_cui_screen_widget * screen_widget,
        s_cui_screen_parameters const * screen_parameters,
        long pipe_name,
        long pipe_type_name,
        void const * pipe_data);
    bool connect_pipe(
        c_cui_screen_widget * screen_widget,
        s_cui_screen_parameters const * screen_parameters,
        long pipe_name,
        long pipe_type_name,
        void const * pipe_data);

    c_cui_screen_pipe_endpoint m_endpoint;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool c_cui_screen_reference::is_valid(void) const
{
    return m_endpoint.is_connected();
}

#endif // __CUI_SCREEN_REFERENCE_H__
