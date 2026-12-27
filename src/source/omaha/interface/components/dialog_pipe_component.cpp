/* ---------- headers */

#include "omaha\interface\components\dialog_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_dialog_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    0x0010003C,
    13,
    &cui_component_create<c_dialog_pipe_component>,
    &cui_component_clone<c_dialog_pipe_component>,
    &cui_component_destroy
};

/* ---------- public code */

c_dialog_pipe_component::c_dialog_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_dialog_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_dialog_pipe_component::c_dialog_pipe_component(c_dialog_pipe_component const & other) :
    c_screen_pipe_component(other)
{
}

c_cui_dialog_pipe::c_cui_dialog_pipe(void) :
    c_cui_screen_pipe(),
    m_parameters(),
    m_result()
{
}

/* ---------- private code */

c_cui_screen_pipe * c_dialog_pipe_component::do_create_pipe(void)
{
#line 40 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\dialog_pipe_component.cpp"
    return new(__FILE__, 40, _ui_allocation_marker) c_cui_dialog_pipe();
}
