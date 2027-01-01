#include "havok\hkbase\hkMemoryTracker.h"
#include "havok\hkbase\hkString.h"
#include "havok\hkbase\hkSubString.h"

hkMemoryTracker * hkMemoryTracker::s_singleton;

hkMemoryTracker::ClassDefinition const * hkMemoryTracker::findClassDefinition(char const * name)
{
    hkSubString substring(name);
    return findClassDefinition(substring);
}

hkSubString::hkSubString(char const * str)
    : m_start(str), m_end(str + hkString::strLen(str))
{
}
