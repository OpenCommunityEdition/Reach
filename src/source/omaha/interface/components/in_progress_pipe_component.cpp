/* ---------- headers */

#include "omaha\interface\components\in_progress_pipe_component.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_in_progress_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_cui_in_progress_pipe_name,
    13,
    &cui_component_create<c_in_progress_pipe_component>,
    &cui_component_clone<c_in_progress_pipe_component>,
    &cui_component_destroy
};

/* ---------- public code */

c_in_progress_pipe_component::c_in_progress_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_in_progress_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_in_progress_pipe_component::c_in_progress_pipe_component(c_in_progress_pipe_component const & other) :
    c_screen_pipe_component(other)
{
}

c_cui_in_progress_pipe::c_cui_in_progress_pipe(void) :
    c_cui_screen_pipe(),
    m_parameters()
{
}

/* ---------- private code */

c_cui_screen_pipe * c_in_progress_pipe_component::do_create_pipe(void)
{
#line 38 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\in_progress_pipe_component.cpp"
    return new(__FILE__, 38, _ui_allocation_marker) c_cui_in_progress_pipe();
}
