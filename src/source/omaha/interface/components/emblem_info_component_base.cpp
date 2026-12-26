/* ---------- headers */

#include "omaha\interface\components\emblem_info_component_base.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\game\player_control.h"

#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\emblem_info_component_base.cpp"

/* ---------- public code */

c_emblem_info_component_base::c_emblem_info_component_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table)
{
    memset(&m_emblem_info, 0, sizeof(m_emblem_info));
}

s_emblem_info c_emblem_info_component_base::get_emblem_info(void) const
{
    return m_emblem_info;
}

void c_emblem_info_component_base::set_emblem_info(s_emblem_info const & emblem_info)
{
    memcpy(&m_emblem_info, &emblem_info, sizeof(m_emblem_info));
}

void c_emblem_info_component_base::get_primary_emblem_color(argb_color * out_color) const
{
    assert_tag_debug_untracked_jul_11_2011(54, out_color);
    *out_color = player_emblem_get_argb_color(m_emblem_info.primary_color_index);
}

c_emblem_player_color_index c_emblem_info_component_base::get_primary_emblem_color_index(void) const
{
    return m_emblem_info.primary_color_index;
}

void c_emblem_info_component_base::set_primary_emblem_color_index(c_emblem_player_color_index color_index)
{
    m_emblem_info.primary_color_index = color_index;
}

void c_emblem_info_component_base::get_secondary_emblem_color(argb_color * out_color) const
{
    assert_tag_debug_untracked_jul_11_2011(75, out_color);
    *out_color = player_emblem_get_argb_color(m_emblem_info.secondary_color_index);
}

c_emblem_player_color_index c_emblem_info_component_base::get_secondary_emblem_color_index(void) const
{
    return m_emblem_info.secondary_color_index;
}

void c_emblem_info_component_base::set_secondary_emblem_color_index(c_emblem_player_color_index color_index)
{
    m_emblem_info.secondary_color_index = color_index;
}

void c_emblem_info_component_base::get_background_emblem_color(argb_color * out_color) const
{
    assert_tag_debug_untracked_jul_11_2011(96, out_color);
    *out_color = player_emblem_get_argb_color(m_emblem_info.background_color_index);
}

c_emblem_player_color_index c_emblem_info_component_base::get_background_emblem_color_index(void) const
{
    return m_emblem_info.background_color_index;
}

void c_emblem_info_component_base::set_background_emblem_color_index(c_emblem_player_color_index color_index)
{
    m_emblem_info.background_color_index = color_index;
}

c_emblem_info_flags c_emblem_info_component_base::get_emblem_flags(void) const
{
    return m_emblem_info.emblem_info_flags;
}

void c_emblem_info_component_base::set_emblem_flags(c_emblem_info_flags flags)
{
    m_emblem_info.emblem_info_flags = flags;
}

long c_emblem_info_component_base::get_foreground_emblem_index(void) const
{
    return m_emblem_info.foreground_emblem_index;
}

void c_emblem_info_component_base::set_foreground_emblem_index(long index)
{
    m_emblem_info.foreground_emblem_index = static_cast<unsigned char>(index);
}

long c_emblem_info_component_base::get_background_emblem_index(void) const
{
    return m_emblem_info.background_emblem_index;
}

void c_emblem_info_component_base::set_background_emblem_index(long index)
{
    m_emblem_info.background_emblem_index = static_cast<unsigned char>(index);
}

bool c_emblem_info_component_base::get_foreground_toggle(void) const
{
    return m_emblem_info.emblem_info_flags.test(_emblem_info_flag_alternate_foreground_channel_off);
}

void c_emblem_info_component_base::set_foreground_toggle(bool enabled)
{
    m_emblem_info.emblem_info_flags.set(_emblem_info_flag_alternate_foreground_channel_off, enabled);
}

bool c_emblem_info_component_base::get_flip_foreground(void) const
{
    return m_emblem_info.emblem_info_flags.test(_emblem_info_flag_flip_foreground);
}

void c_emblem_info_component_base::set_flip_foreground(bool enabled)
{
    m_emblem_info.emblem_info_flags.set(_emblem_info_flag_flip_foreground, enabled);
}

bool c_emblem_info_component_base::get_flip_background(void) const
{
    return m_emblem_info.emblem_info_flags.test(_emblem_info_flag_flip_background);
}

void c_emblem_info_component_base::set_flip_background(bool enabled)
{
    m_emblem_info.emblem_info_flags.set(_emblem_info_flag_flip_background, enabled);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
