#pragma once
#ifndef __USER_IMAGE_WIDGET_H__
#define __USER_IMAGE_WIDGET_H__

/* ---------- headers */

#include "omaha\game\player_configuration.h"
#include "omaha\interface\cui\cui_widget.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\custom_bitmaps\custom_bitmap_manager.h"

/* ---------- constants */

/* ---------- definitions */

class c_user_image_widget :
    public c_cui_widget
{
public:
    c_user_image_widget(void);
    c_user_image_widget(c_user_image_widget const & other);

    bool allocate_image(void);
    c_cui_string_id get_spartan_biped_name_override(void) const;
    void set_spartan_biped_name_override(c_cui_string_id spartan_biped_name_override);
    c_cui_string_id get_initial_view_name(void) const;
    void set_initial_view_name(c_cui_string_id initial_view_name);
    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * player_configuration);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;

private:
    long m_spartan_biped_name_override;            // +0xCC
    long m_initial_view_name;                      // +0xD0
    s_player_configuration m_player_configuration; // +0xD8
    c_custom_bitmap_ptr m_bitmap;                  // +0x1C0
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __USER_IMAGE_WIDGET_H__

