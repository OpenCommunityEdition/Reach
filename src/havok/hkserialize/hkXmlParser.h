#pragma once
#ifndef __HKXMLPARSER_H__
#define __HKXMLPARSER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok/hkbase/hkStringPtr.h"
#include "havok/hkbase/hkTree.h"
#include "havok/hkbase/hkResult.h"

class hkStreamReader;

class hkXmlParser : public hkReferencedObject
{
public:
    enum NodeType
    {
        START_ELEMENT = 1,
        END_ELEMENT,
        CHARACTERS
    };

    struct StartElement;

    struct Node : public hkReferencedObject
    {
        explicit Node(NodeType type) : m_type(type) {}
        StartElement * asStart();

        static void * operator new(unsigned int size)
        {
            HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
            hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
            object->m_memSizeAndFlags = static_cast<hkUint16>(size);
            return object;
        }

        static void operator delete(void * p)
        {
            hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
            hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
        }

        NodeType m_type;
    };

    struct Attribute
    {
        hkStringPtr m_name;
        hkStringPtr m_value;

        static void operator delete(void * p)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Attribute));
            }
        }
    };

    struct StartElement : public Node
    {
        explicit StartElement(char const * name) : Node(START_ELEMENT), m_name(name) {}
        char const * getAttribute(char const * name, char const * defaultValue);

        hkStringPtr m_name;
        hkArray<Attribute> m_attributes;
    };

    struct EndElement : public Node
    {
        explicit EndElement(char const * name) : Node(END_ELEMENT), m_name(name) {}

        hkStringPtr m_name;
    };

    struct Characters : public Node
    {
        explicit Characters(char const * text) : Node(CHARACTERS), m_text(text) {}
        Characters(char const * text, int length) : Node(CHARACTERS), m_text(text, length) {}
        hkResult canonicalize(char const * spaces);

        hkStringPtr m_text;
    };

    static void operator delete(void * p);
    hkXmlParser();
    virtual ~hkXmlParser();
    virtual hkResult nextNode(Node ** result, hkStreamReader * reader);
    virtual void putBack(Node * node);
    virtual hkResult expandNode(StartElement * start, hkTree<Node *> & tree, hkStreamReader * reader);
    hkResult parse(hkTree<Node *> & tree, hkStreamReader * reader);
    char const * getLastError() const;
    static int translateEntities(char * dst, char const * src);
    static int canonicalize(char * dst, char const * src, char const * spaces);

private:
    hkArray<Node *> m_pending;
    hkStringPtr m_lastError;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKXMLPARSER_H__

