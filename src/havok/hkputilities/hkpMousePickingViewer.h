#pragma once
#ifndef __HKPMOUSEPICKINGVIEWER_H__
#define __HKPMOUSEPICKINGVIEWER_H__

/* ---------- headers */

#include "havok/hkputilities/hkpWorldViewerBase.h"

/* ---------- constants */

/* ---------- definitions */

class hkVector4;
class hkpMouseSpringAction;

class hkpMousePickingViewer : public hkpWorldViewerBase
{
public:
    static void registerViewer();
    static hkProcess * create(hkArray<hkProcessContext *> const & contexts);
    static char const * getName();
    virtual int getProcessTag();
    virtual void worldRemovedCallback(hkpWorld * world);
    virtual void getConsumableCommands(unsigned char * & commands, int & count);
    virtual void consumeCommand(unsigned char command);
    hkBool pickObject(unsigned __int64 id, hkVector4 const & position);
    void dragObject(hkVector4 const & position);
    void releaseObject();

protected:
    explicit hkpMousePickingViewer(hkArray<hkProcessContext *> const & contexts);
    virtual ~hkpMousePickingViewer();

    enum Command
    {
        PICK_OBJECT = 0xb0,
        DRAG_OBJECT = 0xb1,
        RELEASE_OBJECT = 0xb2
    };

    static int m_tag;
    hkpWorld * m_world;
    hkpMouseSpringAction * m_mouseSpring;
    float m_maxRelativeForce;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOUSEPICKINGVIEWER_H__

