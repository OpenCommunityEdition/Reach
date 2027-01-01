#pragma once
#ifndef __HKNATIVEFILESYSTEM_H__
#define __HKNATIVEFILESYSTEM_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */
class hkStringBuf;

class hkNativeFileSystem
{
public:
    static char const * havokToPlatformConvertPath(char const * path, hkStringBuf & result);

    static char const * nativeHavokToPlatformConvertPath(char const * path, hkStringBuf & result);
    static char const * nativePlatformToHavokConvertPath(char const * path, hkStringBuf & result);
};


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKNATIVEFILESYSTEM_H__

