/* ---------- headers */

#include "havok\hkbase\hkTypeInfoRegistry.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

hkReferencedObject * hkTypeInfoRegistrycreate();

/* ---------- globals */

template<> hkTypeInfoRegistry * hkSingleton<hkTypeInfoRegistry>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkTypeInfoRegistry(
    "hkTypeInfoRegistry", hkTypeInfoRegistrycreate, reinterpret_cast<void **>(&hkSingleton<hkTypeInfoRegistry>::s_instance));

/* ---------- public code */

hkReferencedObject * hkTypeInfoRegistrycreate()
{
    return new hkTypeInfoRegistry();
}
