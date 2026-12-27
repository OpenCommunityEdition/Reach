#ifndef __ONLINE_GUIDE_H__
#define __ONLINE_GUIDE_H__
#pragma once

/* ---------- headers */

#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

enum
{
    k_invite_task_message_length = 256
};

/* ---------- definitions */

class c_invite_task : public c_overlapped_task
{
public:
    c_invite_task(void);
    virtual ~c_invite_task(void);

    virtual char const * get_context_string(void) const;
    virtual unsigned long start(void * platform_handle);

    void set_controller_index(e_controller_index controller_index);
    void set_target_xuid(unsigned __int64 target_xuid);
    void set_message_text(wchar_t const * message_text);

private:
    e_controller_index m_controller_index;                  // +0x18
    unsigned __int64 m_target_xuid;                         // +0x20
    wchar_t m_message_text[k_invite_task_message_length];   // +0x28
};

/* ---------- prototypes */

extern void online_guide_show_marketplace_offer(e_controller_index controller_index, unsigned __int64 offer_id);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_GUIDE_H__

