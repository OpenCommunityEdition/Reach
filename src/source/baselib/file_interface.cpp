/* ---------- headers */

#include "baselib\file_interface.h"
#include "omaha\cseries\cseries.h"

/* ---------- public code */

void file_invalidate(s_file_accessor *file)
{
    csmemset(file, 0, sizeof(*file));
    file->location = k_file_location_invalid;
    file->handle = (void *)-1;
}

bool file_valid(s_file_accessor const *file)
{
    bool valid = file != 0;
    valid = valid && file->handle != 0 && file->handle != (void *)-1;
    return valid;
}
