/* ---------- headers */

#include "havok\hkputilities\hkpCharacterProxyCinfoClass.h"

#include <stddef.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

static hkpCharacterProxyCinfoDefaultStruct const hkpCharacterProxyCinfoDefaults =
{
    {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        offsetof(hkpCharacterProxyCinfoDefaultStruct, contactAngleSensitivity),
        -1, -1, -1, -1, -1, -1,
        offsetof(hkpCharacterProxyCinfoDefaultStruct, maxCastIterations),
        -1
    },
    10.0f,
    10
};

static hkInternalClassMember const hkpCharacterProxyCinfoClass_Members[] =
{
    { "position", 0, 0, 12, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_position), 0 },
    { "velocity", 0, 0, 12, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_velocity), 0 },
    { "dynamicFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_dynamicFriction), 0 },
    { "staticFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_staticFriction), 0 },
    { "keepContactTolerance", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_keepContactTolerance), 0 },
    { "up", 0, 0, 12, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_up), 0 },
    { "extraUpStaticFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_extraUpStaticFriction), 0 },
    { "extraDownStaticFriction", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_extraDownStaticFriction), 0 },
    { "shapePhantom", &hkpShapePhantomClass, 0, 20, 25, 0, 0, offsetof(hkpCharacterProxyCinfo, m_shapePhantom), 0 },
    { "keepDistance", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_keepDistance), 0 },
    { "contactAngleSensitivity", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_contactAngleSensitivity), 0 },
    { "userPlanes", 0, 0, 8, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_userPlanes), 0 },
    { "maxCharacterSpeedForSolver", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_maxCharacterSpeedForSolver), 0 },
    { "characterStrength", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_characterStrength), 0 },
    { "characterMass", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_characterMass), 0 },
    { "maxSlope", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_maxSlope), 0 },
    { "penetrationRecoverySpeed", 0, 0, 11, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_penetrationRecoverySpeed), 0 },
    { "maxCastIterations", 0, 0, 7, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_maxCastIterations), 0 },
    { "refreshManifoldInCheckSupport", 0, 0, 1, 0, 0, 0, offsetof(hkpCharacterProxyCinfo, m_refreshManifoldInCheckSupport), 0 }
};

hkClass const hkpCharacterProxyCinfoClass(
    "hkpCharacterProxyCinfo", 0, sizeof(hkpCharacterProxyCinfo), 0, 0,
    0, 0, reinterpret_cast<hkClassMember const *>(hkpCharacterProxyCinfoClass_Members), 19,
    &hkpCharacterProxyCinfoDefaults, 0, 0, 0);

hkClass const & hkpCharacterProxyCinfo::staticClass()
{
    return hkpCharacterProxyCinfoClass;
}

void cleanupLoadedObjecthkpCharacterProxyCinfo(void * object)
{
    static_cast<hkpCharacterProxyCinfo *>(object)->~hkpCharacterProxyCinfo();
}

hkTypeInfo const hkpCharacterProxyCinfoTypeInfo("hkpCharacterProxyCinfo", 0, cleanupLoadedObjecthkpCharacterProxyCinfo, 0);

/* ---------- private code */

/* ---------- reverse engineering */

// class hkClass const hkpCharacterProxyCinfoClass; // "?hkpCharacterProxyCinfoClass@@3VhkClass@@B"
// class hkTypeInfo const hkpCharacterProxyCinfoTypeInfo; // "?hkpCharacterProxyCinfoTypeInfo@@3VhkTypeInfo@@B"

// public: static class hkClass const & hkpCharacterProxyCinfo::staticClass(void);
// void cleanupLoadedObjecthkpCharacterProxyCinfo(void *);

//public: static class hkClass const & hkpCharacterProxyCinfo::staticClass(void)
//{
//    mangled_ppc("?staticClass@hkpCharacterProxyCinfo@@SAABVhkClass@@XZ");
//};

//void cleanupLoadedObjecthkpCharacterProxyCinfo(void *)
//{
//    mangled_ppc("?cleanupLoadedObjecthkpCharacterProxyCinfo@@YAXPAX@Z");
//};

