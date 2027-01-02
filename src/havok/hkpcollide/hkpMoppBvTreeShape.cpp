#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS

/* ---------- headers */

#include "havok\hkpcollide\hkpMoppBvTreeShape.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkError.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkStatisticsCollector.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpinternal/hkpMoppCode.h"
#include "havok/hkpinternal/hkpMoppObbVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppLongRayVirtualMachine.h"
#include "havok/hkpinternal/hkpMoppRayBundleVirtualMachine.h"

#define __FILE_HAVOK__ ".\\Shape\\Compound\\Tree\\Mopp\\hkpMoppBvTreeShape.cpp"

/* ---------- constants */

static const int HK_SPU_MAXIMUM_SHAPE_SIZE = 256;

/* ---------- definitions */

inline hkpBvTreeShape::hkpBvTreeShape(hkpShapeType type, BvTreeType treeType)
    : hkpShape(type)
    , m_bvTreeType(treeType)
{
}

inline hkpMoppObbVirtualMachine::hkpMoppObbVirtualMachine()
{
}

inline hkpMoppObbVirtualMachine::~hkpMoppObbVirtualMachine()
{
}

inline float hkpMoppCode::CodeInfo::getScale() const
{
    return m_offset(3);
}

inline void hkpMoppCode::initialize(CodeInfo const & info, hkUint8 const * data, int size)
{
    m_info = info;
    m_data.setOwnedData(const_cast<hkUint8 *>(data), size, size);
}

inline int hkpMoppVirtualMachine::getNumHits() const
{
    return m_primitives->getSize();
}

inline hkpMoppLongRayVirtualMachine::hkpMoppLongRayVirtualMachine()
{
}

inline hkpMoppLongRayVirtualMachine::~hkpMoppLongRayVirtualMachine()
{
}

inline hkpMoppRayBundleVirtualMachine::hkpMoppRayBundleVirtualMachine()
{
}

inline hkpMoppRayBundleVirtualMachine::~hkpMoppRayBundleVirtualMachine()
{
}

inline hkpCdBody::hkpCdBody(hkpCdBody const * parent)
{
    m_parent = parent;
    m_motion = parent->m_motion;
}

/* ---------- globals */

extern char const * const HK_MOPP_CODE_ERROR = "You can not supply a null MoppCode. Was the Mopp setup correctly?.";

/* ---------- public code */

#line 32
hkMoppBvTreeShapeBase::hkMoppBvTreeShapeBase(hkpShapeType type, hkpMoppCode const * code)
    : hkpBvTreeShape(type, BVTREE_MOPP)
    , m_code(code)
{
    HK_ASSERT2(0xcf45fedb, m_code, HK_MOPP_CODE_ERROR);
    m_code->addReference();
    m_codeInfoCopy = code->m_info.m_offset;
    m_moppData = code->m_data.begin();
    m_moppDataSize = code->getCodeSize();
}

#line 46
void hkMoppBvTreeShapeBase::queryObb(hkTransform const & obbToMopp, hkVector4 const & extent, float tolerance, hkArray<unsigned int> & hits) const
{
    hkpMoppObbVirtualMachine vm;
    HK_ASSERT2(0xcf45fedd, m_code, HK_MOPP_CODE_ERROR);
    vm.queryObb(m_code, obbToMopp, extent, tolerance, reinterpret_cast<hkArray<hkpMoppPrimitiveInfo> *>(&hits));
}

#line 53
void hkMoppBvTreeShapeBase::queryAabb(hkAabb const & aabb, hkArray<unsigned int> & hits) const
{
    hkpMoppCode::CodeInfo const * codeInfo = reinterpret_cast<hkpMoppCode::CodeInfo const *>(&m_codeInfoCopy);
    float moppScale = static_cast<float>(1 << 24) / codeInfo->getScale();
    hkVector4 maxSize;
    maxSize.setAll(moppScale);
    hkVector4 scaleVec;
    scaleVec.setAdd4(codeInfo->m_offset, maxSize);
    hkAabb clippedAabb;
    clippedAabb.m_min.setMax4(codeInfo->m_offset, aabb.m_min);
    clippedAabb.m_max.setMin4(scaleVec, aabb.m_max);

    hkpMoppObbVirtualMachine vm;
    HK_ASSERT2(0xcf45fede, m_code, HK_MOPP_CODE_ERROR);
    vm.queryAabb(m_code, clippedAabb, reinterpret_cast<hkArray<hkpMoppPrimitiveInfo> *>(&hits));
}

#line 72
unsigned int hkMoppBvTreeShapeBase::queryAabbImpl(hkAabb const & aabb, unsigned int * hits, int maxNumKeys) const
{
    hkMoppBvTreeShapeBase const * shape = this;
    int codeBufSize = 64;
    char buffer[64];
    hkpMoppCode * code = reinterpret_cast<hkpMoppCode *>((reinterpret_cast<unsigned int>(buffer) + 15) & ~15);
    hkpMoppCode::CodeInfo const * codeInfo = reinterpret_cast<hkpMoppCode::CodeInfo const *>(&shape->m_codeInfoCopy);
    code->initialize(*codeInfo, shape->m_moppData, shape->m_moppDataSize);

    float maxExtent = static_cast<float>(1 << 24) / codeInfo->getScale();
    hkVector4 maxSize;
    maxSize.setAll(maxExtent);
    hkVector4 scaleVec;
    scaleVec.setAdd4(codeInfo->m_offset, maxSize);
    hkAabb clippedAabb;
    clippedAabb.m_min.setMax4(codeInfo->m_offset, aabb.m_min);
    clippedAabb.m_max.setMin4(scaleVec, aabb.m_max);

    hkpMoppObbVirtualMachine moppAabbVm;
    hkArray<unsigned int> hitArray(hits, 0, maxNumKeys);
    moppAabbVm.queryAabb(code, clippedAabb, reinterpret_cast<hkArray<hkpMoppPrimitiveInfo> *>(&hitArray));
    if (moppAabbVm.getNumHits() > maxNumKeys)
    {
        HK_WARN(0x67756543, "Hit array is too small and some hkpShapeKeys have been ignored.");
    }
    return moppAabbVm.getNumHits();
}

hkpMoppBvTreeShape::hkpMoppBvTreeShape(hkpShapeCollection const * collection, hkpMoppCode const * code)
    : hkMoppBvTreeShapeBase(HK_SHAPE_MOPP, code)
    , m_child(collection, hkpShapeContainer::REFERENCE_POLICY_INCREMENT)
{
}

hkpMoppBvTreeShape::~hkpMoppBvTreeShape()
{
}

void hkpMoppBvTreeShape::getAabbImpl(hkTransform const & localToWorld, float tolerance, hkAabb & out) const
{
    hkpMoppBvTreeShape const * shape = this;
    shape->getShapeCollection()->getAabb(localToWorld, tolerance, out);
}

hkBool hkpMoppBvTreeShape::castRayImpl(hkpShapeRayCastInput const & input, hkpShapeRayCastOutput & results) const
{
    hkpMoppBvTreeShape const * shape = this;
    HK_MONITOR_TIMER("TtrcMopp");
    hkpMoppLongRayVirtualMachine rayVm;
    results.changeLevel(1);

    int codeBufSize = 64;
    char buffer[64];
    hkpMoppCode * code = reinterpret_cast<hkpMoppCode *>((reinterpret_cast<unsigned int>(buffer) + 15) & ~15);
    hkpMoppCode::CodeInfo const * codeInfo = reinterpret_cast<hkpMoppCode::CodeInfo const *>(&shape->m_codeInfoCopy);
    code->initialize(*codeInfo, shape->m_moppData, shape->m_moppDataSize);

    hkBool cmp = rayVm.queryLongRay(shape->getShapeCollection(), code, input, results);
    results.changeLevel(-1);
    if (cmp)
    {
        results.setKey(0);
    }
    HK_MONITOR_TIMER("Et");
    return cmp;
}

hkVector4Comparison hkpMoppBvTreeShape::castRayBundleImpl(hkpShapeRayBundleCastInput const & input, hkpShapeRayBundleCastOutput & results, hkVector4Comparison const & mask) const
{
    hkpMoppBvTreeShape const * shape = this;
    HK_MONITOR_TIMER("TtrcBundleMopp");
    hkpMoppRayBundleVirtualMachine rayBundleVm;
    for (int i = 0; i < 4; ++i)
    {
        results.m_outputs[i].changeLevel(1);
    }

    int codeBufSize = 64;
    char buffer[64];
    hkpMoppCode * code = reinterpret_cast<hkpMoppCode *>((reinterpret_cast<unsigned int>(buffer) + 15) & ~15);
    hkpMoppCode::CodeInfo const * codeInfo = reinterpret_cast<hkpMoppCode::CodeInfo const *>(&shape->m_codeInfoCopy);
    code->initialize(*codeInfo, shape->m_moppData, shape->m_moppDataSize);

    hkVector4Comparison resMask = rayBundleVm.queryRayBundle(shape->getShapeCollection(), code, input, results, mask);
    for (int i = 0; i < 4; ++i)
    {
        results.m_outputs[i].changeLevel(-1);
        if (resMask.anyIsSet(hkVector4Comparison::s_components[i]))
        {
            results.m_outputs[i].setKey(0);
        }
    }
    HK_MONITOR_TIMER("Et");
    return resMask;
}

void hkpMoppBvTreeShape::castRayWithCollectorImpl(hkpShapeRayCastInput const & input, hkpCdBody const & cdBody, hkpRayHitCollector & collector) const
{
    hkpMoppBvTreeShape const * shape = this;
    HK_MONITOR_TIMER("TtrcMopp");
    hkpMoppLongRayVirtualMachine rayVm;
    hkpCdBody tmpBody(&cdBody);

    int codeBufSize = 64;
    char buffer[64];
    hkpMoppCode * code = reinterpret_cast<hkpMoppCode *>((reinterpret_cast<unsigned int>(buffer) + 15) & ~15);
    hkpMoppCode::CodeInfo const * codeInfo = reinterpret_cast<hkpMoppCode::CodeInfo const *>(&shape->m_codeInfoCopy);
    code->initialize(*codeInfo, shape->m_moppData, shape->m_moppDataSize);

    tmpBody.setShape(getShapeCollection(), 0);
    rayVm.queryLongRay(getShapeCollection(), code, input, tmpBody, collector);
    HK_MONITOR_TIMER("Et");
}

void hkpMoppBvTreeShape::calcContentStatistics(hkStatisticsCollector * collector, hkClass const * cls) const
{
    collector->addReferencedObject("Mesh", m_child.getChild(), 0);
    collector->addReferencedObject("Mopp", m_code, 0);
    hkpBvTreeShape::calcContentStatistics(collector, &hkpBvTreeShapeClass);
}

#line 274
int hkpMoppBvTreeShape::calcSizeForSpu(CalcSizeForSpuInput const & input, int spuBufferSizeLeft) const
{
    if (m_code->m_buildType == hkpMoppCode::BUILT_WITHOUT_CHUNK_SUBDIVISION)
    {
        HK_WARN(0xdafe5c0d, "Can't put this shape onto the SPU. You should build the Mopp with hkpMoppCompilerInput::m_enableChunkSubdivision = true.");
        return -1;
    }

    int childSize = m_child.getChild()->calcSizeForSpu(input, HK_SPU_MAXIMUM_SHAPE_SIZE);
    if (childSize < 0)
    {
#line 286
        HK_WARN(0xdbc05911, "hkpMoppBvTreeShape child cannot be processed on SPU.");
        return -1;
    }
    if (childSize > HK_SPU_MAXIMUM_SHAPE_SIZE)
    {
#line 293
        HK_WARN(0xdbc05912, "hkpMoppBvTreeShape child will not fit on SPU.");
        return -1;
    }
    const_cast<hkpMoppBvTreeShape *>(this)->m_childSize = childSize;
    return sizeof(hkpMoppBvTreeShape);
}
