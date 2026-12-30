#ifndef __DECALS_H__
#define __DECALS_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_decal_definition
{
public:
    enum e_pass
    {
        _pass_albedo = 0,
    };
};

class c_decal_system
{
public:
    static void submit_all(void);
    static void render_all(c_decal_definition::e_pass pass);
    static void reset_render_message_queue(void);
    static void process_render_thread_messages(void);
};

class c_particle_system
{
public:
    static void begin_view(enum e_output_user_index output_user_index);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DECALS_H__

