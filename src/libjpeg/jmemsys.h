/*
 * jmemsys.h
 *
 * Copyright (C) 1992-1997, Thomas G. Lane.
 * This file is part of the Independent JPEG Group's software.
 * For conditions of distribution and use, see the accompanying README file.
 *
 * This include file defines the interface between the system-independent
 * and system-dependent portions of the JPEG memory manager.  No other
 * modules need include it.
 *
 * (partial reconstruction: the backing-store object is only forward declared)
 */

#ifndef JMEMSYS_H
#define JMEMSYS_H

#ifdef __cplusplus
extern "C" {
#endif

/*
 * These two functions are used to allocate and release small chunks of
 * memory.  (Typically the total amount requested through jpeg_get_small is
 * no more than 20K or so; this will be requested in chunks of a few K each.)
 */

extern void * jpeg_get_small (j_common_ptr cinfo, size_t sizeofobject);
extern void jpeg_free_small (j_common_ptr cinfo, void * object, size_t sizeofobject);

/*
 * These two functions are used to allocate and release large chunks of
 * memory (up to the total free space designated by jpeg_mem_available).
 */

extern void * jpeg_get_large (j_common_ptr cinfo, size_t sizeofobject);
extern void jpeg_free_large (j_common_ptr cinfo, void * object, size_t sizeofobject);

/*
 * This routine computes the total space still available for allocation by
 * jpeg_get_large.  If more space than this is needed, backing store will be
 * used.
 */

extern long jpeg_mem_available (j_common_ptr cinfo, long min_bytes_needed, long max_bytes_needed, long already_allocated);

/*
 * This structure holds whatever state is needed to access a single
 * backing-store object.
 */

typedef struct backing_store_struct * backing_store_ptr;

#ifndef TEMP_NAME_LENGTH
#define TEMP_NAME_LENGTH 64
#endif

typedef struct backing_store_struct {
  void (*read_backing_store) (j_common_ptr cinfo, backing_store_ptr info,
                              void * buffer_address,
                              long file_offset, long byte_count);
  void (*write_backing_store) (j_common_ptr cinfo, backing_store_ptr info,
                               void * buffer_address,
                               long file_offset, long byte_count);
  void (*close_backing_store) (j_common_ptr cinfo, backing_store_ptr info);
  FILE * temp_file;
  char temp_name[TEMP_NAME_LENGTH];
} backing_store_info;

#ifdef AM_MEMORY_MANAGER
struct jvirt_sarray_control {
  JSAMPARRAY mem_buffer;
  JDIMENSION rows_in_array;
  JDIMENSION samplesperrow;
  JDIMENSION maxaccess;
  JDIMENSION rows_in_mem;
  JDIMENSION rowsperchunk;
  JDIMENSION cur_start_row;
  JDIMENSION first_undef_row;
  boolean pre_zero;
  boolean dirty;
  boolean b_s_open;
  jvirt_sarray_ptr next;
  backing_store_info b_s_info;
};

struct jvirt_barray_control {
  JBLOCKARRAY mem_buffer;
  JDIMENSION rows_in_array;
  JDIMENSION blocksperrow;
  JDIMENSION maxaccess;
  JDIMENSION rows_in_mem;
  JDIMENSION rowsperchunk;
  JDIMENSION cur_start_row;
  JDIMENSION first_undef_row;
  boolean pre_zero;
  boolean dirty;
  boolean b_s_open;
  jvirt_barray_ptr next;
  backing_store_info b_s_info;
};
#endif /* AM_MEMORY_MANAGER */


/*
 * Initial opening of a backing-store object.  This must fill in the
 * read/write/close pointers in the object.
 */

extern void jpeg_open_backing_store (j_common_ptr cinfo, backing_store_ptr info, long total_bytes_needed);

/*
 * These routines take care of any system-dependent initialization and
 * cleanup required.
 */

extern long jpeg_mem_init (j_common_ptr cinfo);
extern void jpeg_mem_term (j_common_ptr cinfo);

#ifdef __cplusplus
}
#endif

#endif /* JMEMSYS_H */
