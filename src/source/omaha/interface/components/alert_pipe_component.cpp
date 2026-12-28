/* ---------- headers */

#include "omaha\interface\components\alert_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_alert_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_cui_alert_pipe_id,
    13,
    &cui_component_create<c_alert_pipe_component>,
    &cui_component_clone<c_alert_pipe_component>,
    &cui_component_destroy
};

/* ---------- public code */

c_alert_pipe_component::c_alert_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_alert_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_alert_pipe_component::c_alert_pipe_component(c_alert_pipe_component const & other) :
    c_screen_pipe_component(other)
{
}

c_cui_alert_pipe::c_cui_alert_pipe(void) :
    c_cui_screen_pipe(),
    m_parameters()
{
}

/* ---------- private code */

c_cui_screen_pipe * c_alert_pipe_component::do_create_pipe(void)
{
#line 40 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\alert_pipe_component.cpp"
    return new(__FILE__, 40, _ui_allocation_marker) c_cui_alert_pipe();
}
