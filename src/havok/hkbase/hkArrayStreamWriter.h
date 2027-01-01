#pragma once
#ifndef __HKARRAYSTREAMWRITER_H__
#define __HKARRAYSTREAMWRITER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

#include "havok/hkbase/hkStreamWriter.h"
#include "havok/hkbase/hkArrayUtil.h"

#include "havok/hkbase/hkStreamReader.h"

class hkMemoryTrack
{
public:
    explicit hkMemoryTrack(int sectorSize);
    ~hkMemoryTrack();
    static void operator delete(void * pointer);
    int getSize() const;
    void clear();
    void write(void const * data, int bytes);
    void appendByMove(hkMemoryTrack * other);
    void read(void * data, int numBytes, int offset) const;

private:
    int m_sectorSize;
    int m_numBytesLastSector;
    hkArray<hkUint8 *> m_sectors;
};

class hkMemoryTrackStreamWriter : public hkStreamWriter
{
public:
    enum TrackOwnership { TAKE_OWNERSHIP, TRACK_INPLACE };
    hkMemoryTrackStreamWriter(hkMemoryTrack * track, TrackOwnership ownership);
    virtual ~hkMemoryTrackStreamWriter();
    virtual void clear();
    virtual int write(void const * data, int bytes);
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

private:
    hkMemoryTrack * m_track;
    TrackOwnership m_ownership;
};

class hkMemoryTrackStreamReader : public hkStreamReader
{
public:
    enum MemoryType { MEMORY_COPY, MEMORY_TAKE, MEMORY_INPLACE };
    hkMemoryTrackStreamReader(hkMemoryTrack const * track, MemoryType type);
    virtual ~hkMemoryTrackStreamReader();
    virtual int read(void * buffer, int bytes);
    virtual int skip(int bytes);
    virtual hkBool isOk() const;
    virtual hkBool markSupported() const;
    virtual hkResult setMark(int markLimit);
    virtual hkResult rewindToMark();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;

private:
    hkMemoryTrack const * m_track;
    int m_position;
    MemoryType m_memoryType;
};

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    enum ArrayOwnership
    {
        TAKE_OWNERSHIP,
        ARRAY_INPLACE
    };

    hkArrayStreamWriter(hkArray<char> * array, ArrayOwnership ownership);
    virtual ~hkArrayStreamWriter();
    void nullTerminate();
    virtual void clear();
    virtual int write(void const * buffer, int bytes);
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int offset, SeekWhence whence);
    virtual int tell() const;
    virtual void calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const;
    virtual hkClass const * getClassType() const;

private:
    hkArray<char> * m_arr;
    int m_offset;
    ArrayOwnership m_ownership;
};

extern hkClass const hkArrayStreamWriterClass;

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKARRAYSTREAMWRITER_H__

