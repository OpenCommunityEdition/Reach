#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\interfacelib\\jpeg_error.cpp"
/* ---------- headers */

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_events.h"
#include "interfacelib\jpeg_error.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

jpeg_error_mgr * jpeg_error_manager_init(jpeg_error_mgr * error_manager)
{
    jpeg_std_error(error_manager);
    error_manager->error_exit = jpeg_error_exit;
    error_manager->output_message = jpeg_error_output;

    return error_manager;
}

void jpeg_error_exit(j_common_ptr cinfo)
{
    s_jpeg_error_manager * error_manager = (s_jpeg_error_manager *)cinfo->err;

    (*cinfo->err->output_message)(cinfo);
    jpeg_destroy(cinfo);
    longjmp(error_manager->setjmp_buffer, 1);
}

void jpeg_error_output(j_common_ptr cinfo)
{
    char buffer[JMSG_LENGTH_MAX];

    (*cinfo->err->format_message)(cinfo, buffer);
    generate_event(_event_error, "jpeg: %s", buffer);
}

/* ---------- private code */
