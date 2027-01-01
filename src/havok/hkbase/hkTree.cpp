/* ---------- headers */

#include "havok\hkbase\hkTree.h"

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkbase\hkArrayInline.h"
#undef HK_SOURCE_ROOT
#include "havok\hkbase\hkString.h"
#include "havok/hkbase/hkMemoryRouter.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Container\\Tree\\hkTree.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkTreeBase::hkTreeBase(int valueSize)
    : m_firstRoot(HK_NULL), m_lastRoot(HK_NULL), m_valueSize(valueSize)
{
}

hkTreeBase::~hkTreeBase()
{
}

hkTreeBase::Node * hkTreeBase::append(Node * iter, void const * value, int valueSize)
{
    Node * n = Node::create(valueSize);
    hkString::memCpy(n + 1, value, valueSize);
    if (iter)
    {
        if (iter->m_lastChild)
        {
#line 60
            HK_ASSERT(0x58af31fb, iter->m_lastChild->m_next == HK_NULL);
            iter->m_lastChild->m_next = n;
            n->m_prev = iter->m_lastChild;
            n->m_parent = iter;
            iter->m_lastChild = n;
        }
        else
        {
            iter->m_firstChild = iter->m_lastChild = n;
            n->m_parent = iter;
        }
    }
    else if (m_lastRoot)
    {
#line 75
        HK_ASSERT(0x598966ef, m_firstRoot != HK_NULL);
        HK_ASSERT(0x158582d8, m_firstRoot->m_prev == HK_NULL);
        HK_ASSERT(0x23fdee4c, m_lastRoot->m_next == HK_NULL);
        n->m_prev = m_lastRoot;
        m_lastRoot->m_next = n;
        m_lastRoot = n;
    }
    else
    {
        m_firstRoot = n;
        m_lastRoot = n;
    }
    return n;
}

hkTreeBase::Node * hkTreeBase::remove(Node * iter, void (*destroyValue)(void *))
{
#line 92
    HK_ASSERT(0x21d5eb18, iter != HK_NULL);
    Node * next = iter->m_next ? iter->m_next : iter->m_prev;
    {
        Node * n = iter;
        if (n->m_prev)
        {
            n->m_prev->m_next = n->m_next;
        }
        else if (n->m_parent)
        {
#line 103
            HK_ASSERT(0x72faeb46, n->m_parent->m_firstChild == n);
            n->m_parent->m_firstChild = n->m_next;
        }
        else if (n == m_firstRoot)
        {
            m_firstRoot = n->m_next;
        }

        if (n->m_next)
        {
            n->m_next->m_prev = n->m_prev;
        }
        else if (n->m_parent)
        {
#line 117
            HK_ASSERT(0x5a69caa8, n->m_parent->m_lastChild == n);
            n->m_parent->m_lastChild = n->m_prev;
        }
        else if (n == m_lastRoot)
        {
            m_lastRoot = n->m_prev;
        }
        n->m_parent = HK_NULL;
    }

    {
        hkArray<Node *> stack;
        stack.pushBack(iter);
        while (stack.getSize())
        {
            Node * current = stack.back();
            Node * child = current->m_firstChild;
            stack.popBack();
            destroyValue(current + 1);
            Node::destroy(current, m_valueSize);
            while (child)
            {
                stack.pushBack(child);
                child = child->m_next;
            }
        }
    }
    return next;
}

int hkTreeBase::getDepth(Node * iter) const
{
    int depth = -1;
    Node * n = iter;
    while (n)
    {
        n = n->m_parent;
        ++depth;
    }
    return depth;
}

int hkTreeBase::getNumChildren(Node * iter) const
{
    int numChildren = 0;
    Node * n = iter->m_firstChild;
    while (n)
    {
        n = n->m_next;
        ++numChildren;
    }
    return numChildren;
}

void const * hkTreeBase::getValue(Node * i) const
{
#line 173
    HK_ASSERT(0x2bcb4e0c, i != HK_NULL);
    return i + 1;
}

hkTreeBase::Node * hkTreeBase::iterGetRoot() const
{
    return m_firstRoot;
}

hkTreeBase::Node * hkTreeBase::iterNext(Node * i) const
{
#line 184
    HK_ASSERT(0x7db36cf5, i != HK_NULL);
    return i->m_next;
}

hkTreeBase::Node * hkTreeBase::iterNextPreOrder(Node * i) const
{
#line 190
    HK_ASSERT(0x273481ab, i != HK_NULL);
    if (i->m_firstChild)
    {
        return i->m_firstChild;
    }
    else
    {
        while (!i->m_next)
        {
            i = i->m_parent;
            if (!i)
            {
                return HK_NULL;
            }
        }
        return i->m_next;
    }
}

hkTreeBase::Node * hkTreeBase::iterParent(Node * i) const
{
#line 211
    HK_ASSERT(0x220a464f, i != HK_NULL);
    return i->m_parent;
}

hkTreeBase::Node * hkTreeBase::iterChildren(Node * i) const
{
#line 217
    HK_ASSERT(0x629c6cf1, i != HK_NULL);
    return i->m_firstChild;
}

hkTreeBase::Node * hkTreeBase::Node::create(int valueSize)
{
    char * buffer = hkAllocateChunk<char>(sizeof(Node) + valueSize, 24);
    return new (buffer) Node();
}

void * hkTreeBase::Node::operator new(unsigned int n, void * storage)
{
#line 13
    HK_ASSERT(0x77bb90a1, n == sizeof(hkTreeBase::Node));
    return storage;
}

hkTreeBase::Node::Node()
    : m_firstChild(HK_NULL), m_lastChild(HK_NULL), m_next(HK_NULL), m_prev(HK_NULL), m_parent(HK_NULL)
{
}

void hkTreeBase::Node::destroy(Node * node, int valueSize)
{
    hkDeallocateChunk(reinterpret_cast<char *>(node), sizeof(Node) + valueSize, 24);
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: hkTreeBase::hkTreeBase(int);
// public: hkTreeBase::~hkTreeBase(void);
// public: struct hkTreeBase::Node * hkTreeBase::append(struct hkTreeBase::Node *, void const *, int);
// public: struct hkTreeBase::Node * hkTreeBase::remove(struct hkTreeBase::Node *, void (*)(void *));
// public: int hkTreeBase::getDepth(struct hkTreeBase::Node *) const;
// public: int hkTreeBase::getNumChildren(struct hkTreeBase::Node *) const;
// public: void const * hkTreeBase::getValue(struct hkTreeBase::Node *) const;
// public: struct hkTreeBase::Node * hkTreeBase::iterGetRoot(void) const;
// public: struct hkTreeBase::Node * hkTreeBase::iterNext(struct hkTreeBase::Node *) const;
// public: struct hkTreeBase::Node * hkTreeBase::iterNextPreOrder(struct hkTreeBase::Node *) const;
// public: struct hkTreeBase::Node * hkTreeBase::iterParent(struct hkTreeBase::Node *) const;
// public: struct hkTreeBase::Node * hkTreeBase::iterChildren(struct hkTreeBase::Node *) const;
// public: static struct hkTreeBase::Node * hkTreeBase::Node::create(int);
// public: static void * hkTreeBase::Node::operator new(unsigned int, void *);
// public: hkTreeBase::Node::Node(void);
// public: static void hkTreeBase::Node::destroy(struct hkTreeBase::Node *, int);
// public: hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>(void);
// public: void hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::pushBack(struct hkTreeBase::Node *const &);
// public: hkArrayBase<struct hkTreeBase::Node *>::hkArrayBase<struct hkTreeBase::Node *>(void);
// public: struct hkTreeBase::Node *& hkArrayBase<struct hkTreeBase::Node *>::back(void);
// public: int hkArrayBase<struct hkTreeBase::Node *>::getSize(void) const;
// public: void hkArrayBase<struct hkTreeBase::Node *>::popBack(int);
// public: void hkArrayBase<struct hkTreeBase::Node *>::_pushBack(class hkMemoryAllocator &, struct hkTreeBase::Node *const &);
// public: hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::~hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<struct hkTreeBase::Node *>::~hkArrayBase<struct hkTreeBase::Node *>(void);
// public: void hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: int hkArrayBase<struct hkTreeBase::Node *>::getCapacity(void) const;
// public: void hkArrayBase<struct hkTreeBase::Node *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: static void hkArrayUtil::destruct<struct hkTreeBase::Node *>(struct hkTreeBase::Node **, int, struct hkTraitBool<1>);
// public: static void hkArrayUtil::constructWithCopy<struct hkTreeBase::Node *>(struct hkTreeBase::Node **, int, struct hkTreeBase::Node *const &, struct hkTraitBool<1>);
// public: void hkArrayBase<struct hkTreeBase::Node *>::clear(void);

//public: hkTreeBase::hkTreeBase(int)
//{
//    mangled_ppc("??0hkTreeBase@@QAA@H@Z");
//};

//public: hkTreeBase::~hkTreeBase(void)
//{
//    mangled_ppc("??1hkTreeBase@@QAA@XZ");
//};

//public: struct hkTreeBase::Node * hkTreeBase::append(struct hkTreeBase::Node *, void const *, int)
//{
//    mangled_ppc("?append@hkTreeBase@@QAAPAUNode@1@PAU21@PBXH@Z");
//};

//public: struct hkTreeBase::Node * hkTreeBase::remove(struct hkTreeBase::Node *, void (*)(void *))
//{
//    mangled_ppc("?remove@hkTreeBase@@QAAPAUNode@1@PAU21@P6AXPAX@Z@Z");
//};

//public: int hkTreeBase::getDepth(struct hkTreeBase::Node *) const
//{
//    mangled_ppc("?getDepth@hkTreeBase@@QBAHPAUNode@1@@Z");
//};

//public: int hkTreeBase::getNumChildren(struct hkTreeBase::Node *) const
//{
//    mangled_ppc("?getNumChildren@hkTreeBase@@QBAHPAUNode@1@@Z");
//};

//public: void const * hkTreeBase::getValue(struct hkTreeBase::Node *) const
//{
//    mangled_ppc("?getValue@hkTreeBase@@QBAPBXPAUNode@1@@Z");
//};

//public: struct hkTreeBase::Node * hkTreeBase::iterGetRoot(void) const
//{
//    mangled_ppc("?iterGetRoot@hkTreeBase@@QBAPAUNode@1@XZ");
//};

//public: struct hkTreeBase::Node * hkTreeBase::iterNext(struct hkTreeBase::Node *) const
//{
//    mangled_ppc("?iterNext@hkTreeBase@@QBAPAUNode@1@PAU21@@Z");
//};

//public: struct hkTreeBase::Node * hkTreeBase::iterNextPreOrder(struct hkTreeBase::Node *) const
//{
//    mangled_ppc("?iterNextPreOrder@hkTreeBase@@QBAPAUNode@1@PAU21@@Z");
//};

//public: struct hkTreeBase::Node * hkTreeBase::iterParent(struct hkTreeBase::Node *) const
//{
//    mangled_ppc("?iterParent@hkTreeBase@@QBAPAUNode@1@PAU21@@Z");
//};

//public: struct hkTreeBase::Node * hkTreeBase::iterChildren(struct hkTreeBase::Node *) const
//{
//    mangled_ppc("?iterChildren@hkTreeBase@@QBAPAUNode@1@PAU21@@Z");
//};

//public: static struct hkTreeBase::Node * hkTreeBase::Node::create(int)
//{
//    mangled_ppc("?create@Node@hkTreeBase@@SAPAU12@H@Z");
//};

//public: static void * hkTreeBase::Node::operator new(unsigned int, void *)
//{
//    mangled_ppc("??2Node@hkTreeBase@@SAPAXIPAX@Z");
//};

//public: hkTreeBase::Node::Node(void)
//{
//    mangled_ppc("??0Node@hkTreeBase@@QAA@XZ");
//};

//public: static void hkTreeBase::Node::destroy(struct hkTreeBase::Node *, int)
//{
//    mangled_ppc("?destroy@Node@hkTreeBase@@SAXPAU12@H@Z");
//};

//public: hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??0?$hkArray@PAUNode@hkTreeBase@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: void hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::pushBack(struct hkTreeBase::Node *const &)
//{
//    mangled_ppc("?pushBack@?$hkArray@PAUNode@hkTreeBase@@UhkContainerHeapAllocator@@@@QAAXABQAUNode@hkTreeBase@@@Z");
//};

//public: hkArrayBase<struct hkTreeBase::Node *>::hkArrayBase<struct hkTreeBase::Node *>(void)
//{
//    mangled_ppc("??0?$hkArrayBase@PAUNode@hkTreeBase@@@@QAA@XZ");
//};

//public: struct hkTreeBase::Node *& hkArrayBase<struct hkTreeBase::Node *>::back(void)
//{
//    mangled_ppc("?back@?$hkArrayBase@PAUNode@hkTreeBase@@@@QAAAAPAUNode@hkTreeBase@@XZ");
//};

//public: int hkArrayBase<struct hkTreeBase::Node *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAUNode@hkTreeBase@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkTreeBase::Node *>::popBack(int)
//{
//    mangled_ppc("?popBack@?$hkArrayBase@PAUNode@hkTreeBase@@@@QAAXH@Z");
//};

//public: void hkArrayBase<struct hkTreeBase::Node *>::_pushBack(class hkMemoryAllocator &, struct hkTreeBase::Node *const &)
//{
//    mangled_ppc("?_pushBack@?$hkArrayBase@PAUNode@hkTreeBase@@@@QAAXAAVhkMemoryAllocator@@ABQAUNode@hkTreeBase@@@Z");
//};

//public: hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::~hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAUNode@hkTreeBase@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<struct hkTreeBase::Node *>::~hkArrayBase<struct hkTreeBase::Node *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAUNode@hkTreeBase@@@@QAA@XZ");
//};

//public: void hkArray<struct hkTreeBase::Node *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAUNode@hkTreeBase@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: int hkArrayBase<struct hkTreeBase::Node *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAUNode@hkTreeBase@@@@QBAHXZ");
//};

//public: void hkArrayBase<struct hkTreeBase::Node *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAUNode@hkTreeBase@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: static void hkArrayUtil::destruct<struct hkTreeBase::Node *>(struct hkTreeBase::Node **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAUNode@hkTreeBase@@@hkArrayUtil@@SAXPAPAUNode@hkTreeBase@@HU?$hkTraitBool@$00@@@Z");
//};

//public: static void hkArrayUtil::constructWithCopy<struct hkTreeBase::Node *>(struct hkTreeBase::Node **, int, struct hkTreeBase::Node *const &, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$constructWithCopy@PAUNode@hkTreeBase@@@hkArrayUtil@@SAXPAPAUNode@hkTreeBase@@HABQAU12@U?$hkTraitBool@$00@@@Z");
//};

//public: void hkArrayBase<struct hkTreeBase::Node *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAUNode@hkTreeBase@@@@QAAXXZ");
//};

