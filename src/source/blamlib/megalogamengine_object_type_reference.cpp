#define BITSTREAM_H_INCLUDE_PATH "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\memory/bitstream.h"

/* ---------- headers */

#include "blamlib\megalogamengine_object_type_reference.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_engine_util.h"
#include "omaha\memory\bitstream.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

enum
{
    k_maximum_global_object_types = 2048
};

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

long c_object_type_reference::get_object_definition_index(void) const
{
    return game_engine_get_object_definition_index_from_global_object_type_index(m_object_type_index);
}

void c_object_type_reference::initialize(void)
{
    m_object_type_index = NONE;
}

void c_object_type_reference::encode(c_bitstream * bitstream) const
{
    bitstream->write_index<k_maximum_global_object_types>("object-type-index", m_object_type_index);
}

void c_object_type_reference::decode(c_bitstream * bitstream)
{
    m_object_type_index = bitstream->read_index<k_maximum_global_object_types>("object-type-index");
}

/* ---------- private code */
