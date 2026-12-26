#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\runtime_state_windows.cpp"

#include "omaha\cseries\runtime_state_windows.h"
#include "omaha\cache\physical_memory_map.h"

void * runtime_state_allocate_buffer(long size)
{
    return _physical_memory_malloc(_memory_stage_game_initialize, "runtime state (not game state)",
        size, 3, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 12);
}

void runtime_state_free_buffer(void * buffer)
{
    physical_memory_free(buffer);
}
