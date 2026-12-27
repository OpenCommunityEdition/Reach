/* ---------- headers */

#include "omaha\interface\widgets\on_demand_bitmap_widget.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\bitmaps\bitmap_group.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\animation\cui_component_animation.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\rasterizer\rasterizer_textures.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\widgets\\on_demand_bitmap_widget.cpp"

/* ---------- constants */

enum
{
    k_on_demand_bitmap_widget_type_name = 0x001000D7,
    k_on_demand_bitmap_widget_type_id = 14,
    k_on_demand_bitmap_loaded_animation_name = 0x000A0012,
};

/* ---------- definitions */

/* ---------- prototypes */

static long const get_bitmap_index(long bitmap_group_index, long sequence_index, long frame_index);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_on_demand_bitmap_widget>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_bitmap_widget>::get()),
    k_on_demand_bitmap_widget_type_name,
    k_on_demand_bitmap_widget_type_id,
    cui_component_create<c_on_demand_bitmap_widget>,
    cui_component_clone<c_on_demand_bitmap_widget>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_on_demand_bitmap_widget>::g_instance(
    c_cui_class_property_table<c_bitmap_widget>::get_instance(),
    0,
    0);

/* ---------- public code */

c_on_demand_bitmap_widget::c_predicted_resource::c_predicted_resource(c_ui_predicted_resource::t_urgency_flags urgency_mask) :
    c_ui_predicted_resource(urgency_mask),
    m_widget(0)
{
}

void c_on_demand_bitmap_widget::c_predicted_resource::set_widget(c_on_demand_bitmap_widget * widget)
{
    m_widget = widget;
}

c_on_demand_bitmap_widget::c_on_demand_bitmap_widget(void) :
    c_bitmap_widget(
        c_cui_class_component_description<c_on_demand_bitmap_widget>::get(),
        c_cui_class_property_table<c_on_demand_bitmap_widget>::get_instance(),
        0),
    m_predicted_resource(c_ui_predicted_resource::k_immediate_urgency_mask)
{
    m_predicted_resource.set_widget(this);
}

c_on_demand_bitmap_widget::c_on_demand_bitmap_widget(c_on_demand_bitmap_widget const & other) :
    c_bitmap_widget(other),
    m_predicted_resource(c_ui_predicted_resource::k_immediate_urgency_mask)
{
    m_predicted_resource.set_widget(this);
}

/* ---------- private code */

void c_on_demand_bitmap_widget::c_predicted_resource::do_predict(c_user_interface_bitmap_collector * collector)
{
    if (m_widget != 0)
    {
        long sequence = m_widget->get_sequence_index();
        long frame_index = m_widget->get_sprite_frame();
        s_tag_reference bitmap_reference;
        m_widget->get_bitmap_reference(&bitmap_reference);
        if (bitmap_reference.index != NONE && sequence != NONE && frame_index != NONE)
        {
            long bitmap_index = get_bitmap_index(bitmap_reference.index, sequence, frame_index);
            if (bitmap_index != NONE)
            {
                collector->add_bitmap(bitmap_reference.index, bitmap_index);
            }
        }
    }
}

void c_on_demand_bitmap_widget::do_update(c_cui_update_context * update_context)
{
    if (animation_enabled())
    {
        long sequence = get_sequence_index();
        long frame_index = get_sprite_frame();
        s_tag_reference bitmap_reference;
        get_bitmap_reference(&bitmap_reference);
        if (bitmap_reference.index != NONE && sequence != NONE && frame_index != NONE)
        {
            long bitmap_index = get_bitmap_index(bitmap_reference.index, sequence, frame_index);
            c_rasterizer_texture_ref texture_ref;
            if (bitmap_index != NONE)
            {
                if (bitmap_group_try_to_get_on_demand_bitmap_hardware_format(bitmap_reference.index, bitmap_index, &texture_ref))
                {
                    cui_component_start_animation(this, k_on_demand_bitmap_loaded_animation_name, false, false, false);
                }
                else
                {
                    cui_component_stop_animation(this, k_on_demand_bitmap_loaded_animation_name, false);
                }
            }
        }
    }

    c_bitmap_widget::do_update(update_context);
}

static long const get_bitmap_index(long bitmap_group_index, long sequence_index, long frame_index)
{
#line 131
    assert_tag_debug_untracked_jul_11_2011(131, bitmap_group_index != NONE);
#line 132
    assert_tag_debug_untracked_jul_11_2011(132, sequence_index >= 0);
#line 133
    assert_tag_debug_untracked_jul_11_2011(133, frame_index >= 0);

    bitmap_group * group = static_cast<bitmap_group *>(tag_get(BITMAP_GROUP_TAG, bitmap_group_index));
    long bitmap_index = NONE;
    if (group != 0)
    {
        if (group->sequences.count > 0)
        {
            if (sequence_index >= 0 && sequence_index < group->sequences.count)
            {
                bitmap_group_sequence * sequence = static_cast<bitmap_group_sequence *>(
                    tag_block_get_element_with_size(&group->sequences, sequence_index, sizeof(bitmap_group_sequence)));
                if (frame_index >= 0 && frame_index < sequence->sprites.count)
                {
                    bitmap_index = bitmap_group_get_bitmap_index_from_sequence(
                        bitmap_group_index,
                        static_cast<short>(sequence_index),
                        static_cast<short>(frame_index));
                }
            }
        }
        else if (frame_index >= 0 && frame_index < group->bitmaps.count)
        {
            bitmap_index = frame_index;
        }
    }

    return bitmap_index;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
