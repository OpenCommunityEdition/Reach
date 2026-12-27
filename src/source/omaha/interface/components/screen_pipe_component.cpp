/* ---------- headers */

#include "omaha\interface\cui\properties\cui_component_ptr_property.h"
#include "omaha\interface\components\screen_pipe_component.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\cui\cui_binding_scope.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\interface\cui\cui_update_context.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"

#define k_screen_pipe_component_file "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\screen_pipe_component.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static s_cui_object_property_table_entry g_screen_pipe_component_properties[] =
{
    {
        0x000E00F0,
        _cui_property_type_bool,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<c_screen_pipe_component, bool, &c_screen_pipe_component::get_close_screen_on_disconnect>,
        cui_set_scalar_property_by_value<c_screen_pipe_component, bool, &c_screen_pipe_component::set_close_screen_on_disconnect>,
    }
};

c_cui_object_property_table c_cui_class_property_table<c_screen_pipe_component>::g_instance(
    g_screen_pipe_component_properties,
    sizeof(g_screen_pipe_component_properties) / sizeof(g_screen_pipe_component_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_screen_pipe_component>::g_instance =
{
    0,
    0x0010012B,
    0x0000000D,
    0,
    0,
    cui_component_destroy,
};

static s_cui_object_property_table_entry g_screen_pipe_client_component_properties[] =
{
    {
        0x000E0568,
        _cui_property_type_component_ptr,
        3,
        0,
        0,
        cui_get_scalar_property_by_return_value<c_screen_pipe_client_component, c_screen_pipe_component *, &c_screen_pipe_client_component::get_pipe_component>,
        cui_set_scalar_property_by_value<c_screen_pipe_client_component, c_screen_pipe_component *, &c_screen_pipe_client_component::set_pipe_component>,
    }
};

c_cui_object_property_table c_cui_class_property_table<c_screen_pipe_client_component>::g_instance(
    g_screen_pipe_client_component_properties,
    sizeof(g_screen_pipe_client_component_properties) / sizeof(g_screen_pipe_client_component_properties[0]));

s_cui_component_description const c_cui_class_component_description<c_screen_pipe_client_component>::g_instance =
{
    0,
    0x0010012C,
    0x0000000D,
    cui_component_create<c_screen_pipe_client_component>,
    cui_component_clone<c_screen_pipe_client_component>,
    cui_component_destroy,
};

/* ---------- public code */

bool c_screen_pipe_component::connect(c_screen_pipe_component * left_pipe_component, c_screen_pipe_component * right_pipe_component)
{
    assert_decomp(left_pipe_component, k_screen_pipe_component_file, 85);
    assert_decomp(right_pipe_component, k_screen_pipe_component_file, 86);
    return c_cui_screen_pipe_endpoint::connect(&left_pipe_component->m_endpoint, &right_pipe_component->m_endpoint);
}

bool c_screen_pipe_component::connect(c_screen_pipe_component * pipe_component, c_cui_screen_widget * screen)
{
    assert_decomp(pipe_component, k_screen_pipe_component_file, 95);
    assert_decomp(screen, k_screen_pipe_component_file, 96);
    c_cui_binding_context * binding_context = screen->get_binding_scope()->get_binding_context();
    bool result = false;
    if (binding_context != 0)
    {
        c_screen_pipe_component * target_pipe_component = cui_dynamic_cast<c_screen_pipe_component *>(binding_context->find_component_by_name(pipe_component->get_name()));
        if (target_pipe_component != 0 && cui_component_is_type(target_pipe_component, pipe_component->get_description()->name))
        {
            result = connect(pipe_component, target_pipe_component);
        }
    }
    return result;
}

c_screen_pipe_component::c_screen_pipe_component(void) :
    c_cui_object_component(c_cui_class_component_description<c_screen_pipe_component>::get(), c_cui_class_property_table<c_screen_pipe_component>::get_instance()),
    m_endpoint(),
    m_was_connected(false),
    m_close_screen_on_disconnect(false)
{
}

c_screen_pipe_component::c_screen_pipe_component(s_cui_component_description const * description, c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_endpoint(),
    m_was_connected(false),
    m_close_screen_on_disconnect(false)
{
}

bool c_screen_pipe_component::create_and_connect_pipe(void)
{
    c_cui_screen_pipe * pipe = do_create_pipe();
    bool result = false;
    if (pipe != 0)
    {
        m_endpoint.connect(pipe);
        result = true;
    }
    else
    {
        generate_event(_event_error, "cui:screen_pipe_component: failed to create pipe");
    }
    return result;
}

void c_screen_pipe_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    if (!is_initialized() && !m_endpoint.is_open())
    {
        create_and_connect_pipe();
    }
    bool connected = m_endpoint.is_connected();
    if (connected != m_was_connected)
    {
        if (m_was_connected && m_close_screen_on_disconnect)
        {
            update_context->close_screen();
        }
        m_was_connected = connected;
    }
}

c_screen_pipe_client_component::c_screen_pipe_client_component(void) :
    c_cui_object_component(c_cui_class_component_description<c_screen_pipe_client_component>::get(), c_cui_class_property_table<c_screen_pipe_client_component>::get_instance()),
    m_pipe_component(0)
{
}

c_screen_pipe_client_component::c_screen_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table),
    m_pipe_component(0)
{
}

void c_screen_pipe_client_component::set_pipe_component(c_screen_pipe_component * pipe_component)
{
    m_pipe_component = pipe_component;
}

/* ---------- private code */
