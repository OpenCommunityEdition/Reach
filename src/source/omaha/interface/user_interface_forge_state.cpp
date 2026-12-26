/* ---------- headers */

#include "omaha\interface\user_interface_forge_state.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static c_user_interface_forge_state g_user_interface_controller_forge_state_instance[k_number_of_controllers];

/* ---------- public code */

void user_interface_forge_state_initialize(void)
{
}

void user_interface_forge_state_dispose(void)
{
}

void user_interface_forge_state_initialize_for_new_map(void)
{
    for (long controller_index = 0; controller_index < NUMBEROF(g_user_interface_controller_forge_state_instance); controller_index++)
    {
        g_user_interface_controller_forge_state_instance[controller_index].initialize();
    }
}

void user_interface_forge_state_dispose_from_old_map(void)
{
    for (long controller_index = 0; controller_index < NUMBEROF(g_user_interface_controller_forge_state_instance); controller_index++)
    {
        g_user_interface_controller_forge_state_instance[controller_index].dispose();
    }
}

void user_interface_forge_state_update(void)
{
}

c_user_interface_forge_state * user_interface_forge_state_get(e_controller_index controller_index)
{
    c_user_interface_forge_state * result = 0;

    assert_decomp(VALID_CONTROLLER(controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\user_interface_forge_state.cpp", 63);
    if (VALID_CONTROLLER(controller_index))
    {
        result = &g_user_interface_controller_forge_state_instance[controller_index];
    }

    return result;
}

c_user_interface_forge_state * user_interface_forge_state_try_and_get(e_controller_index controller_index)
{
    c_user_interface_forge_state * result = 0;

    if (VALID_CONTROLLER(controller_index))
    {
        result = &g_user_interface_controller_forge_state_instance[controller_index];
    }

    return result;
}

c_user_interface_forge_state::c_user_interface_forge_state(void)
{
}

bool c_user_interface_forge_state::initialize(void)
{
    bool success = true;

    for (long menu_type = 0; menu_type < NUMBEROF(m_menus); menu_type++)
    {
        clear(static_cast<c_forge_pipe::e_forge_menu_type>(menu_type));
    }

    return success;
}

void c_user_interface_forge_state::dispose(void)
{
}

void c_user_interface_forge_state::clear(c_forge_pipe::e_forge_menu_type menu_type)
{
    if (VALID_INDEX(menu_type, NUMBEROF(m_menus)))
    {
        m_menus[menu_type].stack_item_count = 0;
    }
}

long c_user_interface_forge_state::get_stack_item_name(c_forge_pipe::e_forge_menu_type menu_type, long stack_index)
{
    long result = -1;

    if (VALID_INDEX(menu_type, NUMBEROF(m_menus)) &&
        VALID_INDEX(stack_index, NUMBEROF(m_menus[menu_type].stack_item_names)))
    {
        result = m_menus[menu_type].stack_item_names[stack_index];
    }

    return result;
}

void c_user_interface_forge_state::set_stack_item_name(c_forge_pipe::e_forge_menu_type menu_type, long stack_index, long item_name)
{
    if (VALID_INDEX(menu_type, NUMBEROF(m_menus)) &&
        VALID_INDEX(stack_index, NUMBEROF(m_menus[menu_type].stack_item_names)))
    {
        if (stack_index >= m_menus[menu_type].stack_item_count)
        {
            for (long i = m_menus[menu_type].stack_item_count; i < stack_index; i++)
            {
                m_menus[menu_type].stack_item_names[i] = -1;
            }
            m_menus[menu_type].stack_item_count = stack_index + 1;
        }
        m_menus[menu_type].stack_item_names[stack_index] = item_name;
    }
}
