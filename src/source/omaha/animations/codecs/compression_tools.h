#pragma once
#ifndef __COMPRESSION_TOOLS_H__
#define __COMPRESSION_TOOLS_H__

/* ---------- headers */

#include "omaha\animations\animation_compute_orientations_interface.h"

/* ---------- constants */

/* ---------- definitions */

struct s_fullframe_codec_header :
	public s_animation_codec_header
{
	unsigned long rotation_stride;
	unsigned long translation_stride;
	unsigned long scale_stride;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __COMPRESSION_TOOLS_H__
