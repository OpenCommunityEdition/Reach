/* ---------- headers */

#include "omaha\interface\cui\cui_screen_reference.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_binding_context.h"
#include "omaha\interface\cui\cui_binding_scope.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_screen_manager.h"
#include "omaha\interface\cui\cui_screen_parameters.h"
#include "omaha\interface\cui\cui_screen_widget.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

static long const k_string_id_empty_string = _string_id_empty_string;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_cui_screen_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long screen_tag_index,
    s_cui_screen_parameters const * screen_parameters,
    long pipe_name,
    long pipe_type_name,
    void const * pipe_data)
{
    assert_decomp(screen_manager, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 24);
    assert_decomp(screen_tag_index != NONE, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 25);
    assert_decomp(screen_parameters, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 26);
    assert_decomp(pipe_name != k_string_id_invalid && pipe_name != k_string_id_empty_string, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 27);
    assert_decomp(pipe_type_name != k_string_id_invalid && pipe_type_name != k_string_id_empty_string, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 28);

    c_cui_screen_widget * screen = screen_manager->load_and_add_by_tag_index(screen_tag_index, screen_parameters);
    bool success = false;
    if (screen != 0)
    {
        success = initialize_screen(screen_manager, screen, screen_parameters, pipe_name, pipe_type_name, pipe_data);
    }
    else
    {
        generate_event(_event_error, "cui:screen_reference: failed to load screen \"%s\"", tag_get_name(screen_tag_index));
    }
    return success;
}

bool c_cui_screen_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long screen_name,
    s_cui_screen_parameters const * screen_parameters,
    long pipe_name,
    long pipe_type_name,
    void const * pipe_data)
{
    assert_decomp(screen_manager, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 54);
    assert_decomp(screen_name != k_string_id_invalid && screen_name != k_string_id_empty_string, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 55);
    assert_decomp(screen_parameters, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 56);
    assert_decomp(pipe_name != k_string_id_invalid && pipe_name != k_string_id_empty_string, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 57);
    assert_decomp(pipe_type_name != k_string_id_invalid && pipe_type_name != k_string_id_empty_string, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_reference.cpp", 58);

    c_cui_screen_widget * screen = screen_manager->load_and_add_by_name(screen_name, screen_parameters);
    bool success = false;
    if (screen != 0)
    {
        success = initialize_screen(screen_manager, screen, screen_parameters, pipe_name, pipe_type_name, pipe_data);
    }
    else
    {
        generate_event(_event_error, "cui:screen_reference: failed to load screen \"%s\"", string_id_get_string_const(screen_name));
    }
    return success;
}

/* ---------- private code */

bool c_cui_screen_reference::initialize_screen(
    c_cui_screen_manager * screen_manager,
    c_cui_screen_widget * screen_widget,
    s_cui_screen_parameters const * screen_parameters,
    long pipe_name,
    long pipe_type_name,
    void const * pipe_data)
{
    bool result = connect_pipe(screen_widget, screen_parameters, pipe_name, pipe_type_name, pipe_data);
    if (!result)
    {
        generate_event(
            _event_error,
            "cui:screen_reference: failed to connect pipe \"%s\" (type %s)",
            string_id_get_string_const(pipe_name),
            string_id_get_string_const(pipe_type_name));
    }
    cui_screen_initialize(screen_manager, screen_widget, screen_parameters);
    return result;
}

bool c_cui_screen_reference::connect_pipe(
    c_cui_screen_widget * screen_widget,
    s_cui_screen_parameters const * screen_parameters,
    long pipe_name,
    long pipe_type_name,
    void const * pipe_data)
{
    c_cui_binding_context * binding_context = screen_widget->get_binding_scope()->get_binding_context();
    bool result = false;
    if (binding_context != 0)
    {
        c_screen_pipe_component * pipe_component = cui_dynamic_cast<c_screen_pipe_component *>(binding_context->find_component_by_name(pipe_name));
        if (pipe_component != 0 && cui_component_is_type(pipe_component, pipe_type_name))
        {
            c_cui_screen_pipe * pipe = do_create_pipe(pipe_data);
            if (screen_parameters->m_unknown_14 != 2)
            {
                pipe_component->set_close_screen_on_disconnect(screen_parameters->m_unknown_14 == 1);
            }
            if (pipe != 0)
            {
                m_endpoint.connect(pipe);
                pipe_component->get_endpoint()->connect(pipe);
                result = true;
            }
            else
            {
                generate_event(_event_error, "cui:screen_reference: error opening pipe");
            }
        }
    }
    return result;
}
