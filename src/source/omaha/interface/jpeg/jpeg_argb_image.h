#ifndef __JPEG_ARGB_IMAGE_H__
#define __JPEG_ARGB_IMAGE_H__
#pragma once

/* ---------- headers */

#include "core/corelib/cseries/cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

struct s_jpeg_argb_image
{
    unsigned long * pixels;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;

    long get_size_in_bytes(void);
};

struct s_jpeg_const_argb_image
{
    unsigned long const * pixels;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
};

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/jpeg/jpeg_argb_image.h"

class c_jpeg_argb_image :
    public s_jpeg_argb_image
{
public:
    c_jpeg_argb_image(void)
    {
        pixels = 0;
        width = 0;
        height = 0;
        pitch = 0;
    }

    c_jpeg_argb_image(unsigned char * buffer_, unsigned int width_, unsigned int height_, unsigned int pitch_)
    {
        assert_tag_debug_untracked_jul_11_2011(73, buffer_);
        assert_tag_debug_untracked_jul_11_2011(74, width_);
        assert_tag_debug_untracked_jul_11_2011(75, height_);
        assert_tag_debug_untracked_jul_11_2011(76, pitch_ >= width_);

        pixels = reinterpret_cast<unsigned long *>(buffer_);
        width = width_;
        height = height_;
        pitch = pitch_;
    }
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/jpeg/jpeg_argb_image.h"

class c_jpeg_const_argb_image :
    public s_jpeg_const_argb_image
{
public:
    c_jpeg_const_argb_image(void)
    {
        pixels = 0;
        width = 0;
        height = 0;
        pitch = 0;
    }

    c_jpeg_const_argb_image(unsigned char const * buffer_, unsigned int width_, unsigned int height_, unsigned int pitch_)
    {
        assert_tag_debug_untracked_jul_11_2011(109, buffer_);
        assert_tag_debug_untracked_jul_11_2011(110, width_);
        assert_tag_debug_untracked_jul_11_2011(111, height_);
        assert_tag_debug_untracked_jul_11_2011(112, pitch_ >= width_);

        pixels = reinterpret_cast<unsigned long const *>(buffer_);
        width = width_;
        height = height_;
        pitch = pitch_;
    }
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __JPEG_ARGB_IMAGE_H__

