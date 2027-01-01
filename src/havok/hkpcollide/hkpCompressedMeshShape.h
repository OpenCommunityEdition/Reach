#pragma once
#ifndef __HKPCOMPRESSEDMESHSHAPE_H__
#define __HKPCOMPRESSEDMESHSHAPE_H__

/* ---------- headers */

#include "havok/hkpcollide/hkpShapeCollection.h"

/* ---------- constants */

/* ---------- definitions */

class hkpCompressedMeshShape : public hkpShapeCollection
{
public:
    struct ConvexPiece;

    explicit hkpCompressedMeshShape(hkFinishLoadedObjectFlag flag);
    virtual ~hkpCompressedMeshShape();
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __HKPCOMPRESSEDMESHSHAPE_H__

