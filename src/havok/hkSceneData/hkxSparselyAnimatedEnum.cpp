/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok\hkSceneData\hkxSparselyAnimatedEnum.h"

#include "havok/hkbase/hkString.h"
#include "havok/hkbase/hkArrayInline.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkResult hkxEnum::getNameOfValue(int value, char const ** name) const
{
    for (int i = 0; i < m_items.getSize(); ++i)
    {
        if (m_items[i].m_value == value)
        {
            *name = m_items[i].m_name;
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}

hkResult hkxEnum::getValueOfName(char const * name, int * value) const
{
    for (int i = 0; i < m_items.getSize(); ++i)
    {
        if (hkString::strCasecmp(name, m_items[i].m_name) == 0)
        {
            *value = m_items[i].m_value;
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: enum hkResult hkxEnum::getNameOfValue(int, char const **) const;
// public: enum hkResult hkxEnum::getValueOfName(char const *, int *) const;
// public: struct hkxEnum::Item const & hkArrayBase<struct hkxEnum::Item>::operator[](int) const;
// public: int hkArrayBase<struct hkxEnum::Item>::getSize(void) const;

//public: enum hkResult hkxEnum::getNameOfValue(int, char const **) const
//{
//    mangled_ppc("?getNameOfValue@hkxEnum@@QBA?AW4hkResult@@HPAPBD@Z");
//};

//public: enum hkResult hkxEnum::getValueOfName(char const *, int *) const
//{
//    mangled_ppc("?getValueOfName@hkxEnum@@QBA?AW4hkResult@@PBDPAH@Z");
//};

//public: struct hkxEnum::Item const & hkArrayBase<struct hkxEnum::Item>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@UItem@hkxEnum@@@@QBAABUItem@hkxEnum@@H@Z");
//};

//public: int hkArrayBase<struct hkxEnum::Item>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@UItem@hkxEnum@@@@QBAHXZ");
//};

