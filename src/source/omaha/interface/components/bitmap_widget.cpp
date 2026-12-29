/* ---------- headers */

#include "omaha\interface\components\bitmap_widget.h"

#include "interfacelib\explicit_shader_component.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\animation\cui_property_animator.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_render.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\cui_render_context.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

enum
{
    k_bitmap_widget_type_name = 0x00100012,
    k_bitmap_widget_type_category = 10,

    k_bitmap_widget_flag_flip_x = 10,
    k_bitmap_widget_flag_flip_y = 11,

    k_bitmap_widget_property_bitmap_reference = 0x000E004C,
    k_bitmap_widget_property_sequence_index = 0x000E0599,
    k_bitmap_widget_property_sprite_frame = 0x000E05D7,
    k_bitmap_widget_property_flip_x = 0x000E0049,
    k_bitmap_widget_property_flip_y = 0x000E004A,

    k_explicit_shader_component_type_name = 0x00100050,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
s_cui_component_description const c_cui_class_component_description<c_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_bitmap_widget_base>::get()),
    k_bitmap_widget_type_name,
    k_bitmap_widget_type_category,
    cui_component_create<c_bitmap_widget>,
    cui_component_clone<c_bitmap_widget>,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_bitmap_widget_properties[] =
{
    {
        {
            k_bitmap_widget_property_bitmap_reference,
            _cui_property_type_tag_reference,
            3,
            0,
        },
        0,
        cui_get_scalar_property_by_out_pointer<
            c_bitmap_widget,
            s_tag_reference,
            &c_bitmap_widget::get_bitmap_reference>,
        cui_try_set_scalar_property_by_const_pointer<
            c_bitmap_widget,
            s_tag_reference,
            &c_bitmap_widget::set_bitmap_reference>,
    },
    {
        {
            k_bitmap_widget_property_sequence_index,
            _cui_property_type_long,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget,
            long,
            &c_bitmap_widget::get_sequence_index>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget,
            long,
            &c_bitmap_widget::set_sequence_index>,
    },
    {
        {
            k_bitmap_widget_property_sprite_frame,
            _cui_property_type_long,
            11,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget,
            long,
            &c_bitmap_widget::get_sprite_frame>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget,
            long,
            &c_bitmap_widget::set_sprite_frame>,
    },
    {
        {
            k_bitmap_widget_property_flip_x,
            _cui_property_type_bool,
            1,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget,
            bool,
            &c_bitmap_widget::get_flip_x>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget,
            bool,
            &c_bitmap_widget::set_flip_x>,
    },
    {
        {
            k_bitmap_widget_property_flip_y,
            _cui_property_type_bool,
            1,
            0,
        },
        0,
        cui_get_scalar_property_by_return_value<
            c_bitmap_widget,
            bool,
            &c_bitmap_widget::get_flip_y>,
        cui_set_scalar_property_by_value<
            c_bitmap_widget,
            bool,
            &c_bitmap_widget::set_flip_y>,
    },
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_bitmap_widget_base>::get_instance(),
    g_bitmap_widget_properties,
    5);

/* ---------- public code */

c_bitmap_widget::c_bitmap_widget(void) :
    c_bitmap_widget_base(
        c_cui_class_component_description<c_bitmap_widget>::get(),
        c_cui_class_property_table<c_bitmap_widget>::get_instance(),
        0x40),
    m_sequence_index(0),
    m_sprite_frame(0)
{
    cui_tag_reference_initialize(&m_bitmap_reference);
}

c_bitmap_widget::c_bitmap_widget(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table,
    unsigned long flags) :
    c_bitmap_widget_base(description, property_table, flags),
    m_sequence_index(0),
    m_sprite_frame(0)
{
    cui_tag_reference_initialize(&m_bitmap_reference);
}

c_bitmap_widget::c_bitmap_widget(c_bitmap_widget const & other) :
    c_bitmap_widget_base(other),
    m_bitmap_reference(other.m_bitmap_reference),
    m_sequence_index(other.m_sequence_index),
    m_sprite_frame(other.m_sprite_frame)
{
}

bool c_bitmap_widget::set_bitmap_reference(s_tag_reference const * bitmap_reference)
{
    assert_decomp(bitmap_reference, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\bitmap_widget.cpp", 119);

    bool result = false;
    if (cui_tag_reference_property_valid(
            get_name(),
            "c_bitmap_widget::set_bitmap_reference",
            bitmap_reference,
            BITMAP_GROUP_TAG))
    {
        m_bitmap_reference = *bitmap_reference;
        result = true;
    }
    return result;
}

long c_bitmap_widget::get_sequence_index(void) const
{
    return m_sequence_index.get_additive();
}

void c_bitmap_widget::set_sequence_index(long sequence_index)
{
    m_sequence_index.set(sequence_index);
}

long c_bitmap_widget::get_sprite_frame(void) const
{
    return m_sprite_frame.get_additive();
}

void c_bitmap_widget::set_sprite_frame(long sprite_frame)
{
    m_sprite_frame.set(sprite_frame);
}

bool c_bitmap_widget::get_flip_x(void) const
{
    return test_flag(k_bitmap_widget_flag_flip_x);
}

void c_bitmap_widget::set_flip_x(bool flip_x)
{
    set_flag(k_bitmap_widget_flag_flip_x, flip_x);
}

bool c_bitmap_widget::get_flip_y(void) const
{
    return test_flag(k_bitmap_widget_flag_flip_y);
}

void c_bitmap_widget::set_flip_y(bool flip_y)
{
    set_flag(k_bitmap_widget_flag_flip_y, flip_y);
}

/* ---------- private code */

void c_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    c_cui_widget::do_update(update_context);

    c_cui_animation_manager * animation_manager = get_animation_manager();
    if (animation_manager->any_active())
    {
        c_cui_property_animator sequence_index_animator(
            k_bitmap_widget_property_sequence_index,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_sequence_index.get_absolute());
        c_cui_property_animator sprite_frame_animator(
            k_bitmap_widget_property_sprite_frame,
            _cui_property_absolute_composition_relative,
            _cui_property_relative_composition_add,
            m_sprite_frame.get_absolute());

        c_cui_property_animator * animators[2];
        animators[0] = &sequence_index_animator;
        animators[1] = &sprite_frame_animator;

        animation_manager->animate(
            update_context->get_milliseconds(),
            animators,
            NUMBEROF(animators));

        sequence_index_animator.get(&m_sequence_index);
        sprite_frame_animator.get(&m_sprite_frame);
    }
}

void c_bitmap_widget::do_render(c_cui_render_context * render_context) const
{
    render_bitmap(render_context, 0);
}

void c_bitmap_widget::render_bitmap(
    c_cui_render_context * render_context,
    real_rectangle2d const * texture_coordinates) const
{
    long sequence_index = get_sequence_index();
    long sprite_frame = get_sprite_frame();
    c_rasterizer_texture_ref texture_ref;
    real_rectangle2d bounds;
    bitmap_data const * bitmap = 0;

    if (get_mode() == _cui_component_mode_running &&
        m_bitmap_reference.index != NONE &&
        sequence_index != NONE &&
        sprite_frame != NONE &&
        cui_render_get_bitmap_texture_ref_and_data(
            m_bitmap_reference.index,
            sequence_index,
            sprite_frame,
            &texture_ref,
            &bitmap))
    {
        real_rectangle2d const * bounding_rect = bitmap_group_get_bounding_rect_from_sequence(
            m_bitmap_reference.index,
            static_cast<short>(sequence_index),
            static_cast<short>(sprite_frame));

        float sprite_width = 0.0f;
        float sprite_height = 0.0f;
        c_shader_base_component const * custom_shader = get_shader();

        real_rectangle2d tex_coords;
        if (bounding_rect != 0)
        {
            tex_coords = *bounding_rect;
        }
        else if (texture_coordinates != 0)
        {
            tex_coords = *texture_coordinates;
        }
        else
        {
            tex_coords.x0 = 0.0f;
            tex_coords.y0 = 0.0f;
            tex_coords.x1 = 1.0f;
            tex_coords.y1 = 1.0f;
        }

        if (get_flip_x())
        {
            float temp = tex_coords.x0;
            tex_coords.x0 = tex_coords.x1;
            tex_coords.x1 = temp;
        }
        if (get_flip_y())
        {
            float temp = tex_coords.y0;
            tex_coords.y0 = tex_coords.y1;
            tex_coords.y1 = temp;
        }

        sprite_width = bitmap->width * ((tex_coords.x1 - tex_coords.x0) >= 0.0f ? (tex_coords.x1 - tex_coords.x0) : -(tex_coords.x1 - tex_coords.x0));
        sprite_height = bitmap->height * ((tex_coords.y1 - tex_coords.y0) >= 0.0f ? (tex_coords.y1 - tex_coords.y0) : -(tex_coords.y1 - tex_coords.y0));

        adjust_scale_and_aspect(sprite_width, sprite_height, &bounds);

        if (custom_shader == 0)
        {
            render_context->render_textured_quad(
                &bounds,
                global_real_argb_white,
                texture_ref,
                &tex_coords);
        }
        else if (cui_component_is_type(custom_shader, k_explicit_shader_component_type_name))
        {
            c_explicit_shader_component const * explicit_shader = static_cast<c_explicit_shader_component const *>(custom_shader);
            c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, 14> outputs;
            explicit_shader->get_outputs(&outputs);
            render_context->render_explicitly_shaded_quad(
                &bounds,
                global_real_argb_white,
                texture_ref,
                explicit_shader->get_additional_texture_ref(),
                &tex_coords,
                explicit_shader->get_shader_index(),
                &outputs);
        }
    }
}
