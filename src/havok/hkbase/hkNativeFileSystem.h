#pragma once
#ifndef __HKNATIVEFILESYSTEM_H__
#define __HKNATIVEFILESYSTEM_H__

/* ---------- headers */

#include "havok/hkbase/hkFileSystem.h"

/* ---------- constants */

/* ---------- definitions */
class hkStringBuf;

class hkNativeFileSystem
    : public hkFileSystem
{
public:
    virtual hkStreamReader * openReader(char const * name);
    virtual hkStreamWriter * openWriter(char const * name);
    virtual hkResult listDirectory(char const * path, DirectoryListing & listing);
    static char const * (*s_havokToPlatformConvert)(char const *, hkStringBuf &);
    static hkResult (*s_listDirectory)(char const *, DirectoryListing &);

    static char const * havokToPlatformConvertPath(char const * path, hkStringBuf & result);

    static char const * nativeHavokToPlatformConvertPath(char const * path, hkStringBuf & result);
    static char const * nativePlatformToHavokConvertPath(char const * path, hkStringBuf & result);
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKNATIVEFILESYSTEM_H__

