/* ---------- headers */

#include "blamlib\instance_geometry_marker.h"
#include "foundation\threadlib\multithreading\datatypes\scratchpad.h"
#include "omaha\render\render_debug_structure.h"

/* ---------- globals */

c_scratchpad<c_structure_globals, 6> structure_globals_pad;
__declspec(thread) c_structure_globals * structure_globals_tlsptr;

/* ---------- public code */

c_structure_globals * get_structure_globals(void)
{
    if (!structure_globals_tlsptr)
    {
        structure_globals_tlsptr = structure_globals_pad.get_scratchpad();
    }

    return structure_globals_tlsptr;
}
