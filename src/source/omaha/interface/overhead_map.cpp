/* ---------- headers */

#include "omaha\interface\overhead_map.h"

#include "omaha\cseries\cseries.h"
#include "omaha\game\players.h"
#include "omaha\math\real_math.h"
#include "omaha\units\units.h"
#include "omaha\game\player_control.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\render\render_debug.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#include <string.h>

/* ---------- constants */

static float const k_log_complex_geometry_edge_length_cutoff = log10(0.2f);
static float const k_log_complex_geometry_edge_length_max = log10(0.2f);
static float const k_log_complex_geometry_edge_length_min = log10(0.05f);
static float const k_overhead_map_pitch_min = -k_half_pi * 0.8f;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

s_overhead_map_globals overhead_map_globals;

/* ---------- public code */

void overhead_map_initialize(void)
{
}

void overhead_map_dispose(void)
{
}

void overhead_map_initialize_for_new_map(void)
{
    memset(&overhead_map_globals, 0, sizeof(overhead_map_globals));
}

void overhead_map_dispose_from_old_map(void)
{
}

void overhead_map_update(void)
{
}

void overhead_map_render(enum e_output_user_index user_index)
{
}

/* ---------- private code */
