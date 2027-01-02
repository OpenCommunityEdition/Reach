#pragma once
#ifndef __HKTREE_H__
#define __HKTREE_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class hkTreeBase
{
public:
    struct Node
    {
        Node();
        static Node * create(int valueSize);
        static void destroy(Node * node, int valueSize);
        static void * operator new(unsigned int n, void * storage);

        Node * m_firstChild;
        Node * m_lastChild;
        Node * m_next;
        Node * m_prev;
        Node * m_parent;
    };

    explicit hkTreeBase(int valueSize);
    ~hkTreeBase();
    Node * append(Node * iter, void const * value, int valueSize);
    Node * remove(Node * iter, void (*destroyValue)(void *));
    int getDepth(Node * iter) const;
    int getNumChildren(Node * iter) const;
    void const * getValue(Node * i) const;
    Node * iterGetRoot() const;
    Node * iterNext(Node * i) const;
    Node * iterNextPreOrder(Node * i) const;
    Node * iterParent(Node * i) const;
    Node * iterChildren(Node * i) const;

private:
    Node * m_firstRoot;
    Node * m_lastRoot;
    int m_valueSize;
};

template<typename T>
class hkTree
{
public:
    typedef hkTreeBase::Node * Iterator;
    typedef void (*destructFunc)(void *);

    inline hkTree(destructFunc destruct) : m_destruct(destruct), m_tree(sizeof(T)) {}
    inline ~hkTree() { clear(); }
    inline void clear()
    {
        Iterator i = m_tree.iterGetRoot();
        while (i != HK_NULL)
        {
            i = m_tree.remove(i, m_destruct);
        }
    }
    Iterator append(Iterator parent, T const & value) { return m_tree.append(parent, &value, sizeof(T)); }
    T const & getValue(Iterator i) const { return *static_cast<T const *>(m_tree.getValue(i)); }
    Iterator iterGetRoot() const { return m_tree.iterGetRoot(); }
    Iterator iterParent(Iterator i) const { return m_tree.iterParent(i); }

private:
    destructFunc m_destruct;
    hkTreeBase m_tree;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKTREE_H__
