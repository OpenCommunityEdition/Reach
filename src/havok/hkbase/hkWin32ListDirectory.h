#pragma once
#ifndef __HKWIN32LISTDIRECTORY_H__
#define __HKWIN32LISTDIRECTORY_H__

/* ---------- headers */
#include "havok/hkbase/hkFileSystem.h"
#include "havok/hkbase/hkResult.h"


/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */
hkResult hkWin32ListDirectory(char const * path, hkFileSystem::DirectoryListing & listing);


/* ---------- globals */

/* ---------- public code */

#endif // __HKWIN32LISTDIRECTORY_H__

