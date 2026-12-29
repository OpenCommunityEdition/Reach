/* ---------- headers */

#include "omaha\render\views\render_view_stack.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\render\\views\\render_view_stack.cpp"

/* ---------- constants */

enum
{
    k_maximum_view_stack_depth = 4,
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

long c_view_stack::g_view_stack_top = -1;
c_view_stack * c_view_stack::g_view_stack[k_maximum_view_stack_depth];

/* ---------- public code */

void c_view_stack::begin(c_view_stack * view, void (* callback)(void))
{
    if (g_view_stack_top < k_maximum_view_stack_depth - 1)
    {
        g_view_stack_top++;
        g_view_stack[g_view_stack_top] = view;
        g_view_stack[g_view_stack_top]->m_callback = callback;
        if (g_view_stack[g_view_stack_top]->m_callback != NULL)
        {
            g_view_stack[g_view_stack_top]->m_callback();
        }
    }
    else
    {
        generate_event(_event_error, "view overflowed!!!");
    }
}

void c_view_stack::end(void)
{
    g_view_stack_top--;
    if (g_view_stack_top >= 0)
    {
        if (g_view_stack[g_view_stack_top]->m_callback != NULL)
        {
            g_view_stack[g_view_stack_top]->m_callback();
        }
    }
    else if (g_view_stack_top < -1)
    {
        generate_event(_event_error, "view underflowed!!!");
    }
}

c_view_stack * c_view_stack::top(void)
{
    if (g_view_stack_top >= 0)
    {
        return g_view_stack[g_view_stack_top];
    }
    else
    {
        return NULL;
    }
}

c_view_stack * c_view_stack::bottom(void)
{
    if (g_view_stack_top >= 0)
    {
        return g_view_stack[0];
    }
    else
    {
        return NULL;
    }
}

void c_view_stack::abort_current_view_stack(void)
{
    g_view_stack_top = -1;
}

long c_view_stack::get_current_stack_level(void)
{
    return g_view_stack_top;
}

void c_view_stack::get_matrix(real_matrix4x3 * camera)
{
    assert_tag_debug_untracked_jul_11_2011(88, camera);
    assert_tag_debug_untracked_jul_11_2011(89, g_view_stack_top>=0);

    render_camera const * render_camera_pointer = get_render_camera();
    camera->position = render_camera_pointer->position;
    camera->forward = render_camera_pointer->forward;
    camera->up = render_camera_pointer->up;
    cross_product3d(&camera->up, &camera->forward, &camera->left);
    camera->scale = 1.0f;
}

/* ---------- private code */
