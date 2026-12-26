#pragma once
#ifndef __CHUD_SIMPLE_MESSAGING_H__
#define __CHUD_SIMPLE_MESSAGING_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_chud_simple_messaging_message_parameters
{
public:
    c_chud_simple_messaging_message_parameters(void)
    {
        initialize();
    }

    ~c_chud_simple_messaging_message_parameters(void)
    {
        dispose();
    }

    float x; // 0x0
    float y; // 0x4
    float duration_seconds; // 0x8
    unsigned long color; // 0xC
    float scale; // 0x10
    float field_14; // 0x14

private:
    void initialize(void);
    void dispose(void);
};

class c_chud_simple_messaging_manager
{
public:
    static long const k_message_count = 10;

    struct s_chud_simple_messaging_message_state
    {
        float remaining_ticks;
    };

    struct s_chud_simple_messaging_message
    {
        bool valid;
        long checksum;
        c_static_wchar_string<128> text;
        c_chud_simple_messaging_message_parameters parameters;
        s_chud_simple_messaging_message_state state;
    };

    void post(c_static_string<256> const * text, c_chud_simple_messaging_message_parameters const * parameters);
    void update(e_output_user_index output_user_index);
    void reset(void);
    void draw(e_output_user_index output_user_index);

    static c_chud_simple_messaging_manager * get(e_output_user_index output_user_index);

private:
    long find_message_index_by_checksum(long checksum);
    long allocate_message_index(void);
    void free_message_index(long message_index);

    s_static_array<s_chud_simple_messaging_message, k_message_count> m_messages;
};

/* ---------- prototypes */

extern void chud_simple_messaging_post(
    e_output_user_index output_user_index,
    c_static_string<256> const * text,
    c_chud_simple_messaging_message_parameters const * parameters);

/* ---------- globals */

/* ---------- public code */

#endif // __CHUD_SIMPLE_MESSAGING_H__
