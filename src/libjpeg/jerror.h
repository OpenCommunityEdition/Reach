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

/* Wave 64 strictly additive libjpeg 7.0 error/trace codes & helpers */
#ifndef JERR_BAD_STATE
#define JERR_BAD_STATE 21
#endif
#ifndef JERR_NO_HUFF_TABLE
enum {
    JERR_NO_HUFF_TABLE = 52,
    JERR_NO_IMAGE = 53,
    JERR_NO_QUANT_TABLE = 54,
    JERR_QUANT_FEW_COLORS = 58,
    JERR_QUANT_MANY_COLORS = 59,
    JERR_SOF_NO_SOS = 61,
    JERR_TOO_LITTLE_DATA = 69,
    JERR_WIDTH_OVERFLOW = 72,
    JTRC_16BIT_TABLES = 77,
    JTRC_QUANT_3_NCOLORS = 96,
    JTRC_QUANT_NCOLORS = 97,
    JTRC_QUANT_SELECTED = 98,
    JTRC_SMOOTH_NOTIMPL = 101,
    JWRN_BOGUS_PROGRESSION = 118,
    JWRN_HIT_MARKER = 120,
    JWRN_HUFF_BAD_CODE = 121,
    JWRN_JPEG_EOF = 123,
    JWRN_NOT_SEQUENTIAL = 125,
    JWRN_TOO_MUCH_DATA = 126
};
#endif
#ifndef ERREXIT1
#define ERREXIT1(cinfo, code, p1) \
  ((cinfo)->err->msg_code = (code), \
   (cinfo)->err->msg_parm.i[0] = (p1), \
   (*(cinfo)->err->error_exit) ((j_common_ptr)(cinfo)))
#endif
#ifndef ERREXIT2
#define ERREXIT2(cinfo, code, p1, p2) \
  ((cinfo)->err->msg_code = (code), \
   (cinfo)->err->msg_parm.i[0] = (p1), \
   (cinfo)->err->msg_parm.i[1] = (p2), \
   (*(cinfo)->err->error_exit) ((j_common_ptr)(cinfo)))
#endif
#ifndef ERREXIT4
#define ERREXIT4(cinfo, code, p1, p2, p3, p4) \
  ((cinfo)->err->msg_code = (code), \
   (cinfo)->err->msg_parm.i[0] = (p1), \
   (cinfo)->err->msg_parm.i[1] = (p2), \
   (cinfo)->err->msg_parm.i[2] = (p3), \
   (cinfo)->err->msg_parm.i[3] = (p4), \
   (*(cinfo)->err->error_exit) ((j_common_ptr)(cinfo)))
#endif
#ifndef WARNMS
#define WARNMS(cinfo, code) \
  ((cinfo)->err->msg_code = (code), \
   (*(cinfo)->err->emit_message) ((j_common_ptr)(cinfo), -1))
#endif
#ifndef WARNMS2
#define WARNMS2(cinfo, code, p1, p2) \
  ((cinfo)->err->msg_code = (code), \
   (cinfo)->err->msg_parm.i[0] = (p1), \
   (cinfo)->err->msg_parm.i[1] = (p2), \
   (*(cinfo)->err->emit_message) ((j_common_ptr)(cinfo), -1))
#endif
#ifndef TRACEMS
#define TRACEMS(cinfo, lvl, code) \
  ((cinfo)->err->msg_code = (code), \
   (*(cinfo)->err->emit_message) ((j_common_ptr)(cinfo), (lvl)))
#endif
#ifndef TRACEMS1
#define TRACEMS1(cinfo, lvl, code, p1) \
  ((cinfo)->err->msg_code = (code), \
   (cinfo)->err->msg_parm.i[0] = (p1), \
   (*(cinfo)->err->emit_message) ((j_common_ptr)(cinfo), (lvl)))
#endif
#ifndef TRACEMS4
#define TRACEMS4(cinfo, lvl, code, p1, p2, p3, p4) \
  ((cinfo)->err->msg_code = (code), \
   (cinfo)->err->msg_parm.i[0] = (p1), \
   (cinfo)->err->msg_parm.i[1] = (p2), \
   (cinfo)->err->msg_parm.i[2] = (p3), \
   (cinfo)->err->msg_parm.i[3] = (p4), \
   (*(cinfo)->err->emit_message) ((j_common_ptr)(cinfo), (lvl)))
#endif
