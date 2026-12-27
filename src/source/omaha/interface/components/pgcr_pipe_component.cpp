#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\pgcr_pipe_component.cpp"

/* ---------- headers */

#include "omaha\interface\components\pgcr_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_pgcr_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    0x001000EB,
    13,
    &cui_component_create<c_pgcr_pipe_component>,
    &cui_component_clone<c_pgcr_pipe_component>,
    &cui_component_destroy
};

/* ---------- public code */

c_pgcr_pipe::c_pgcr_pipe(void) :
    c_cui_screen_pipe(),
    m_page_index(0),
    m_row_index(0)
{
}

c_pgcr_pipe_component::c_pgcr_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_pgcr_pipe_component>::get(),
        c_cui_class_property_table<c_screen_pipe_component>::get_instance())
{
}

c_pgcr_pipe_component::c_pgcr_pipe_component(c_pgcr_pipe_component const & other) :
    c_screen_pipe_component(other)
{
}

/* ---------- private code */

c_cui_screen_pipe * c_pgcr_pipe_component::do_create_pipe(void)
{
#line 51
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 51, _ui_allocation_marker) c_pgcr_pipe();
}
