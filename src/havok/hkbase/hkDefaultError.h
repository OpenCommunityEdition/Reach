#pragma once
#ifndef __HKDEFAULTERROR_H__
#define __HKDEFAULTERROR_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkArrayInline.h"
#include "havok/hkbase/hkPointerMap.h"

#include "havok/hkbase/hkSingleton.h"

template<typename T>
inline void hkSingleton<T>::replaceInstance(T * instance)
{
    if (s_instance)
        s_instance->removeReferenceLockUnchecked();
    s_instance = instance;
}

class hkDefaultError : public hkError
{
public:
    typedef void (*ReportFunction)(char const *, void *);

    hkDefaultError(ReportFunction report, void * context);
    virtual int message(Message m, int id, char const * description, char const * file, int line);
    virtual void setEnabled(int id, hkBool enabled);
    virtual hkBool isEnabled(int id);
    virtual void enableAll();
    virtual void sectionBegin(int id, char const * name);
    virtual void sectionEnd();

protected:
    void showMessage(char const * type, int id, char const * description, char const * file, int line, hkBool trace);

    hkPointerMap<int, int> m_disabled;
    hkArray<int> m_sectionIds;
    ReportFunction m_report;
    void * m_context;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKDEFAULTERROR_H__

