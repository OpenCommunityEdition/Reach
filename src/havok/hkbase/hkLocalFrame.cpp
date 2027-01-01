/* ---------- headers */

#include "havok\hkbase\hkLocalFrame.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void hkLocalFrame::getTransformToRoot(hkTransform & transform) const
{
    hkLocalFrame const * parent = getParentFrame();
    if (parent)
    {
        hkTransform parentTransform;
        getParentFrame()->getTransformToRoot(parentTransform);
        hkTransform local;
        getLocalTransform(local);
        transform.setMul(parentTransform, local);
    }
    else
    {
        getLocalTransform(transform);
    }
}

void hkLocalFrame::getPositionInRoot(hkVector4 & position) const
{
    getLocalPosition(position);
    hkLocalFrame const * parent = getParentFrame();
    while (parent)
    {
        hkTransform local;
        parent->getLocalTransform(local);
        position.setTransformedPos(local, position);
        parent = parent->getParentFrame();
    }
}

void hkLocalFrame::getLocalPosition(hkVector4 & position) const
{
    hkTransform local;
    getLocalTransform(local);
    position = local.getTranslation();
}

hkSimpleLocalFrame::~hkSimpleLocalFrame()
{
    int numChildren = m_children.getSize();
    for (int i = 0; i < numChildren; ++i)
    {
        m_children[i]->removeReference();
    }
    if (m_group)
    {
        m_group->removeReference();
    }
}

void hkSimpleLocalFrame::getLocalTransform(hkTransform & transform) const
{
    transform = m_transform;
}

void hkSimpleLocalFrame::setLocalTransform(hkTransform const & transform)
{
    m_transform = transform;
}

void hkSimpleLocalFrame::getLocalPosition(hkVector4 & position) const
{
    position = m_transform.getTranslation();
}

void hkSimpleLocalFrame::getNearbyFrames(hkVector4 const & position, float maxDistance, hkLocalFrameCollector & collector) const
{
    float distance = position.distanceTo3(m_transform.getTranslation());
    if (distance <= maxDistance)
    {
        collector.addFrame(this, distance);
    }

    int numChildren = m_children.getSize();
    if (numChildren > 0)
    {
        hkVector4 localPosition;
        localPosition.setTransformedInversePos(m_transform, position);
        for (int i = 0; i < m_children.getSize(); ++i)
        {
            m_children[i]->getNearbyFrames(localPosition, maxDistance, collector);
        }
    }
}

void hkSimpleLocalFrame::setGroup(hkLocalFrameGroup const * group)
{
    if (group)
    {
        group->addReference();
    }
    if (m_group)
    {
        m_group->removeReference();
    }
    m_group = group;
}

int hkSimpleLocalFrame::getNumChildFrames() const
{
    return m_children.getSize();
}

hkLocalFrame * hkSimpleLocalFrame::getChildFrame(int index) const
{
    return m_children[index];
}


/* ---------- private code */

/* ---------- reverse engineering */

// public: void hkLocalFrame::getTransformToRoot(class hkTransform &) const;
// public: void hkLocalFrame::getPositionInRoot(class hkVector4&) const;
// public: virtual void hkLocalFrame::getLocalPosition(class hkVector4&) const;
// public: virtual hkSimpleLocalFrame::~hkSimpleLocalFrame(void);
// public: virtual void hkSimpleLocalFrame::getLocalTransform(class hkTransform &) const;
// public: virtual void hkSimpleLocalFrame::setLocalTransform(class hkTransform const &);
// public: virtual void hkSimpleLocalFrame::getLocalPosition(class hkVector4&) const;
// public: virtual void hkSimpleLocalFrame::getNearbyFrames(class hkVector4const &, float, class hkLocalFrameCollector &) const;
// public: virtual void hkSimpleLocalFrame::setGroup(class hkLocalFrameGroup const *);
// public: virtual int hkSimpleLocalFrame::getNumChildFrames(void) const;
// public: virtual class hkLocalFrame * hkSimpleLocalFrame::getChildFrame(int) const;
// public: class hkLocalFrame *const & hkArrayBase<class hkLocalFrame *>::operator[](int) const;
// public: class hkLocalFrame *& hkArrayBase<class hkLocalFrame *>::operator[](int);
// public: int hkArrayBase<class hkLocalFrame *>::getSize(void) const;
// public: hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>::~hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>(void);
// public: hkArrayBase<class hkLocalFrame *>::~hkArrayBase<class hkLocalFrame *>(void);
// public: void hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>::clearAndDeallocate(void);
// public: void hkArrayBase<class hkLocalFrame *>::_clearAndDeallocate(class hkMemoryAllocator &);
// public: int hkArrayBase<class hkLocalFrame *>::getCapacity(void) const;
// public: void hkArrayBase<class hkLocalFrame *>::clear(void);
// public: static void hkArrayUtil::destruct<class hkLocalFrame *>(class hkLocalFrame **, int, struct hkTraitBool<1>);
// public: class hkSimdReal hkVector4::distanceTo3(class hkVector4const &) const;

//public: void hkLocalFrame::getTransformToRoot(class hkTransform &) const
//{
//    mangled_ppc("?getTransformToRoot@hkLocalFrame@@QBAXAAVhkTransform@@@Z");
//};

//public: void hkLocalFrame::getPositionInRoot(class hkVector4&) const
//{
//    mangled_ppc("?getPositionInRoot@hkLocalFrame@@QBAXAAVhkVector4@@@Z");
//};

//public: virtual void hkLocalFrame::getLocalPosition(class hkVector4&) const
//{
//    mangled_ppc("?getLocalPosition@hkLocalFrame@@UBAXAAVhkVector4@@@Z");
//};

//public: virtual hkSimpleLocalFrame::~hkSimpleLocalFrame(void)
//{
//    mangled_ppc("??1hkSimpleLocalFrame@@UAA@XZ");
//};

//public: virtual void hkSimpleLocalFrame::getLocalTransform(class hkTransform &) const
//{
//    mangled_ppc("?getLocalTransform@hkSimpleLocalFrame@@UBAXAAVhkTransform@@@Z");
//};

//public: virtual void hkSimpleLocalFrame::setLocalTransform(class hkTransform const &)
//{
//    mangled_ppc("?setLocalTransform@hkSimpleLocalFrame@@UAAXABVhkTransform@@@Z");
//};

//public: virtual void hkSimpleLocalFrame::getLocalPosition(class hkVector4&) const
//{
//    mangled_ppc("?getLocalPosition@hkSimpleLocalFrame@@UBAXAAVhkVector4@@@Z");
//};

//public: virtual void hkSimpleLocalFrame::getNearbyFrames(class hkVector4const &, float, class hkLocalFrameCollector &) const
//{
//    mangled_ppc("?getNearbyFrames@hkSimpleLocalFrame@@UBAXABVhkVector4@@MAAVhkLocalFrameCollector@@@Z");
//};

//public: virtual void hkSimpleLocalFrame::setGroup(class hkLocalFrameGroup const *)
//{
//    mangled_ppc("?setGroup@hkSimpleLocalFrame@@UAAXPBVhkLocalFrameGroup@@@Z");
//};

//public: virtual int hkSimpleLocalFrame::getNumChildFrames(void) const
//{
//    mangled_ppc("?getNumChildFrames@hkSimpleLocalFrame@@UBAHXZ");
//};

//public: virtual class hkLocalFrame * hkSimpleLocalFrame::getChildFrame(int) const
//{
//    mangled_ppc("?getChildFrame@hkSimpleLocalFrame@@UBAPAVhkLocalFrame@@H@Z");
//};

//public: class hkLocalFrame *const & hkArrayBase<class hkLocalFrame *>::operator[](int) const
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkLocalFrame@@@@QBAABQAVhkLocalFrame@@H@Z");
//};

//public: class hkLocalFrame *& hkArrayBase<class hkLocalFrame *>::operator[](int)
//{
//    mangled_ppc("??A?$hkArrayBase@PAVhkLocalFrame@@@@QAAAAPAVhkLocalFrame@@H@Z");
//};

//public: int hkArrayBase<class hkLocalFrame *>::getSize(void) const
//{
//    mangled_ppc("?getSize@?$hkArrayBase@PAVhkLocalFrame@@@@QBAHXZ");
//};

//public: hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>::~hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>(void)
//{
//    mangled_ppc("??1?$hkArray@PAVhkLocalFrame@@UhkContainerHeapAllocator@@@@QAA@XZ");
//};

//public: hkArrayBase<class hkLocalFrame *>::~hkArrayBase<class hkLocalFrame *>(void)
//{
//    mangled_ppc("??1?$hkArrayBase@PAVhkLocalFrame@@@@QAA@XZ");
//};

//public: void hkArray<class hkLocalFrame *, struct hkContainerHeapAllocator>::clearAndDeallocate(void)
//{
//    mangled_ppc("?clearAndDeallocate@?$hkArray@PAVhkLocalFrame@@UhkContainerHeapAllocator@@@@QAAXXZ");
//};

//public: void hkArrayBase<class hkLocalFrame *>::_clearAndDeallocate(class hkMemoryAllocator &)
//{
//    mangled_ppc("?_clearAndDeallocate@?$hkArrayBase@PAVhkLocalFrame@@@@QAAXAAVhkMemoryAllocator@@@Z");
//};

//public: int hkArrayBase<class hkLocalFrame *>::getCapacity(void) const
//{
//    mangled_ppc("?getCapacity@?$hkArrayBase@PAVhkLocalFrame@@@@QBAHXZ");
//};

//public: void hkArrayBase<class hkLocalFrame *>::clear(void)
//{
//    mangled_ppc("?clear@?$hkArrayBase@PAVhkLocalFrame@@@@QAAXXZ");
//};

//public: static void hkArrayUtil::destruct<class hkLocalFrame *>(class hkLocalFrame **, int, struct hkTraitBool<1>)
//{
//    mangled_ppc("??$destruct@PAVhkLocalFrame@@@hkArrayUtil@@SAXPAPAVhkLocalFrame@@HU?$hkTraitBool@$00@@@Z");
//};

//public: class hkSimdReal hkVector4::distanceTo3(class hkVector4const &) const
//{
//    mangled_ppc("?distanceTo3@hkVector4@@QBA?AVhkSimdReal@@ABV1@@Z");
//};

