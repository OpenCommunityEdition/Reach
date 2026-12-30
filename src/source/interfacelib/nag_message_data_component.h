#pragma once
#ifndef __NAG_MESSAGE_DATA_COMPONENT_H__
#define __NAG_MESSAGE_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\screen_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_nag_message_pipe;

class c_nag_message_data_component :
    public c_screen_pipe_client_component
{
public:
    c_nag_message_data_component(void);
    c_nag_message_data_component(c_nag_message_data_component const & other);

    c_cui_nag_message_pipe * get_pipe(void) const;
    wchar_t const * get_title_text(void) const;
    wchar_t const * get_header_text(void) const;
    wchar_t const * get_accept_text(void) const;
    wchar_t const * get_wait_text(void) const;
    wchar_t const * get_message_text(void) const;
    long get_message_id(void) const;
    bool get_is_global_message(void) const;
    bool has_marketplace_offer_id(void) const;
    unsigned __int64 get_marketplace_offer_id(void) const;
    long get_prevent_dismissal_duration(void) const;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NAG_MESSAGE_DATA_COMPONENT_H__

