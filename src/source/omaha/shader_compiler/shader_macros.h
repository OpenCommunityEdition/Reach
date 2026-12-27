#pragma once
#ifndef __SHADER_MACROS_H__
#define __SHADER_MACROS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_render_method_definition;

class c_macro_builder
{
public:
    static long build_options_macro(
        c_render_method_definition const * definition,
        void * macros_ptr,
        long macro_count,
        char * buffer,
        long buffer_size,
        short const * options,
        long options_count);

    static void append_other_macros(
        void * macros_ptr,
        long entry_point,
        long platform,
        long vertex_type,
        bool vertex_shader,
        bool disable_register_reorder,
        bool use_bool_constants_for_gamma2,
        long * macro_count);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SHADER_MACROS_H__

