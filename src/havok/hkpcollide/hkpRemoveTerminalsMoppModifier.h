#pragma once
#ifndef __HKPREMOVETERMINALSMOPPMODIFIER_H__
#define __HKPREMOVETERMINALSMOPPMODIFIER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkAabb;
class hkBitField;
class hkpMoppCode;
class hkpShapeContainer;

#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkArrayInline.h"

class hkpMoppModifier
{
    friend class hkpMoppModifyVirtualMachine;

public:
    virtual ~hkpMoppModifier()
    {
    }

protected:
    virtual hkBool shouldTerminalBeRemoved(unsigned int terminal, unsigned int const * properties) = 0;
    virtual void addTerminalRemoveInfo(int offset) = 0;
};

class hkpRemoveTerminalsMoppModifier : public hkReferencedObject, public hkpMoppModifier
{
public:
    hkpRemoveTerminalsMoppModifier(const hkpMoppCode * code, const hkpShapeContainer * container, const hkArray<unsigned int> & shapes);
    hkpRemoveTerminalsMoppModifier(const hkpMoppCode * code, const hkAabb & bounds, const hkArray<unsigned int> & shapes);
    void applyRemoveTerminals(hkpMoppCode * code);
    void undoRemoveTerminals(hkpMoppCode * code);


    static hkClass const & staticClass();
    static struct hkInternalClassMember const Members[];

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkpRemoveTerminalsMoppModifier * object = static_cast<hkpRemoveTerminalsMoppModifier *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    explicit hkpRemoveTerminalsMoppModifier(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_removeInfo(flag)
    {
    }

    virtual ~hkpRemoveTerminalsMoppModifier();

    hkArray<unsigned int> m_removeInfo;
    hkArray<unsigned int> const * m_tempShapesToRemove;

protected:
    hkpRemoveTerminalsMoppModifier();

    virtual hkBool shouldTerminalBeRemoved(unsigned int terminal, unsigned int const * properties);
    virtual void addTerminalRemoveInfo(int offset);
};

class hkpRemoveTerminalsMoppModifier2 : public hkpRemoveTerminalsMoppModifier
{
public:
    hkpRemoveTerminalsMoppModifier2(const hkpMoppCode * code, const hkBitField & enabled);

protected:
    virtual hkBool shouldTerminalBeRemoved(unsigned int terminal, unsigned int const * properties);
    const hkBitField * m_tempEnabled;
};



/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPREMOVETERMINALSMOPPMODIFIER_H__

