#pragma once
#ifndef __PLAYER_MODEL_WIDGET_H__
#define __PLAYER_MODEL_WIDGET_H__

/* ---------- headers */

#include "omaha\math\real_math.h"
#include "interfacelib\bitmap_widget_base.h"
#include "interfacelib\user_interface_player_model_camera.h"
#include "omaha\game\player_configuration.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\math\color_math.h"
#include "omaha\math\function_definitions.h"

/* ---------- constants */

/* ---------- definitions */

struct s_player_model_camera_state;

struct s_cui_player_model_camera_settings_definition
{
    union {
    struct {
    unsigned char m_data[0x5C];
    real m_field_5C;
    };
    struct {
        long name; // 0x00
        real_point3d model_world_position; // 0x04
        real_point3d minimum_world_position; // 0x10
        real_point3d maximum_world_position; // 0x1C
        long viewed_model_marker_name; // 0x28
        real_point3d minimum_camera_offset; // 0x2C
        real_point3d minimum_camera_focal_offset; // 0x38
        real_point3d maximum_camera_offset; // 0x44
        real_point3d maximum_camera_focal_offset; // 0x50
        real initial_zoom; // 0x5C
        real fov; // 0x60
    };
    };
};

struct s_cui_player_model_control_settings_definition;
struct s_cui_player_model_control_settings_definition
{
    long name; // 0x00
    real zoom_speed; // 0x04
    c_function_definition zoom_transition_function; // 0x08
    euler_angles2d initial_rotation; // 0x1C
    euler_angles2d minimum_rotation; // 0x24
    euler_angles2d maximum_rotation; // 0x2C
    real rotation_speed; // 0x34
};

class c_player_model_widget
: public c_bitmap_widget_base
{
public:
    c_player_model_widget(void);
    c_player_model_widget(c_player_model_widget const & other);
    virtual ~c_player_model_widget(void);

    void set_alpha_matte_enabled(bool enabled);
    bool is_alpha_matte_enabled(void) const;

    c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> get_driving_controller_index(void) const;
    void set_driving_controller_index(c_enum<e_controller_index, short, -1, 255, s_default_enum_string_resolver> controller_index);

    s_player_configuration const * get_player_configuration(void) const;
    void set_player_configuration(s_player_configuration const * configuration);

    c_cui_string_id get_spartan_biped_name_override(void) const;
    void set_spartan_biped_name_override(c_cui_string_id name);

    c_cui_string_id get_elite_biped_name_override(void) const;
    void set_elite_biped_name_override(c_cui_string_id name);

    c_cui_string_id get_initial_view_name(void) const;
    void set_initial_view_name(c_cui_string_id name);

    c_cui_string_id get_default_view_name(void) const;
    void set_default_view_name(c_cui_string_id name);

    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver> get_current_purchase_category(void) const;
    void set_current_purchase_category(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count, s_default_enum_string_resolver> category);

    long get_current_base(void) const;
    void set_current_base(long base);

    long get_current_piece(void) const;
    void set_current_piece(long piece);

    bool get_use_player_tint_colors(void) const;
    void set_use_player_tint_colors(bool use_tint_colors);

    void get_player_primary_model_tint_color(argb_color * out_color) const;
    void set_player_primary_model_tint_color(argb_color color);

    void get_player_secondary_model_tint_color(argb_color * out_color) const;
    void set_player_secondary_model_tint_color(argb_color color);

    void get_player_tertiary_model_tint_color(argb_color * out_color) const;
    void set_player_tertiary_model_tint_color(argb_color color);

    void get_player_quaternary_model_tint_color(argb_color * out_color) const;
    void set_player_quaternary_model_tint_color(argb_color color);

    static void get_settings(
        s_cui_player_model_camera_settings_definition const ** out_camera_settings,
        s_cui_player_model_control_settings_definition const ** out_control_settings,
        long camera_name,
        long controls_name,
        long arg5,
        long arg6,
        long arg7);

    static void calculate_camera_orientation(
        s_cui_player_model_camera_settings_definition const * camera_settings,
        s_cui_player_model_control_settings_definition const * control_settings,
        real pitch_or_zoom,
        real yaw,
        long biped_name,
        s_player_model_camera_state * out_camera_state);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;
    virtual bool do_handle_input_event(c_cui_update_context * update_context, c_cui_input_event * input_event);

    void change_yaw(s_cui_player_model_control_settings_definition const * control_settings, real start_yaw, real delta_time, real input_value);
    void change_zoom(s_cui_player_model_control_settings_definition const * control_settings, real start_zoom, real delta_time, real input_value);
    void get_settings(
        s_cui_player_model_camera_settings_definition const ** out_camera_settings,
        s_cui_player_model_control_settings_definition const ** out_control_settings) const;

private:
    s_player_configuration m_player_configuration; // 0x0D0 (208, size 232)
    argb_color m_player_primary_model_tint_color; // 0x1B8 (440)
    argb_color m_player_secondary_model_tint_color; // 0x1C8 (456)
    argb_color m_player_tertiary_model_tint_color; // 0x1D8 (472)
    argb_color m_player_quaternary_model_tint_color; // 0x1E8 (488)
    bool m_use_player_tint_colors; // 0x1F8 (504)
    e_controller_index m_driving_controller_index; // 0x1FC (508)
    long m_spartan_biped_name_override; // 0x200 (512)
    long m_elite_biped_name_override; // 0x204 (516)
    long m_initial_view_name; // 0x208 (520)
    long m_default_view_name; // 0x20C (524)
    real m_yaw; // 0x210 (528)
    real m_zoom; // 0x214 (532)
    long m_last_update_time; // 0x218 (536)
    s_cui_player_model_camera_settings_definition const * m_current_camera_settings; // 0x21C (540)
    bool m_camera_changed; // 0x220 (544)
    bool m_has_player_configuration; // 0x221 (545)
    unsigned long m_flags; // 0x224 (548)
    s_player_model_camera_state m_camera_state; // 0x228 (552, size 60)
    bool m_render_active; // 0x264 (612)
    e_purchase_category m_current_purchase_category; // 0x268 (616)
    long m_current_base; // 0x26C (620)
    long m_current_piece; // 0x270 (624)
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __PLAYER_MODEL_WIDGET_H__
