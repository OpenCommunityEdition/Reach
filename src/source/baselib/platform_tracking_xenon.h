#pragma once
#ifndef __PLATFORM_TRACKING_XENON_H__
#define __PLATFORM_TRACKING_XENON_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void * XMemAlloc_tracked(unsigned long size, unsigned long allocation_attributes);
extern void XMemFree_tracked(void * address, unsigned long allocation_attributes);
extern unsigned long XMemSize_tracked(void * address, unsigned long allocation_attributes);

/* ---------- globals */

/* ---------- public code */

#endif // __PLATFORM_TRACKING_XENON_H__

