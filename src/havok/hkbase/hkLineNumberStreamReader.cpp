#define HK_LIBRARY_BUILD

#include "havok/hkbase/hkLineNumberStreamReader.h"
#include "havok/hkbase/hkError.h"

#define __FILE_HAVOK__ ".\\System\\Io\\Reader\\LineNumber\\hkLineNumberStreamReader.cpp"

hkLineNumberStreamReader::hkLineNumberStreamReader(hkStreamReader * s)
    : m_stream(s), m_lineNumber(0), m_markedLine(0)
{
#line 16
    HK_ASSERT(0x1437d124, s != HK_NULL);
    m_stream->addReference();
}

hkLineNumberStreamReader::~hkLineNumberStreamReader()
{
    m_stream->removeReference();
}

int hkLineNumberStreamReader::read(void * buffer, int bytes)
{
    int numRead = m_stream->read(buffer, bytes);
    char const * data = static_cast<char const *>(buffer);
    for (int i = 0; i < numRead; ++i)
        m_lineNumber += data[i] == '\n';
    return numRead;
}

hkBool hkLineNumberStreamReader::isOk() const
{
    return m_stream->isOk();
}

hkBool hkLineNumberStreamReader::markSupported() const
{
    return m_stream->markSupported();
}

hkResult hkLineNumberStreamReader::setMark(int markLimit)
{
    hkResult result = m_stream->setMark(markLimit);
    if (result == HK_SUCCESS)
        m_markedLine = m_lineNumber;
    return result;
}

hkResult hkLineNumberStreamReader::rewindToMark()
{
    hkResult result = m_stream->rewindToMark();
    if (result == HK_SUCCESS)
        m_lineNumber = m_markedLine;
    return result;
}
