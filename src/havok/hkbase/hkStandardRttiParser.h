#pragma once
#ifndef __HKSTANDARDRTTIPARSER_H__
#define __HKSTANDARDRTTIPARSER_H__

/* ---------- headers */

#include "havok\hkbase\hkRttiParser.h"

/* ---------- constants */

/* ---------- definitions */

class hkStandardRttiParser
{
public:
    static hkRttiParser::Node * parseType(hkSubString const & name, hkRttiParser::Allocator & allocator);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSTANDARDRTTIPARSER_H__

