/*
 * jerror.h
 *
 * Copyright (C) 1994-1997, Thomas G. Lane.
 * Modified 1997-2012 by Guido Vollbeding.
 * This file is part of the Independent JPEG Group's software.
 * For conditions of distribution and use, see the accompanying README file.
 *
 * This file defines the error and message codes for the JPEG library.
 *
 * (partial reconstruction: message codes up to JERR_NO_BACKING_STORE only;
 * the message strings and the remaining codes are not reconstructed yet)
 */

#ifndef JERROR_H
#define JERROR_H

typedef enum {
  JMSG_NOMESSAGE,
  JERR_BAD_ALIGN_TYPE,
  JERR_BAD_ALLOC_CHUNK,
  JERR_BAD_BUFFER_MODE,
  JERR_BAD_COMPONENT_ID,
  JERR_BAD_CROP_SPEC,
  JERR_BAD_DCT_COEF,
  JERR_BAD_DCTSIZE,
  JERR_BAD_DROP_SAMPLING,
  JERR_BAD_HUFF_TABLE,
  JERR_BAD_IN_COLORSPACE,
  JERR_BAD_J_COLORSPACE,
  JERR_BAD_LENGTH,
  JERR_BAD_LIB_VERSION,
  JERR_BAD_MCU_SIZE,
  JERR_BAD_POOL_ID,
  JERR_BAD_PRECISION,
  JERR_BAD_PROGRESSION,
  JERR_BAD_PROG_SCRIPT,
  JERR_BAD_SAMPLING,
  JERR_BAD_SCAN_SCRIPT,
  JERR_BAD_STATE,
  JERR_BAD_STRUCT_SIZE,
  JERR_BAD_VIRTUAL_ACCESS,
  JERR_BUFFER_SIZE,
  JERR_CANT_SUSPEND,
  JERR_CCIR601_NOTIMPL,
  JERR_COMPONENT_COUNT,
  JERR_CONVERSION_NOTIMPL,
  JERR_DAC_INDEX,
  JERR_DAC_VALUE,
  JERR_DHT_INDEX,
  JERR_DQT_INDEX,
  JERR_EMPTY_IMAGE,
  JERR_EMS_READ,
  JERR_EMS_WRITE,
  JERR_EOI_EXPECTED,
  JERR_FILE_READ,
  JERR_FILE_WRITE,
  JERR_FRACT_SAMPLE_NOTIMPL,
  JERR_HUFF_CLEN_OVERFLOW,
  JERR_HUFF_MISSING_CODE,
  JERR_IMAGE_TOO_BIG,
  JERR_INPUT_EMPTY,
  JERR_INPUT_EOF,
  JERR_MISMATCHED_QUANT_TABLE,
  JERR_MISSING_DATA,
  JERR_MODE_CHANGE,
  JERR_NOTIMPL,
  JERR_NOT_COMPILED,
  JERR_NO_ARITH_TABLE,
  JERR_NO_BACKING_STORE
} J_MESSAGE_CODE;

/* Macros to simplify using the error and trace message stuff */
/* The first parameter is either type of cinfo pointer */

/* Fatal errors (print message and exit) */
#define ERREXIT(cinfo,code)  \
  ((cinfo)->err->msg_code = (code), \
   (*(cinfo)->err->error_exit) ((j_common_ptr) (cinfo)))

#endif /* JERROR_H */
