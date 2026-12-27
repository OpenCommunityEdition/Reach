/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_story.cpp"

#include "omaha\interface\cui\cui_story.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- constants */

enum
{
    k_cui_story_screen_name = 0x00020596,
    k_cui_story_pipe_name = 0x00100153
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_cui_story_reference::create_by_tag_index(
    c_cui_screen_manager * screen_manager,
    long screen_tag_index,
    s_cui_screen_parameters const * screen_parameters,
    c_cui_story_parameters const & story_parameters)
{
    return c_cui_screen_reference::create_by_tag_index(
        screen_manager,
        screen_tag_index,
        screen_parameters,
        k_cui_story_pipe_name,
        k_cui_story_pipe_name,
        &story_parameters);
}

bool c_cui_story_reference::create_by_name(
    c_cui_screen_manager * screen_manager,
    long screen_name,
    s_cui_screen_parameters const * screen_parameters,
    c_cui_story_parameters const & story_parameters)
{
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        screen_name,
        screen_parameters,
        k_cui_story_pipe_name,
        k_cui_story_pipe_name,
        &story_parameters);
}

bool c_cui_story_reference::create(
    c_cui_screen_manager * screen_manager,
    s_cui_screen_parameters const * screen_parameters,
    c_cui_story_parameters const & story_parameters)
{
    return c_cui_screen_reference::create_by_name(
        screen_manager,
        k_cui_story_screen_name,
        screen_parameters,
        k_cui_story_pipe_name,
        k_cui_story_pipe_name,
        &story_parameters);
}

c_cui_screen_pipe * c_cui_story_reference::do_create_pipe(void const * data)
{
    c_cui_story_parameters const * parameters = static_cast<c_cui_story_parameters const *>(data);
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 47, _ui_allocation_marker) c_cui_story_pipe(*parameters);
}

c_cui_story_pipe::c_cui_story_pipe(c_cui_story_parameters const & parameters) :
    c_cui_screen_pipe(),
    m_parameters(parameters)
{
}

bool cui_story_reference_create(
    c_cui_story_reference * reference,
    c_cui_screen_manager * screen_manager,
    e_window_index window_index,
    e_controller_index controller_index,
    c_cui_story_parameters const & story_parameters)
{
    assert_tag_debug_untracked_jul_11_2011(59, reference);
    c_cui_screen_parameters screen_parameters(window_index, controller_index);
    return reference->create(screen_manager, &screen_parameters, story_parameters);
}

/* ---------- private code */
