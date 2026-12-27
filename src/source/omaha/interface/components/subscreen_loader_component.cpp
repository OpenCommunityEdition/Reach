/* ---------- headers */

#include "omaha\interface\components\subscreen_loader_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\interface\cui\properties\cui_tag_reference_property.h"
#include "omaha\interface\widgets\subscreen_widget.h"

#define k_subscreen_loader_component_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\subscreen_loader_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_subscreen_loader_component_properties[] =
{
    {
        { 0x000E0569, _cui_property_type_tag_reference, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_loader_component, s_tag_reference const *, &c_subscreen_loader_component::get_screen_reference>,
        cui_try_set_scalar_property_by_const_pointer<c_subscreen_loader_component, s_tag_reference, &c_subscreen_loader_component::set_screen_reference>,
    },
    {
        { 0x000E064E, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_loader_component, c_cui_string_id, &c_subscreen_loader_component::get_transition_in_animation_name>,
        cui_set_scalar_property_by_value<c_subscreen_loader_component, c_cui_string_id, &c_subscreen_loader_component::set_transition_in_animation_name>,
    },
    {
        { 0x000E00EE, _cui_property_type_bool, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_loader_component, bool, &c_subscreen_loader_component::get_close_screen>,
        cui_set_scalar_property_by_value<c_subscreen_loader_component, bool, &c_subscreen_loader_component::set_close_screen>,
    },
    {
        { 0x000E064F, _cui_property_type_string_id, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_loader_component, c_cui_string_id, &c_subscreen_loader_component::get_transition_out_animation_name>,
        cui_set_scalar_property_by_value<c_subscreen_loader_component, c_cui_string_id, &c_subscreen_loader_component::set_transition_out_animation_name>,
    },
    {
        { 0x000E0568, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_subscreen_loader_component, c_screen_pipe_component *, &c_subscreen_loader_component::get_screen_pipe>,
        cui_set_scalar_property_by_value<c_subscreen_loader_component, c_screen_pipe_component *, &c_subscreen_loader_component::set_screen_pipe>,
    },
};

s_cui_component_description const c_cui_class_component_description<c_subscreen_loader_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_event_handler_component>::get()),
    0x00100155,
    0x0000000D,
    cui_component_create<c_subscreen_loader_component>,
    cui_component_clone<c_subscreen_loader_component>,
    cui_component_destroy,
};

c_cui_object_property_table c_cui_class_property_table<c_subscreen_loader_component>::g_instance(
    c_cui_class_property_table<c_event_handler_component>::get_instance(),
    g_subscreen_loader_component_properties,
    sizeof(g_subscreen_loader_component_properties) / sizeof(g_subscreen_loader_component_properties[0]));

/* ---------- public code */

c_subscreen_loader_component::c_subscreen_loader_component(void) :
    c_event_handler_component(c_cui_class_component_description<c_subscreen_loader_component>::get(), c_cui_class_property_table<c_subscreen_loader_component>::get_instance()),
    m_transition_in_animation_name(0x000A000A),
    m_close_screen(true),
    m_transition_out_animation_name(-1),
    m_screen_pipe(0)
{
    tag_reference_initialize(&m_screen_reference);
}

bool c_subscreen_loader_component::set_screen_reference(s_tag_reference const * screen_reference)
{
    assert_decomp(screen_reference, k_subscreen_loader_component_file, 129);
    bool success = false;
    if (cui_tag_reference_property_valid(get_name(), "c_subscreen_loader_component::set_screen_reference", screen_reference, 'cusc'))
    {
        m_screen_reference = *screen_reference;
        success = true;
    }
    return success;
}

/* ---------- protected code */

void c_subscreen_loader_component::do_handle_event(c_cui_update_context * update_context, c_event_component * event_component)
{
    if (m_screen_reference.index != NONE)
    {
        c_subscreen_widget * subscreen = static_cast<c_subscreen_widget *>(cui_component_get_ancestor_of_type(this, c_cui_class_component_description<c_subscreen_widget>::get()->name));
        if (subscreen != 0)
        {
            long transition_out_animation_name = m_transition_out_animation_name;
            if (transition_out_animation_name == 0 || transition_out_animation_name == -1)
            {
                transition_out_animation_name = subscreen->get_transition_out_animation_name();
            }
            if (m_close_screen)
            {
                subscreen->close_subscreen(transition_out_animation_name);
            }
            subscreen->load_subscreen(update_context, &m_screen_reference, m_transition_in_animation_name, m_screen_pipe);
        }
    }
}

/* ---------- private code */
