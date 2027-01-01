#pragma once
#ifndef __HKPMOPPCODEGENERATOR_H__
#define __HKPMOPPCODEGENERATOR_H__

/* ---------- headers */

#include "havok/hkpinternal/hkpMoppCode.h"

/* ---------- constants */

/* ---------- definitions */

class hkpMoppCodeGenerator : public hkReferencedObject
{
public:
    struct JumpCommandInfo
    {
        int m_position;
        int m_target;
    };

    explicit hkpMoppCodeGenerator(int size);
    virtual ~hkpMoppCodeGenerator();
    hkpMoppCode * compileCode();
    void validateJumpCommands() const;
    int getPos() const;
    int getSize() const;

    static void operator delete(void * p)
    {
        hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

protected:
    friend class hkpMoppCompiler;
    void resize();
    int m_capacity;
    int m_size;
    hkUint8 * m_code;
    hkArray<JumpCommandInfo> m_jumpCommands;
};

inline int hkpMoppCodeGenerator::getPos() const
{
    return m_size;
}

inline int hkpMoppCodeGenerator::getSize() const
{
    return m_capacity;
}

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPMOPPCODEGENERATOR_H__

