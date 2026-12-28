#pragma once
#ifndef __CUI_TRANSFORMATION_CONTAINER_WIDGET_H__
#define __CUI_TRANSFORMATION_CONTAINER_WIDGET_H__

/* ---------- headers */

#include "omaha\interface\cui\animation\cui_animated_value.h"
#include "omaha\interface\cui\cui_container_widget.h"
#include "omaha\math\real_math.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_transformation_container_widget :
    public c_cui_container_widget
{
public:
    c_cui_transformation_container_widget(void);
    c_cui_transformation_container_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table);
    c_cui_transformation_container_widget(s_cui_component_description const * description, c_cui_object_property_table * property_table, unsigned long flags);
    c_cui_transformation_container_widget(c_cui_transformation_container_widget const & other);

    float get_pivot_x(void) const;
    void set_pivot_x(float pivot_x);
    float get_pivot_y(void) const;
    void set_pivot_y(float pivot_y);
    float get_pivot_z(void) const;
    void set_pivot_z(float pivot_z);
    float get_angle_x_degrees(void) const;
    void set_angle_x_degrees(float angle_x_degrees);
    float get_angle_y_degrees(void) const;
    void set_angle_y_degrees(float angle_y_degrees);
    float get_angle_z_degrees(void) const;
    void set_angle_z_degrees(float angle_z_degrees);
    float get_depth(void) const;
    void set_depth(float depth);
    bool get_resolve_texture(void) const;
    void set_resolve_texture(bool resolve_texture);
    bool is_orthographic(void) const;
    void set_orthographic(bool orthographic);
    bool get_blur_background(void) const;
    void set_blur_background(bool blur_background);
    float get_horizontal_blur_size(void) const;
    void set_horizontal_blur_size(float horizontal_blur_size);
    float get_vertical_blur_size(void) const;
    void set_vertical_blur_size(float vertical_blur_size);

protected:
    virtual void do_update(c_cui_update_context * update_context);
    virtual void do_render(c_cui_render_context * render_context) const;

private:
    void update_matrix(void);

    real_matrix4x3 m_matrix;
    c_cui_animated_value<float> m_pivot_x;
    c_cui_animated_value<float> m_pivot_y;
    c_cui_animated_value<float> m_pivot_z;
    c_cui_animated_value<float> m_angle_x_degrees;
    c_cui_animated_value<float> m_angle_y_degrees;
    c_cui_animated_value<float> m_angle_z_degrees;
    c_cui_animated_value<float> m_depth;
    c_cui_animated_value<float> m_horizontal_blur_size;
    c_cui_animated_value<float> m_vertical_blur_size;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_TRANSFORMATION_CONTAINER_WIDGET_H__

