/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#include "havok/hkbase/hkError.h"

#include "havok\hkpinternal\hkpMoppShapeMediator.h"

/* ---------- constants */

#define __FILE_HAVOK__ ".\\Collide\\Mopp\\Builder\\Mediator\\Shape\\hkpMoppShapeMediator.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpMoppShapeMediator::hkpMoppShapeMediator(hkpShapeContainer const * container)
{
    m_container = container;
    m_numPrimitives = m_container->getNumChildShapes();
}

hkpMoppShapeMediator::~hkpMoppShapeMediator()
{
    m_container = HK_NULL;
}

void hkpMoppShapeMediator::setSplittingPlaneDirections(const hkpMoppSplittingPlaneDirection *, int)
{
    // This mediator projects each shape on demand and stores no direction cache.
}

int hkpMoppShapeMediator::getPrimitiveProperties(const hkpMoppCompilerPrimitive & primitive, unsigned int properties[])
{
    unsigned int property = primitive.m_property;
    properties[0] = property;
    return 1;
}

void hkpMoppShapeMediator::projectPrimitives(const hkVector4 & direction, int index,
    hkpMoppCompilerPrimitive * primitives, int numPrimitives, float * minOut, float * maxOut)
{
    if (numPrimitives <= 0)
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xaf539457, "numPrimitives > 0", __FILE_HAVOK__, 109))
            __debugbreak();
    }

    float min, max;
    projectPrimitive(primitives[0], direction, index, &min, &max);
    primitives[0].m_min = min;
    primitives[0].m_max = max;
    {
        float minValue = min;
        float maxValue = max;
        for (int i = 1; i < numPrimitives; ++i)
        {
            projectPrimitive(primitives[i], direction, index, &min, &max);
            primitives[i].m_min = min;
            primitives[i].m_max = max;
            if (min < minValue)
                minValue = min;
            if (max > maxValue)
                maxValue = max;
        }
        *minOut = minValue;
        *maxOut = maxValue;
    }
}

void hkpMoppShapeMediator::findExtents(const hkVector4 & direction, int index,
    const hkpMoppCompilerPrimitive * primitives, int numPrimitives, float * minOut, float * maxOut)
{
    if (numPrimitives <= 0)
    {
        if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT, 0xaf539457, "numPrimitives > 0", __FILE_HAVOK__, 149))
            __debugbreak();
    }

    float min, max;
    projectPrimitive(primitives[0], direction, index, &min, &max);
    {
        float minValue = min;
        float maxValue = max;
        for (int i = 1; i < numPrimitives; ++i)
        {
            projectPrimitive(primitives[i], direction, index, &min, &max);
            if (min < minValue)
                minValue = min;
            if (max > maxValue)
                maxValue = max;
        }
        *minOut = minValue;
        *maxOut = maxValue;
    }
}

void hkpMoppShapeMediator::getPrimitives(hkpMoppCompilerPrimitive * primitives)
{
    int numPrimitives = m_numPrimitives;
    hkpShapeKey key = m_container->getFirstKey();
    for (int i = 0; i < numPrimitives; ++i)
    {
        primitives->m_id = key;
        primitives->m_property = 0;
        ++primitives;
        key = m_container->getNextKey(key);
    }
}

void hkpMoppShapeMediator::splitPrimitive(const hkpMoppCompilerPrimitive & primitive, const hkVector4 &,
    float, int, hkpMoppCompilerPrimitive * output)
{
    *output = primitive;
}

int hkpMoppShapeMediator::getNumPrimitives()
{
    return m_numPrimitives;
}

void hkpMoppShapeMediator::projectPrimitive(const hkpMoppCompilerPrimitive & primitive,
    const hkVector4 & direction, int, float * minOut, float * maxOut)
{
    hkpShapeKey key = primitive.m_id;
    __declspec(align(16)) hkpShapeBuffer buffer;
    hkpShape const * shape = m_container->getChildShape(key, buffer);
    if (shape)
    {
        *maxOut = shape->getMaximumProjection(direction);
        hkVector4 negative;
        negative.setNeg4(direction);
        *minOut = -shape->getMaximumProjection(negative);
    }
    else
    {
        *minOut = 0.0f;
        *maxOut = 0.0f;
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// const hkpMoppShapeMediator::`RTTI Complete Object Locator'; // "??_R4hkpMoppShapeMediator@@6B@"
// hkpMoppShapeMediator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMoppShapeMediator@@8"
// hkpMoppShapeMediator::`RTTI Base Class Array'; // "??_R2hkpMoppShapeMediator@@8"
// hkpMoppShapeMediator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMoppShapeMediator@@8"
// hkpMoppMediator::`RTTI Base Class Descriptor at (0, -1, 0, 64)'; // "??_R1A@?0A@EA@hkpMoppMediator@@8"
// hkpMoppMediator::`RTTI Class Hierarchy Descriptor'; // "??_R3hkpMoppMediator@@8"
// hkpMoppMediator::`RTTI Base Class Array'; // "??_R2hkpMoppMediator@@8"
// const hkpMoppMediator::`RTTI Complete Object Locator'; // "??_R4hkpMoppMediator@@6B@"
// class hkpMoppShapeMediator::`RTTI Type Descriptor'; // "??_R0?AVhkpMoppShapeMediator@@@8"
// class hkpMoppMediator::`RTTI Type Descriptor'; // "??_R0?AVhkpMoppMediator@@@8"

// public: hkpMoppShapeMediator::hkpMoppShapeMediator(class hkpShapeContainer const *);
// public: virtual hkpMoppShapeMediator::~hkpMoppShapeMediator(void);
// public: virtual void hkpMoppShapeMediator::setSplittingPlaneDirections(struct hkpMoppSplittingPlaneDirection const *, int);
// public: virtual int hkpMoppShapeMediator::getPrimitiveProperties(struct hkpMoppCompilerPrimitive const &, unsigned int *const);
// public: virtual void hkpMoppShapeMediator::projectPrimitives(class hkVector4const &, int, struct hkpMoppCompilerPrimitive *, int, float *, float *);
// public: virtual void hkpMoppShapeMediator::findExtents(class hkVector4const &, int, struct hkpMoppCompilerPrimitive const *, int, float *, float *);
// public: virtual void hkpMoppShapeMediator::getPrimitives(struct hkpMoppCompilerPrimitive *);
// public: virtual void hkpMoppShapeMediator::splitPrimitive(struct hkpMoppCompilerPrimitive const &, class hkVector4const &, float, int, struct hkpMoppCompilerPrimitive *);
// public: virtual int hkpMoppShapeMediator::getNumPrimitives(void);
// merged_847E91E8;
// private: static void hkpMoppShapeMediator::operator delete(void *);
// public: hkpMoppMediator::hkpMoppMediator(void);
// merged_847E92C8;
// public: virtual hkpMoppMediator::~hkpMoppMediator(void);
// private: void hkpMoppShapeMediator::projectPrimitive(struct hkpMoppCompilerPrimitive const &, class hkVector4const &, int, float *, float *);

//public: hkpMoppShapeMediator::hkpMoppShapeMediator(class hkpShapeContainer const *)
//{
//    mangled_ppc("??0hkpMoppShapeMediator@@QAA@PBVhkpShapeContainer@@@Z");
//};

//public: virtual hkpMoppShapeMediator::~hkpMoppShapeMediator(void)
//{
//    mangled_ppc("??1hkpMoppShapeMediator@@UAA@XZ");
//};

//public: virtual void hkpMoppShapeMediator::setSplittingPlaneDirections(struct hkpMoppSplittingPlaneDirection const *, int)
//{
//    mangled_ppc("?setSplittingPlaneDirections@hkpMoppShapeMediator@@UAAXPBUhkpMoppSplittingPlaneDirection@@H@Z");
//};

//public: virtual int hkpMoppShapeMediator::getPrimitiveProperties(struct hkpMoppCompilerPrimitive const &, unsigned int *const)
//{
//    mangled_ppc("?getPrimitiveProperties@hkpMoppShapeMediator@@UAAHABUhkpMoppCompilerPrimitive@@QAI@Z");
//};

//public: virtual void hkpMoppShapeMediator::projectPrimitives(class hkVector4const &, int, struct hkpMoppCompilerPrimitive *, int, float *, float *)
//{
//    mangled_ppc("?projectPrimitives@hkpMoppShapeMediator@@UAAXABVhkVector4@@HPAUhkpMoppCompilerPrimitive@@HPAM2@Z");
//};

//public: virtual void hkpMoppShapeMediator::findExtents(class hkVector4const &, int, struct hkpMoppCompilerPrimitive const *, int, float *, float *)
//{
//    mangled_ppc("?findExtents@hkpMoppShapeMediator@@UAAXABVhkVector4@@HPBUhkpMoppCompilerPrimitive@@HPAM2@Z");
//};

//public: virtual void hkpMoppShapeMediator::getPrimitives(struct hkpMoppCompilerPrimitive *)
//{
//    mangled_ppc("?getPrimitives@hkpMoppShapeMediator@@UAAXPAUhkpMoppCompilerPrimitive@@@Z");
//};

//public: virtual void hkpMoppShapeMediator::splitPrimitive(struct hkpMoppCompilerPrimitive const &, class hkVector4const &, float, int, struct hkpMoppCompilerPrimitive *)
//{
//    mangled_ppc("?splitPrimitive@hkpMoppShapeMediator@@UAAXABUhkpMoppCompilerPrimitive@@ABVhkVector4@@MHPAU2@@Z");
//};

//public: virtual int hkpMoppShapeMediator::getNumPrimitives(void)
//{
//    mangled_ppc("?getNumPrimitives@hkpMoppShapeMediator@@UAAHXZ");
//};

//merged_847E91E8
//{
//    mangled_ppc("merged_847E91E8");
//};

//private: static void hkpMoppShapeMediator::operator delete(void *)
//{
//    mangled_ppc("??3hkpMoppShapeMediator@@CAXPAX@Z");
//};

//public: hkpMoppMediator::hkpMoppMediator(void)
//{
//    mangled_ppc("??0hkpMoppMediator@@QAA@XZ");
//};

//merged_847E92C8
//{
//    mangled_ppc("merged_847E92C8");
//};

//public: virtual hkpMoppMediator::~hkpMoppMediator(void)
//{
//    mangled_ppc("??1hkpMoppMediator@@UAA@XZ");
//};

//private: void hkpMoppShapeMediator::projectPrimitive(struct hkpMoppCompilerPrimitive const &, class hkVector4const &, int, float *, float *)
//{
//    mangled_ppc("?projectPrimitive@hkpMoppShapeMediator@@AAAXABUhkpMoppCompilerPrimitive@@ABVhkVector4@@HPAM2@Z");
//};

