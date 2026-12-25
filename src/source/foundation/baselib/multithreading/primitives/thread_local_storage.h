#pragma once
#ifndef __THREAD_LOCAL_STORAGE_H__
#define __THREAD_LOCAL_STORAGE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

void thread_local_storage_initialize(void);
void thread_local_storage_dispose(void);
void * thread_local_storage_allocate(unsigned int size);
void thread_local_storage_free(void * storage);

/* ---------- globals */

/* ---------- public code */

#endif // __THREAD_LOCAL_STORAGE_H__

