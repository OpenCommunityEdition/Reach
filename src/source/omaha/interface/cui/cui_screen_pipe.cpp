/* ---------- headers */

#include "omaha\interface\cui\cui_screen_pipe.h"
#include "omaha\interface\user_interface_memory.h"

/* ---------- public code */

bool c_cui_screen_pipe_endpoint::connect(c_cui_screen_pipe_endpoint * left_endpoint, c_cui_screen_pipe_endpoint * right_endpoint)
{
    assert_decomp(left_endpoint, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_pipe.cpp", 18);
    assert_decomp(right_endpoint, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_pipe.cpp", 19);

    bool connected = false;
    if (left_endpoint->m_pipe)
    {
        right_endpoint->connect(left_endpoint->m_pipe);
        connected = true;
    }
    else if (right_endpoint->m_pipe)
    {
        left_endpoint->connect(right_endpoint->m_pipe);
        connected = true;
    }

    return connected;
}

/* ---------- private code */

void c_cui_screen_pipe_endpoint::acquire_pipe(void)
{
    if (m_pipe)
    {
        assert_decomp(m_pipe->get_reference_count() >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_pipe.cpp", 42);
        m_pipe->increment_reference_count();
    }
}

void c_cui_screen_pipe_endpoint::release_pipe(void)
{
    if (m_pipe)
    {
        assert_decomp(m_pipe->get_reference_count() > 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\cui\\cui_screen_pipe.cpp", 53);
        if (m_pipe->decrement_reference_count() == 0)
            ui_track_delete(m_pipe);
    }
}
