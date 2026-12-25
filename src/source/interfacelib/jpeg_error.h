#pragma once
#ifndef __JPEG_ERROR_H__
#define __JPEG_ERROR_H__

/* ---------- headers */

#include <setjmp.h>
#include "libjpeg\jpeglib.h"

/* ---------- constants */

/* ---------- definitions */

struct s_jpeg_error_manager
{
    jpeg_error_mgr error_manager;
    jmp_buf setjmp_buffer;
};

/* ---------- prototypes */

extern "C" jpeg_error_mgr * jpeg_error_manager_init(jpeg_error_mgr * error_manager);
extern "C" void jpeg_error_exit(j_common_ptr cinfo);
extern "C" void jpeg_error_output(j_common_ptr cinfo);

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_ERROR_H__
