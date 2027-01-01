/* ---------- headers */

#include "havok\hkbase\hkDefaultClassNameRegistry.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

hkReferencedObject * hkDefaultClassNameRegistrycreate();

/* ---------- globals */

template<> hkDefaultClassNameRegistry * hkSingleton<hkDefaultClassNameRegistry>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkDefaultClassNameRegistry(
    "hkDefaultClassNameRegistry", hkDefaultClassNameRegistrycreate, reinterpret_cast<void **>(&hkSingleton<hkDefaultClassNameRegistry>::s_instance));

/* ---------- public code */

hkReferencedObject * hkDefaultClassNameRegistrycreate()
{
    return new hkDefaultClassNameRegistry();
}
