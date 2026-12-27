#pragma once
#ifndef __HOPPER_TIPS_DATA_COMPONENT_H__
#define __HOPPER_TIPS_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\logic\storage\game\network_storage_matchmaking_file_definitions.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

enum
{
    k_maximum_matchmaking_tips = 32,
};

/* ---------- definitions */

struct s_matchmaking_tip
{
    utf8 text[256];
};

struct s_matchmaking_tips
{
    enum
    {
        k_chunk_type = 'mmtp',
        k_chunk_major_version = 1,
    };

    long count;
    s_matchmaking_tip tips[k_maximum_matchmaking_tips];
};

class c_hopper_tips_data_component :
    public c_cui_object_component
{
public:
    static long const k_default_cycle_seconds;

    c_hopper_tips_data_component(void);

    long get_tip_cycle_seconds(void) const;
    void set_tip_cycle_seconds(long seconds);
    wchar_t const * get_tip_text(void) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_http_blf_simple_downloader<s_matchmaking_tips> m_downloader; // 0x0038
    long m_current_tip_index;                                      // 0x2F6C
    unsigned long m_last_cycle_time_milliseconds;                  // 0x2F70
    long m_tip_cycle_seconds;                                      // 0x2F74
    c_static_wchar_string<256> m_tip_text;                         // 0x2F78
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HOPPER_TIPS_DATA_COMPONENT_H__

