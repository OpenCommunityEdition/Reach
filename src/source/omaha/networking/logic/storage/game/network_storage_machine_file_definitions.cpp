#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\game\\network_storage_machine_file_definitions.cpp"

/* ---------- headers */

#include "omaha\networking\logic\storage\game\network_storage_machine_file_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void machine_locality_encode(c_bitstream * packet, s_machine_locality const * machine_locality)
{
    packet->write_raw_data("locality", machine_locality, sizeof(*machine_locality) * 8);
}

bool machine_locality_decode(c_bitstream * packet, s_machine_locality * machine_locality_out)
{
    bool success = true;

    packet->read_raw_data("locality", machine_locality_out, sizeof(*machine_locality_out) * 8);

    return success;
}

void machine_locality_sanitize(s_machine_locality * machine_locality_in_out)
{
    machine_locality_in_out->locality_x = real_pin(
        machine_locality_in_out->locality_x,
        -get_network_configuration().sub_050C_group.sub_054C.m_f32_054C,
        get_network_configuration().sub_050C_group.sub_054C.m_f32_054C);
    machine_locality_in_out->locality_y = real_pin(
        machine_locality_in_out->locality_y,
        -get_network_configuration().sub_050C_group.sub_054C.m_f32_0550,
        get_network_configuration().sub_050C_group.sub_054C.m_f32_0550);
    machine_locality_in_out->locality_z = real_pin(
        machine_locality_in_out->locality_z,
        -get_network_configuration().sub_050C_group.sub_054C.m_f32_0554,
        get_network_configuration().sub_050C_group.sub_054C.m_f32_0554);

    assert_tag_debug_untracked_jul_11_2011(50, IN_RANGE_INCLUSIVE(machine_locality_in_out->locality_x, k_machine_locality_bounds_min, k_machine_locality_bounds_max));
    assert_tag_debug_untracked_jul_11_2011(51, IN_RANGE_INCLUSIVE(machine_locality_in_out->locality_y, k_machine_locality_bounds_min, k_machine_locality_bounds_max));
    assert_tag_debug_untracked_jul_11_2011(52, IN_RANGE_INCLUSIVE(machine_locality_in_out->locality_z, k_machine_locality_bounds_min, k_machine_locality_bounds_max));
}

/* ---------- private code */
