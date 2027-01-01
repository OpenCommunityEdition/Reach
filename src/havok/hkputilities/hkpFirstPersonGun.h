#pragma once
#ifndef __HKPFIRSTPERSONGUN_H__
#define __HKPFIRSTPERSONGUN_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "omaha/physics/havok_base.h"
#include "havok/hkbase/hkFinishLoadedObjectFlag.h"

class hkpFirstPersonGunBulletListener;

class hkpFirstPersonGun : public hkReferencedObject
{
public:
    virtual ~hkpFirstPersonGun();

    unsigned char m_type;
    char const * m_name;
    unsigned char m_keyboardKey;
    hkArray<hkpFirstPersonGunBulletListener *> m_listeners;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPFIRSTPERSONGUN_H__

