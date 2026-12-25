/* ---------- headers */

#include "omaha\game\game_engine_internal.h"

#include "foundation\baselib\multithreading\synchronization\critical_section_windows.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\multithreading\synchronization_spasm.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\sound\game_sound.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_game_engine_scope_lock::c_game_engine_scope_lock(void)
{
    critical_section_enter_internal(g_omaha_critical_sections[_critical_section_game_engine], _critical_section_recursive_0);
}

c_game_engine_scope_lock::~c_game_engine_scope_lock(void)
{
    critical_section_leave_internal(g_omaha_critical_sections[_critical_section_game_engine], _critical_section_recursive_0);
}

/* ---------- private code */

/* ---------- reverse engineering */
