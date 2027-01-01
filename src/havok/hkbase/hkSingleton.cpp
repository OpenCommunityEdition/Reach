/* ---------- headers */

#include "havok\hkbase\hkSingleton.h"

#include "havok\hkbase\hkStringMap.h"
#include "havok\hkbase\hkString.h"
#include "havok\hkbase\hkReferencedObject.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkSingletonInitNode * hkSingletonInitList = 0;

void hkSingletonInitNode::populate(hkSingletonInitNode * list, hkSingletonInitNode const * source)
{
    hkStringMap<hkSingletonInitNode const *> byName;
    for (hkSingletonInitNode const * entry = source; entry; entry = entry->m_next)
        byName.insert(entry->m_name, entry);

    for (hkSingletonInitNode * node = list; node; node = node->m_next)
    {
        hkSingletonInitNode const * match = byName.getWithDefault(node->m_name, 0);
        if (match)
        {
            *node->m_instance = *match->m_instance;
            if (*node->m_instance)
                static_cast<hkReferencedObject *>(*node->m_instance)->addReferenceLockUnchecked();
        }
    }
}

void hkSingletonInitNode::depopulate(hkSingletonInitNode * list, hkSingletonInitNode const * source)
{
    hkStringMap<hkSingletonInitNode const *> byName;
    for (hkSingletonInitNode const * entry = source; entry; entry = entry->m_next)
        byName.insert(entry->m_name, entry);

    for (hkSingletonInitNode * node = list; node; node = node->m_next)
    {
        hkSingletonInitNode const * match = byName.getWithDefault(node->m_name, 0);
        if (match)
        {
            if (*node->m_instance)
                static_cast<hkReferencedObject *>(*node->m_instance)->removeReferenceLockUnchecked();
            *node->m_instance = 0;
        }
    }
}

hkSingletonInitNode * hkSingletonInitNode::findByName(char const * name)
{
    if (m_name && hkString::strCmp(name, m_name) == 0)
        return this;
    if (m_next)
        return m_next->findByName(name);
    return 0;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct hkSingletonInitNode *hkSingletonInitList; // "?hkSingletonInitList@@3PAUhkSingletonInitNode@@A"

// public: static void hkSingletonInitNode::populate(struct hkSingletonInitNode *, struct hkSingletonInitNode const *);
// public: static void hkSingletonInitNode::depopulate(struct hkSingletonInitNode *, struct hkSingletonInitNode const *);
// public: struct hkSingletonInitNode * hkSingletonInitNode::findByName(char const *);
// public: hkStringMap<struct hkSingletonInitNode const *>::~hkStringMap<struct hkSingletonInitNode const *>(void);
// public: hkStringMap<struct hkSingletonInitNode const *>::hkStringMap<struct hkSingletonInitNode const *>(void);
// public: void hkStringMap<struct hkSingletonInitNode const *>::insert(char const *, struct hkSingletonInitNode const *);
// public: struct hkSingletonInitNode const * hkStringMap<struct hkSingletonInitNode const *>::getWithDefault(char const *, struct hkSingletonInitNode const *) const;

//public: static void hkSingletonInitNode::populate(struct hkSingletonInitNode *, struct hkSingletonInitNode const *)
//{
//    mangled_ppc("?populate@hkSingletonInitNode@@SAXPAU1@PBU1@@Z");
//};

//public: static void hkSingletonInitNode::depopulate(struct hkSingletonInitNode *, struct hkSingletonInitNode const *)
//{
//    mangled_ppc("?depopulate@hkSingletonInitNode@@SAXPAU1@PBU1@@Z");
//};

//public: struct hkSingletonInitNode * hkSingletonInitNode::findByName(char const *)
//{
//    mangled_ppc("?findByName@hkSingletonInitNode@@QAAPAU1@PBD@Z");
//};

//public: hkStringMap<struct hkSingletonInitNode const *>::~hkStringMap<struct hkSingletonInitNode const *>(void)
//{
//    mangled_ppc("??1?$hkStringMap@PBUhkSingletonInitNode@@@@QAA@XZ");
//};

//public: hkStringMap<struct hkSingletonInitNode const *>::hkStringMap<struct hkSingletonInitNode const *>(void)
//{
//    mangled_ppc("??0?$hkStringMap@PBUhkSingletonInitNode@@@@QAA@XZ");
//};

//public: void hkStringMap<struct hkSingletonInitNode const *>::insert(char const *, struct hkSingletonInitNode const *)
//{
//    mangled_ppc("?insert@?$hkStringMap@PBUhkSingletonInitNode@@@@QAAXPBDPBUhkSingletonInitNode@@@Z");
//};

//public: struct hkSingletonInitNode const * hkStringMap<struct hkSingletonInitNode const *>::getWithDefault(char const *, struct hkSingletonInitNode const *) const
//{
//    mangled_ppc("?getWithDefault@?$hkStringMap@PBUhkSingletonInitNode@@@@QBAPBUhkSingletonInitNode@@PBDPBU2@@Z");
//};

