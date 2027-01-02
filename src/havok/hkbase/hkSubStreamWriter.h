#pragma once
#ifndef __HKSUBSTREAMWRITER_H__
#define __HKSUBSTREAMWRITER_H__

/* ---------- headers */

#include "havok/hkbase/hkStreamWriter.h"

/* ---------- constants */

/* ---------- definitions */

class hkSubStreamWriter : public hkStreamWriter
{
public:
    hkSubStreamWriter(hkStreamWriter * child)
        : m_childStream(child)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/System/Io/Writer/SubStream/hkSubStreamWriter.h"
#line 26
        HK_ASSERT(0xaa36a77f, child);
#pragma pop_macro("__FILE_HAVOK__")
        m_startOffset = m_childStream->tell();
    }

    hkSubStreamWriter(hkStreamWriter * child, int offset)
        : m_childStream(child), m_startOffset(offset)
    {
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/System/Io/Writer/SubStream/hkSubStreamWriter.h"
#line 34
        HK_ASSERT(0xaa36a77f, child);
#pragma pop_macro("__FILE_HAVOK__")
    }

    virtual hkBool isOk() const
    {
        return m_childStream->isOk();
    }

    virtual int write(void const * buf, int nbytes)
    {
        return m_childStream->write(buf, nbytes);
    }

    virtual void flush()
    {
        m_childStream->flush();
    }

    virtual hkBool seekTellSupported() const
    {
        return m_childStream->seekTellSupported();
    }

    virtual hkResult seek(int offset, hkStreamWriter::SeekWhence whence)
    {
        int realOffset = (whence == STREAM_SET)
            ? m_startOffset + offset
            : offset;
        return m_childStream->seek(realOffset, whence);
    }

    virtual int tell() const
    {
        return m_childStream->tell() - m_startOffset;
    }

protected:
    hkStreamWriter * m_childStream;
    int m_startOffset;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKSUBSTREAMWRITER_H__
