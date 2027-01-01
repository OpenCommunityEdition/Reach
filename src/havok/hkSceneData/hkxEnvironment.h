#pragma once
#ifndef __HKXENVIRONMENT_H__
#define __HKXENVIRONMENT_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkClass.h"
#include "havok/hkbase/hkResult.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkReferencedObject.h"
#include "havok/hkbase/hkStringPtr.h"

class hkStringBuf;

class hkxEnvironment : public hkReferencedObject
{
public:
    struct Variable
    {
        static hkClass const & staticClass();

        static void * operator new(unsigned int n, void * storage)
        {
            if (n != sizeof(hkxEnvironment::Variable))
            {
                if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0x77bb90a1,
                    "n == sizeof(hkxEnvironment::Variable)", "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/SceneData/Environment/hkxEnvironment.h", 63))
                {
                    __debugbreak();
                }
            }
            return storage;
        }

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Variable));
            }
        }

        Variable() {}

        explicit Variable(hkFinishLoadedObjectFlag flag)
            : m_name(flag), m_value(flag)
        {
        }

        hkStringPtr m_name;
        hkStringPtr m_value;
    };

    static hkInternalClassMember const Members[];

    static hkClass const & staticClass();

    static void * operator new(unsigned int, void * storage)
    {
        return storage;
    }

    static void operator delete(void * p)
    {
        hkxEnvironment * object = static_cast<hkxEnvironment *>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
    }

    hkxEnvironment();
    explicit hkxEnvironment(hkFinishLoadedObjectFlag flag);

    hkResult setVariable(char const * name, char const * value);
    char const * getVariableValue(char const * name) const;
    void clear();
    int getNumVariables() const;
    char const * getVariableName(int index) const;
    char const * getVariableValue(int index) const;
    void convertToString(hkStringBuf & out) const;
    hkResult interpretString(char const * text);

private:
    int findVariableByName(char const * name) const;

    enum State { START, NAME, QUOTED_NAME, AFTER_NAME, BEFORE_VALUE, VALUE, QUOTED_VALUE, AFTER_VALUE, DONE, INVALID };
    enum Token { SPACE, QUOTE, EQUALS, SEPARATOR, CHARACTER, END };
    enum Action { SKIP, ADD_NAME, ADD_VALUE, SET, REMOVE, FINISH, ERROR };
    struct Transition
    {
        State from;
        Token token;
        State to;
        Action action;
    };

public:
    hkArray<Variable> m_variables;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXENVIRONMENT_H__

