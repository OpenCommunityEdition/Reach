/* ---------- headers */

#include "omaha\simulation\simulation_event_definition.h"

#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\session\network_session_parameter_types.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_simulation_event_definition::get_replication_family_index(
    long reference_count,
    long const * simulation_object_glue_indices,
    long payload_size,
    void const * payload)
{
    long family_index = NONE;
    long player_index = get_player_index(reference_count, simulation_object_glue_indices, payload_size, payload);
    long absolute_player_index = NONE;
    if (player_index != NONE)
    {
        absolute_player_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(player_index);
    }
    family_index = network_configuration_get_specialized_replication_family_index(event_type(), absolute_player_index);
    return family_index;
}

/* ---------- private code */
