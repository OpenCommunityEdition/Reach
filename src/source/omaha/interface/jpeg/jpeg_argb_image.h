#ifndef __JPEG_ARGB_IMAGE_H__
#define __JPEG_ARGB_IMAGE_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_jpeg_argb_image
{
    unsigned long * pixels;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
};

struct s_jpeg_const_argb_image
{
    unsigned long const * pixels;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_ARGB_IMAGE_H__

