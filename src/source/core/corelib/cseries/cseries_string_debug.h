#pragma once
#ifndef __CSERIES_STRING_DEBUG_H__
#define __CSERIES_STRING_DEBUG_H__

/* ---------- headers */

#include <string.h>
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

/* core and foundation code calls the checked versions of these C runtime functions */
#define strcmp strcmp_debug
#define strncmp strncmp_debug
#define strlen strlen_debug
#define strstr strstr_debug
#define strchr strchr_debug
#define strrchr strrchr_debug

#endif // __CSERIES_STRING_DEBUG_H__
