#ifndef __EMBLEM_WIDGET_H__
#define __EMBLEM_WIDGET_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\math\color_math.h"
#include "omaha\objects\emblems.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_render_context;

class c_emblem_widget :
    public c_cui_widget
{
public:
    c_emblem_widget(void);

    void get_bitmap_reference(s_tag_reference * out_bitmap_reference) const;
    bool set_bitmap_reference(s_tag_reference const * bitmap_reference);

    long get_foreground_index(void) const;
    void set_foreground_index(long foreground_index);

    long get_background_index(void) const;
    void set_background_index(long background_index);

    c_flags_no_init<e_emblem_info_flags, unsigned char, 3, s_default_enum_string_resolver> get_emblem_flags(void) const;
    void set_emblem_flags(c_flags_no_init<e_emblem_info_flags, unsigned char, 3, s_default_enum_string_resolver> emblem_flags);

    argb_color get_primary_color(void) const;
    void set_primary_color(argb_color primary_color);

    argb_color get_secondary_color(void) const;
    void set_secondary_color(argb_color secondary_color);

    argb_color get_background_color(void) const;
    void set_background_color(argb_color background_color);

    s_emblem_info const * get_emblem_info(void) const;
    void set_emblem_info(s_emblem_info const * emblem_info);

    bool get_foreground_visible(void) const;
    void set_foreground_visible(bool visible);

    bool get_background_visible(void) const;
    void set_background_visible(bool visible);

protected:
    virtual void do_render(c_cui_render_context * render_context) const;

private:
    s_tag_reference m_bitmap_reference;
    s_emblem_info m_emblem_info;
    argb_color m_primary_color;
    argb_color m_secondary_color;
    argb_color m_background_color;
    bool m_foreground_visible;
    bool m_background_visible;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline void c_emblem_widget::get_bitmap_reference(s_tag_reference * out_bitmap_reference) const
{
    assert_decomp(out_bitmap_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/emblem_widget.h", 37);
    *out_bitmap_reference = m_bitmap_reference;
}

inline long c_emblem_widget::get_foreground_index(void) const
{
    return m_emblem_info.foreground_emblem_index;
}

inline void c_emblem_widget::set_foreground_index(long foreground_index)
{
    m_emblem_info.foreground_emblem_index = static_cast<unsigned char>(foreground_index);
}

inline long c_emblem_widget::get_background_index(void) const
{
    return m_emblem_info.background_emblem_index;
}

inline void c_emblem_widget::set_background_index(long background_index)
{
    m_emblem_info.background_emblem_index = static_cast<unsigned char>(background_index);
}

inline c_flags_no_init<e_emblem_info_flags, unsigned char, 3, s_default_enum_string_resolver> c_emblem_widget::get_emblem_flags(void) const
{
    return m_emblem_info.emblem_info_flags;
}

inline void c_emblem_widget::set_emblem_flags(c_flags_no_init<e_emblem_info_flags, unsigned char, 3, s_default_enum_string_resolver> emblem_flags)
{
    m_emblem_info.emblem_info_flags = emblem_flags;
}

inline argb_color c_emblem_widget::get_primary_color(void) const
{
    return m_primary_color;
}

inline void c_emblem_widget::set_primary_color(argb_color primary_color)
{
    m_primary_color = primary_color;
}

inline argb_color c_emblem_widget::get_secondary_color(void) const
{
    return m_secondary_color;
}

inline void c_emblem_widget::set_secondary_color(argb_color secondary_color)
{
    m_secondary_color = secondary_color;
}

inline argb_color c_emblem_widget::get_background_color(void) const
{
    return m_background_color;
}

inline void c_emblem_widget::set_background_color(argb_color background_color)
{
    m_background_color = background_color;
}

inline s_emblem_info const * c_emblem_widget::get_emblem_info(void) const
{
    return &m_emblem_info;
}

inline bool c_emblem_widget::get_foreground_visible(void) const
{
    return m_foreground_visible;
}

inline void c_emblem_widget::set_foreground_visible(bool visible)
{
    m_foreground_visible = visible;
}

inline bool c_emblem_widget::get_background_visible(void) const
{
    return m_background_visible;
}

inline void c_emblem_widget::set_background_visible(bool visible)
{
    m_background_visible = visible;
}

#endif // __EMBLEM_WIDGET_H__

