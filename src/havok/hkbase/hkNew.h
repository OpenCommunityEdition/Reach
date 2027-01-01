#pragma once

#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMemoryRouter.h"

// Havok's nonvirtual allocator keeps this local decrement in its debug vtable check.
#define HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(type) \
    void iShouldNotHaveVtable() const { int i = 0; i--; } \
    static void * operator new(unsigned int nbytes) \
    { \
        HK_ASSERT(0x6c787b7f, nbytes == sizeof(type)); \
        void * p = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes); \
        return p; \
    } \
    static void operator delete(void * p) \
    { \
        if (p) \
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(type)); \
    } \
    static void * operator new(unsigned int n, void * p) \
    { \
        HK_ASSERT(0x77bb90a1, n == sizeof(type)); \
        return p; \
    } \
    static void * operator new[](unsigned int, void * p) { return p; } \
    static void operator delete(void *, void *) {} \
    static void operator delete[](void *, void *) {}
