/*
 * jmorecfg.h
 *
 * Copyright (C) 1991-1997, Thomas G. Lane.
 * Modified 1997-2009 by Guido Vollbeding.
 * This file is part of the Independent JPEG Group's software.
 * For conditions of distribution and use, see the accompanying README file.
 *
 * This file contains additional configuration options that customize the
 * JPEG software for special applications or support machine-dependent
 * optimizations.  Most users will not need to touch this file.
 *
 * (partial reconstruction: only the declarations used so far)
 */

/*
 * Define BITS_IN_JSAMPLE as either
 *   8   for 8-bit sample values (the usual setting)
 *   12  for 12-bit sample values
 */

#define BITS_IN_JSAMPLE  8

/*
 * Maximum number of components (color channels) allowed in JPEG image.
 */

#define MAX_COMPONENTS  10	/* maximum number of image components */

/* Representation of a single sample (pixel element value). */

typedef unsigned char JSAMPLE;
#define GETJSAMPLE(value)  ((int) (value))

#define MAXJSAMPLE	255
#define CENTERJSAMPLE	128

/* Representation of a DCT frequency coefficient. */

typedef short JCOEF;

/* Compressed datastreams are represented as arrays of JOCTET. */

typedef unsigned char JOCTET;
#define GETJOCTET(value)  (value)

/* These typedefs are used for various table entries and so forth. */

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef short INT16;

/* Datatype used for image dimensions. */

typedef unsigned int JDIMENSION;

#define JPEG_MAX_DIMENSION  65500L  /* a tad under 64K to prevent overflows */

#ifndef FALSE			/* in case these macros already exist */
#define FALSE	0		/* values of boolean */
#endif
#ifndef TRUE
#define TRUE	1
#endif
