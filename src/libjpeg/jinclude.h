/*
 * jinclude.h
 *
 * Copyright (C) 1991-1994, Thomas G. Lane.
 * This file is part of the Independent JPEG Group's software.
 * For conditions of distribution and use, see the accompanying README file.
 *
 * (partial reconstruction for libjpeg 7.0 TUs)
 */

#ifndef JINCLUDE_H
#define JINCLUDE_H

#include "libjpeg/jconfig.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define MEMZERO(target,size)	memset((void *)(target), 0, (size_t)(size))
#define MEMCOPY(dest,src,size)	memcpy((void *)(dest), (const void *)(src), (size_t)(size))

#define SIZEOF(object)	((size_t) sizeof(object))

#endif /* JINCLUDE_H */
