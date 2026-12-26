#pragma once
#ifndef __RASTERIZER_OBJECT_FACTORY_H__
#define __RASTERIZER_OBJECT_FACTORY_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_platform;
enum e_vertex_buffer_declaration;
enum e_primitive_type;
class c_rasterizer_vertex_buffer;
class c_rasterizer_index_buffer;

struct s_rasterizer_object_factory_interface
{
    e_platform (*get_rasterizer_platform)(void);
    bool (*suppress)(void);
    bool (*vertex_buffer_new)(c_rasterizer_vertex_buffer *, e_vertex_buffer_declaration, long, void const *, long);
    void (*vertex_buffer_delete)(c_rasterizer_vertex_buffer *);
    void * (*vertex_buffer_lock)(c_rasterizer_vertex_buffer *);
    bool (*vertex_buffer_unlock)(c_rasterizer_vertex_buffer *);
    bool (*index_buffer_new)(c_rasterizer_index_buffer *, e_primitive_type, long, bool);
    void (*index_buffer_delete)(c_rasterizer_index_buffer *);
    unsigned short * (*index_buffer_lock)(c_rasterizer_index_buffer *);
    bool (*index_buffer_unlock)(c_rasterizer_index_buffer *);
    void * (*vertex_shader_new)(unsigned long const *);
    void (*vertex_shader_delete)(void *);
    void * (*pixel_shader_new)(unsigned long const *);
    void (*pixel_shader_delete)(void *);
    void * (*constant_table_new)(unsigned long const *);
    void (*constant_table_delete)(void *);
};

class c_rasterizer_object_factory
{
public:
    static e_platform get_rasterizer_platform(void);
    static bool suppress(void);
    static void * vertex_shader_new(unsigned long const * function);
    static void vertex_shader_delete(void * shader);
    static void * pixel_shader_new(unsigned long const * function);
    static void pixel_shader_delete(void * shader);
};

/* ---------- prototypes */

extern s_rasterizer_object_factory_interface const * rasterizer_object_factory_set(s_rasterizer_object_factory_interface const * factory);
extern s_rasterizer_object_factory_interface const * rasterizer_object_factory_get(void);
extern bool rasterizer_object_factory_suppressed(void);

/* ---------- globals */

/* ---------- public code */

#endif // __RASTERIZER_OBJECT_FACTORY_H__

