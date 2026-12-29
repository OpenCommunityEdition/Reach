/* ---------- headers */

#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__

#include "interfacelib\explicit_shader_component.h"
#include "interfacelib\cui_argb_color_property.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_render_buffer.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"

#include <string.h>

/* ---------- constants */

enum
{
    k_explicit_shader_component_type_name = 0x00100050,
    k_explicit_shader_component_category = 13,

    k_explicit_shader_property_shader_name = 0x000E05A7,
    k_explicit_shader_property_additional_bitmap_sequence_index = 0x000E0599,
    k_explicit_shader_property_additional_bitmap_frame_index = 0x000E05D7,

    k_explicit_shader_name_0 = 0x000C0000,
    k_explicit_shader_name_1 = 0x000C0001,
    k_explicit_shader_name_2 = 0x000C0002,
    k_explicit_shader_name_3 = 0x000C0003,
    k_explicit_shader_name_4 = 0x000C0004,

    k_explicit_shader_param_color_0 = 0x000E05A8,
    k_explicit_shader_param_color_1 = 0x000E05A9,
    k_explicit_shader_param_color_2 = 0x000E05A0,
    k_explicit_shader_param_color_3 = 0x000E05A1,

    k_explicit_shader_param_real_133_0 = 0x000E05A3,
    k_explicit_shader_param_real_133_1 = 0x000E05A6,
    k_explicit_shader_param_real_133_2 = 0x000E05A5,
    k_explicit_shader_param_real_133_3 = 0x000E05A4,

    k_explicit_shader_param_real_135_0 = 0x000E059D,
    k_explicit_shader_param_real_135_1 = 0x000E059E,
    k_explicit_shader_param_real_135_2 = 0x000E059F,

    k_explicit_shader_param_bitmap_0 = 0x000E05A2,

    k_explicit_shader_color_register_base = 30,
    k_explicit_shader_real_register_base = 36,
};

/* ---------- definitions */

/* ---------- prototypes */

extern bool cui_render_get_bitmap_texture_ref_and_data(
    long bitmap_index,
    long sequence_index,
    long frame_index,
    c_rasterizer_texture_ref * texture_ref,
    bitmap_data const ** out_bitmap_data);

extern float cui_property_value_get_real(s_cui_property_value const * property_value);

/* ---------- globals */

static c_cui_string_id_property_enum_table::s_entry const k_shader_name_enum_table_entries[] =
{
    { k_explicit_shader_name_0 },
    { k_explicit_shader_name_1 },
    { k_explicit_shader_name_2 },
    { k_explicit_shader_name_3 },
    { k_explicit_shader_name_4 },
};

static c_cui_string_id_property_enum_table g_shader_name_enum_table(
    k_shader_name_enum_table_entries,
    sizeof(k_shader_name_enum_table_entries) / sizeof(k_shader_name_enum_table_entries[0]));

static s_cui_object_property_table_entry g_explicit_shader_component_properties[] =
{
    {
        { k_explicit_shader_property_shader_name, _cui_property_type_string_id, 3, &g_shader_name_enum_table },
        NULL,
        cui_get_scalar_property_by_return_value<c_explicit_shader_component, c_cui_string_id, &c_explicit_shader_component::get_shader_name>,
        cui_try_set_scalar_property_by_value<c_explicit_shader_component, c_cui_string_id, &c_explicit_shader_component::set_shader_name>,
    },
    {
        { k_explicit_shader_property_additional_bitmap_sequence_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_explicit_shader_component, long, &c_explicit_shader_component::get_additional_bitmap_sequence_index>,
        cui_set_scalar_property_by_value<c_explicit_shader_component, long, &c_explicit_shader_component::set_additional_bitmap_sequence_index>,
    },
    {
        { k_explicit_shader_property_additional_bitmap_frame_index, _cui_property_type_long, 3, NULL },
        NULL,
        cui_get_scalar_property_by_return_value<c_explicit_shader_component, long, &c_explicit_shader_component::get_additional_bitmap_frame_index>,
        cui_set_scalar_property_by_value<c_explicit_shader_component, long, &c_explicit_shader_component::set_additional_bitmap_frame_index>,
    },
};

template<>
s_cui_component_description const c_cui_class_component_description<c_explicit_shader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_shader_base_component>::get()),
    k_explicit_shader_component_type_name,
    k_explicit_shader_component_category,
    cui_component_create<c_explicit_shader_component>,
    cui_component_clone<c_explicit_shader_component>,
    cui_component_destroy,
};

template<>
c_cui_object_property_table c_cui_class_property_table<c_explicit_shader_component>::g_instance(
    g_explicit_shader_component_properties,
    sizeof(g_explicit_shader_component_properties) / sizeof(g_explicit_shader_component_properties[0]));

/* ---------- public code */

c_explicit_shader_component::c_explicit_shader_component(void) :
    c_shader_base_component(
        c_cui_class_component_description<c_explicit_shader_component>::get(),
        c_cui_class_property_table<c_explicit_shader_component>::get_instance()),
    m_shader_name(NONE),
    m_shader_property_count(0),
    m_additional_bitmap_sequence_index(0),
    m_additional_bitmap_frame_index(0)
{
}

bool c_explicit_shader_component::set_shader_name(c_cui_string_id shader_name)
{
    bool success = false;
    m_shader_name = shader_name;
    m_shader_property_count = 0;

    switch (get_shader_index())
    {
    case 133:
        make_shader_property(m_shader_property_count++, 0, k_explicit_shader_param_real_133_0, _cui_property_type_real, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 1, k_explicit_shader_param_real_133_1, _cui_property_type_real, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 2, k_explicit_shader_param_real_133_2, _cui_property_type_real, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 3, k_explicit_shader_param_real_133_3, _cui_property_type_real, NULL, 0, NULL, NULL);
        success = true;
        break;

    case 135:
        make_shader_property(m_shader_property_count++, 0, k_explicit_shader_param_real_135_0, _cui_property_type_real, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 1, k_explicit_shader_param_real_135_1, _cui_property_type_real, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 2, k_explicit_shader_param_real_135_2, _cui_property_type_real, NULL, 0, NULL, NULL);
        success = true;
        break;

    case 134:
        make_shader_property(m_shader_property_count++, 0, k_explicit_shader_param_color_0, _cui_property_type_argb_color, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 1, k_explicit_shader_param_color_1, _cui_property_type_argb_color, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 2, k_explicit_shader_param_color_2, _cui_property_type_argb_color, NULL, 0, NULL, NULL);
        make_shader_property(m_shader_property_count++, 3, k_explicit_shader_param_color_3, _cui_property_type_argb_color, NULL, 0, NULL, NULL);
        success = true;
        break;

    case 136:
    case 162:
        make_shader_property(m_shader_property_count++, 0, k_explicit_shader_param_bitmap_0, _cui_property_type_tag_reference, NULL, 0, NULL, NULL);
        success = true;
        break;
    }

    return success;
}

c_cui_string_id c_explicit_shader_component::get_shader_name(void) const
{
    return c_cui_string_id(m_shader_name);
}

long c_explicit_shader_component::get_shader_index(void) const
{
    long shader_index = NONE;
    switch (m_shader_name)
    {
    case k_explicit_shader_name_0:
        shader_index = 133;
        break;
    case k_explicit_shader_name_1:
        shader_index = 135;
        break;
    case k_explicit_shader_name_2:
        shader_index = 134;
        break;
    case k_explicit_shader_name_3:
        shader_index = 136;
        break;
    case k_explicit_shader_name_4:
        shader_index = 162;
        break;
    }
    return shader_index;
}

c_rasterizer_texture_ref c_explicit_shader_component::get_additional_texture_ref(void) const
{
    c_rasterizer_texture_ref result;
    for (long property_index = 0; property_index < m_shader_property_count; ++property_index)
    {
        s_shader_property const * shader_property = &m_shader_properties[property_index];
        {
            long register_index = shader_property->register_index;
            if (register_index >= 0 && static_cast<unsigned long>(register_index) < k_maximum_explicit_shader_properties &&
                shader_property->description.type == _cui_property_type_tag_reference &&
                shader_property->value.type == _cui_property_type_tag_reference)
            {
                s_tag_reference tag_reference;
                cui_property_value_get_tag_reference(&shader_property->value, &tag_reference);
                c_rasterizer_texture_ref texture_ref;
                if (cui_render_get_bitmap_texture_ref_and_data(
                        tag_reference.index,
                        m_additional_bitmap_sequence_index,
                        m_additional_bitmap_frame_index,
                        &texture_ref,
                        NULL))
                {
                    result = texture_ref;
                }
                break;
            }
        }
    }
    return result;
}

void c_explicit_shader_component::get_outputs(
    c_static_sized_dynamic_array<s_cui_render_explicit_shader_constant, k_maximum_explicit_shader_properties> * outputs) const
{
    outputs->clear();
    for (long property_index = 0; property_index < m_shader_property_count; ++property_index)
    {
        s_shader_property const * shader_property = &m_shader_properties[property_index];
        {
            long register_index = shader_property->register_index;
            if (register_index >= 0 && static_cast<unsigned long>(register_index) < k_maximum_explicit_shader_properties)
            {
                if (shader_property->description.type == _cui_property_type_argb_color &&
                    shader_property->value.type == _cui_property_type_argb_color)
                {
                    argb_color color;
                    cui_property_value_get_argb_color(&shader_property->value, &color);
                    s_explicit_shader_constant_layout * constant = reinterpret_cast<s_explicit_shader_constant_layout *>(&outputs->add_element());
                    constant->register_index = register_index + k_explicit_shader_color_register_base;
                    {
                        vector4d value;
                        value.i = color.red;
                        value.j = color.green;
                        value.k = color.blue;
                        value.l = color.alpha;
                        constant->value = value;
                    }
                }
                else if (shader_property->description.type == _cui_property_type_real &&
                    shader_property->value.type == _cui_property_type_real)
                {
                    float real_value = cui_property_value_get_real(&shader_property->value);
                    s_explicit_shader_constant_layout * constant = reinterpret_cast<s_explicit_shader_constant_layout *>(&outputs->add_element());
                    constant->register_index = register_index + k_explicit_shader_real_register_base;
                    {
                        vector4d value;
                        value.i = real_value;
                        value.j = 0.0f;
                        value.k = 0.0f;
                        value.l = 0.0f;
                        constant->value = value;
                    }
                }
            }
        }
    }
}

long c_explicit_shader_component::get_additional_bitmap_sequence_index(void) const
{
    return m_additional_bitmap_sequence_index;
}

void c_explicit_shader_component::set_additional_bitmap_sequence_index(long sequence_index)
{
    m_additional_bitmap_sequence_index = sequence_index;
}

long c_explicit_shader_component::get_additional_bitmap_frame_index(void) const
{
    return m_additional_bitmap_frame_index;
}

void c_explicit_shader_component::set_additional_bitmap_frame_index(long frame_index)
{
    m_additional_bitmap_frame_index = frame_index;
}

long c_explicit_shader_component::do_get_property_count(void) const
{
    long property_count = c_cui_object_component::do_get_property_count();
    property_count += m_shader_property_count;
    return property_count;
}

long c_explicit_shader_component::do_get_property_index(long property_id) const
{
    long result = c_cui_object_component::do_get_property_index(property_id);
    if (result == NONE)
    {
        long base_count = c_cui_object_component::do_get_property_count();
        for (long property_index = 0; property_index < m_shader_property_count; ++property_index)
        {
            if (m_shader_properties[property_index].description.name == property_id)
            {
                result = base_count + property_index;
                break;
            }
        }
    }
    return result;
}

bool c_explicit_shader_component::do_get_property_description(long property_index, s_cui_property_description * description) const
{
    bool success = false;
    {
        long base_count = c_cui_object_component::do_get_property_count();
        if (property_index >= 0 && property_index < base_count)
        {
            success = c_cui_object_component::do_get_property_description(property_index, description);
        }
        else if (property_index - base_count >= 0 && property_index - base_count < m_shader_property_count)
        {
            *reinterpret_cast<s_cui_object_property_table_entry::s_description *>(description) =
                m_shader_properties[property_index - base_count].description;
            success = true;
        }
    }
    return success;
}

long c_explicit_shader_component::do_get_property_element_count(long property_index) const
{
    return property_index < get_property_count() ? 1 : 0;
}

bool c_explicit_shader_component::do_get_property(long property_index, long element_index, s_cui_property_value * value) const
{
    bool success = false;
    {
        long base_count = c_cui_object_component::do_get_property_count();
        if (property_index >= 0 && property_index < base_count)
        {
            success = c_cui_object_component::do_get_property(property_index, element_index, value);
        }
        else if (property_index - base_count >= 0 && property_index - base_count < m_shader_property_count)
        {
            *value = m_shader_properties[property_index - base_count].value;
            success = true;
        }
    }
    return success;
}

bool c_explicit_shader_component::do_set_property(long property_index, long element_index, s_cui_property_value const * value)
{
    bool success = false;
    {
        long base_count = c_cui_object_component::do_get_property_count();
        if (property_index >= 0 && property_index < base_count)
        {
            success = c_cui_object_component::do_set_property(property_index, element_index, value);
        }
        else if (property_index - base_count >= 0 && property_index - base_count < m_shader_property_count)
        {
            m_shader_properties[property_index - base_count].value = *value;
            success = true;
        }
    }
    return success;
}

/* ---------- private code */

void c_explicit_shader_component::make_shader_property(
    long property_index,
    long register_index,
    long property_name,
    e_cui_property_type property_type,
    char const * display_name,
    long flags,
    char const * description,
    char const * group_name)
{
    s_shader_property * shader_property = &m_shader_properties[property_index];
    memset(shader_property, 0, sizeof(*shader_property));
    shader_property->description.name = property_name;
    shader_property->description.type = property_type;
    shader_property->description.flags = 1;
    shader_property->register_index = register_index;
    if (property_type == _cui_property_type_tag_reference)
    {
        tag_reference_initialize(&shader_property->value.tag_reference_value);
    }
    m_shader_properties[property_index].value.type = property_type;
}
