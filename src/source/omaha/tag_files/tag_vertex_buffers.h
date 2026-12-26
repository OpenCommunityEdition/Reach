#pragma once
#ifndef __TAG_VERTEX_BUFFERS_H__
#define __TAG_VERTEX_BUFFERS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_render_geometry;
class c_tag_geometry_editor
{
public:
    c_tag_geometry_editor(s_render_geometry * geometry);
    long add_vertex_buffer(long declaration, long vertex_count);

private:
    s_render_geometry * m_geometry;
};

class c_tag_vertex_buffer_editor
{
public:
    c_tag_vertex_buffer_editor(c_tag_geometry_editor * editor, long vertex_buffer_index);
    void * write_lock(void);
    bool unlock(void);

private:
    c_tag_geometry_editor * m_editor;
    long m_vertex_buffer_index;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_VERTEX_BUFFERS_H__

