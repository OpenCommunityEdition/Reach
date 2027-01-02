/* ---------- headers */

#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#define HK_DISABLE_MATH_CONSTRUCTORS

#include "havok\hkvisualize\hkDebugDisplay.h"

#include "havok/hkbase/hkVector4.h"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkColor.h"
#include "havok/hkbase/hkQsTransform.h"
#include "havok/hkbase/hkSingletonInline.h"
#include "havok/hkbase/hkUnionFind.h"
#include "havok/hkbase/hkVector4Util.h"
#include "havok/hkbase/hkWin32CriticalSection.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

hkReferencedObject * hkDebugDisplaycreate();

/* ---------- globals */

template<> hkDebugDisplay * hkSingleton<hkDebugDisplay>::s_instance = HK_NULL;

static hkSingletonInitNode hkSingletonRegisterhkDebugDisplay(
    "hkDebugDisplay", hkDebugDisplaycreate, reinterpret_cast<void **>(&hkSingleton<hkDebugDisplay>::s_instance));

/* ---------- public code */

hkDebugDisplay::hkDebugDisplay()
{
    m_lock = new hkCriticalSection(1000);
}

hkDebugDisplay::~hkDebugDisplay()
{
    delete m_lock;
}

void hkDebugDisplay::addDebugDisplayHandler(hkDebugDisplayHandler * handler)
{
    m_lock->enter();
    m_handlers.pushBack(handler);
    m_lock->leave();
}

void hkDebugDisplay::removeDebugDisplayHandler(hkDebugDisplayHandler * handler)
{
    m_lock->enter();
    int idx = m_handlers.indexOf(handler);
    if (idx >= 0)
    {
        m_handlers.removeAt(idx);
    }
    m_lock->leave();
}

void hkDebugDisplay::clear()
{
    m_lock->enter();
    m_handlers.clear();
    m_lock->leave();
}

void hkDebugDisplay::addGeometry(hkArray<hkDisplayGeometry *> const & geometries, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeId)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->addGeometry(geometries, transform, id, tag, shapeId);
    }
    m_lock->leave();
}

void hkDebugDisplay::addGeometryInstance(unsigned long originalGeomId, hkTransform const & transform, unsigned long id, int tag, unsigned long shapeIdHint)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->addGeometryInstance(originalGeomId, transform, id, tag, shapeIdHint);
    }
    m_lock->leave();
}

void hkDebugDisplay::setGeometryColor(int color, unsigned long id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->setGeometryColor(color, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::updateGeometry(hkTransform const & transform, unsigned long id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->updateGeometry(transform, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::removeGeometry(unsigned long id, int tag, unsigned long shapeIdHint)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->removeGeometry(id, tag, shapeIdHint);
    }
    m_lock->leave();
}

void hkDebugDisplay::updateCamera(hkVector4 const & from, hkVector4 const & to, hkVector4 const & up, float nearPlane, float farPlane, float fov, char const * name)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
    }
    m_lock->leave();
}

void hkDebugDisplay::updateBehavior(hkArray<int> & wordVarIdx, hkArray<int> & wordStack, hkArray<int> & quadVarIdx, hkArray<hkVector4> & quadStack, hkArray<char *> & activeNodes, hkArray<int> & activeStateIds, hkArray<int> & activeTransitions, hkArray<hkQsTransform> & transforms)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->updateBehavior(wordVarIdx, wordStack, quadVarIdx, quadStack, activeNodes, activeStateIds, activeTransitions, transforms);
    }
    m_lock->leave();
}

void hkDebugDisplay::displayPoint(hkVector4 const & position, int color, int id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->displayPoint(position, color, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::displayLine(hkVector4 const & start, hkVector4 const & end, int color, int id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->displayLine(start, end, color, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::displayTriangle(hkVector4 const & a, hkVector4 const & b, hkVector4 const & c, int color, int id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->displayTriangle(a, b, c, color, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::displayLineModelSpace(hkQsTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & end, int color, int id, int tag)
{
    hkVector4 ws;
    hkVector4 we;
    ws.setTransformedPos(worldFromModel, start);
    we.setTransformedPos(worldFromModel, end);
    displayLine(ws, we, color, id, tag);
}

void hkDebugDisplay::displayLineModelSpace(hkTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & end, int color, int id, int tag)
{
    hkQsTransform t;
    t.setFromTransform(worldFromModel);
    displayLineModelSpace(t, start, end, color, id, tag);
}

void hkDebugDisplay::displayRay(hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag)
{
    hkVector4 end;
    end.setAdd4(start, direction);
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->displayLine(start, end, color, id, tag);
    }
}

void hkDebugDisplay::displayRayModelSpace(hkQsTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag)
{
    hkVector4 ws;
    hkVector4 wd;
    ws.setTransformedPos(worldFromModel, start);
    wd.setRotatedDir(worldFromModel.m_rotation, direction);
    displayRay(ws, wd, color, id, tag);
}

void hkDebugDisplay::displayRayModelSpace(hkTransform const & worldFromModel, hkVector4 const & start, hkVector4 const & direction, int color, int id, int tag)
{
    hkQsTransform t;
    t.setFromTransform(worldFromModel);
    displayRayModelSpace(t, start, direction, color, id, tag);
}

void hkDebugDisplay::displayFrame(hkQsTransform const & worldFromLocal, float size, int id, int tag)
{
    hkVector4 v;
    hkVector4 o;
    hkVector4 nx;
    hkVector4 ey;
    hkVector4 vx;
    hkVector4 vy;
    hkVector4 vz;
    hkVector4 ez;

    v.setZero4();
    o.setTransformedPos(worldFromLocal, v);

    v.set(size, 0.0f, 0.0f, 0.0f);
    nx.setTransformedPos(worldFromLocal, v);

    v.set(0.0f, size, 0.0f, 0.0f);
    ey.setTransformedPos(worldFromLocal, v);

    v.set(0.0f, 0.0f, size, 0.0f);
    ez.setTransformedPos(worldFromLocal, v);

    vx.setSub4(nx, o);
    vy.setSub4(ey, o);
    vz.setSub4(ez, o);

    displayArrow(o, vx, hkColor::RED, id, tag);
    displayArrow(o, vy, hkColor::GREEN, id, tag);
    displayArrow(o, vz, hkColor::BLUE, id, tag);
}

void hkDebugDisplay::displayFrame(hkTransform const & worldFromLocal, float size, int id, int tag)
{
    hkQsTransform t;
    t.setFromTransform(worldFromLocal);
    displayFrame(t, size, id, tag);
}

void hkDebugDisplay::displayArrow(hkVector4 const & start, hkVector4 const & dir, int color, int id, int tag)
{
    if (static_cast<float>(dir.lengthSquared3()) < 1.1920928955078125e-7f)
    {
        return;
    }

    hkVector4 dest;
    dest.setAdd4(start, dir);

    hkVector4 u;
    hkVector4Util::calculatePerpendicularVector(dir, u);
    u.normalize3();

    hkVector4 ortho;
    ortho.setCross(dir, u);
    u.mul4(dir.length3());

    float t = 0.85f;
    hkVector4 center;
    center.setInterpolate4(start, dest, t);

    hkVector4 q2;
    q2.setAddMul4(center, u, 1.0f - t);
    hkVector4 a3;
    a3.setAddMul4(center, u, -(1.0f - t));
    hkVector4 p1;
    p1.setAddMul4(center, ortho, 1.0f - t);
    hkVector4 t1;
    t1.setAddMul4(center, ortho, -(1.0f - t));

    displayLine(start, dest, color, id, tag);
    displayLine(dest, q2, color, id, tag);
    displayLine(dest, a3, color, id, tag);
    displayLine(dest, p1, color, id, tag);
    displayLine(dest, t1, color, id, tag);
}

void hkDebugDisplay::displayStar(hkVector4 const & position, float scale, int color, int id, int tag)
{
    for (int i = 0; i < 3; ++i)
    {
        hkVector4 from;
        hkVector4 to;
        hkVector4 offset;
        offset.setZero4();
        offset(i) = scale;

        from.setAdd4(position, offset);
        to.setSub4(position, offset);
        displayLine(from, to, color, id, tag);
    }
}

void hkDebugDisplay::displayStarModelSpace(hkQsTransform const & worldFromModel, hkVector4 const & position, float scale, int color, int id, int tag)
{
    hkVector4 wp;
    wp.setTransformedPos(worldFromModel, position);
    displayStar(wp, scale, color, id, tag);
}

void hkDebugDisplay::displayStarModelSpace(hkTransform const & worldFromModel, hkVector4 const & position, float scale, int color, int id, int tag)
{
    hkVector4 wp;
    wp.setTransformedPos(worldFromModel, position);
    displayStar(wp, scale, color, id, tag);
}

void hkDebugDisplay::displayAabb(hkAabb const & aabb, int color, int id, int tag)
{
    hkVector4 lines[24];
    lines[ 0].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2), 0.0f);
    lines[ 1].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2), 0.0f);
    lines[ 2].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2), 0.0f);
    lines[ 3].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2), 0.0f);
    lines[ 4].set(aabb.m_min(0), aabb.m_min(1), aabb.m_min(2), 0.0f);
    lines[ 5].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2), 0.0f);
    lines[ 6].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2), 0.0f);
    lines[ 7].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2), 0.0f);
    lines[ 8].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2), 0.0f);
    lines[ 9].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2), 0.0f);
    lines[10].set(aabb.m_max(0), aabb.m_max(1), aabb.m_max(2), 0.0f);
    lines[11].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2), 0.0f);
    lines[12].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2), 0.0f);
    lines[13].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2), 0.0f);
    lines[14].set(aabb.m_min(0), aabb.m_max(1), aabb.m_min(2), 0.0f);
    lines[15].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2), 0.0f);
    lines[16].set(aabb.m_max(0), aabb.m_max(1), aabb.m_min(2), 0.0f);
    lines[17].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2), 0.0f);
    lines[18].set(aabb.m_min(0), aabb.m_max(1), aabb.m_max(2), 0.0f);
    lines[19].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2), 0.0f);
    lines[20].set(aabb.m_min(0), aabb.m_min(1), aabb.m_max(2), 0.0f);
    lines[21].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2), 0.0f);
    lines[22].set(aabb.m_max(0), aabb.m_min(1), aabb.m_max(2), 0.0f);
    lines[23].set(aabb.m_max(0), aabb.m_min(1), aabb.m_min(2), 0.0f);

    for (int i = 0; i < 24; i += 2)
    {
        displayLine(lines[i], lines[i + 1], color, id, tag);
    }
}

void hkDebugDisplay::displayPlane(hkVector4 const & plane, hkVector4 const & offset, float scale, int color, int id, int tag)
{
    hkVector4 head;
    head.setAddMul4(offset, plane, -plane(3));

    hkVector4 const & par = plane;
    int parent = par.getMajorAxis();

    hkVector4 u;
    u.setZero4();
    u((parent + 1) % 3) = 1.0f;
    u.setCross(par, u);
    u.fastNormalize3();
    u.mul4(scale);

    hkVector4 p2;
    p2.setCross(u, par);
    p2.fastNormalize3();
    p2.mul4(scale);

    for (int j = 0; j < 4; ++j)
    {
        hkVector4 a0;
        reinterpret_cast<__vector4 &>(a0) = reinterpret_cast<__vector4 const &>(head);
        ((j % 4) / 2) ? a0.sub4(p2) : a0.add4(p2);
        (((j + 1) % 4) / 2) ? a0.sub4(u) : a0.add4(u);

        hkVector4 t0;
        reinterpret_cast<__vector4 &>(t0) = reinterpret_cast<__vector4 const &>(head);
        (((j + 1) % 4) / 2) ? t0.sub4(p2) : t0.add4(p2);
        (((j + 2) % 4) / 2) ? t0.sub4(u) : t0.add4(u);

        displayLine(a0, t0, color, id, tag);
    }

    hkVector4 p0;
    p0.setMul4(scale, par);
    displayArrow(head, p0, color, id, tag);
}

void hkDebugDisplay::displayModelSpacePose(int numTransforms, hkInt16 const * parentIndices, hkQsTransform const * modelSpacePose, hkQsTransform const & worldFromModel, int id, int tag, int color, float boneAxisSize, hkBool showRootTranslation)
{
    hkInt16 scale = static_cast<hkInt16>(numTransforms);
    for (hkInt16 n = 0; n < scale; ++n)
    {
        hkVector4 o;
        hkVector4 pos;
        hkVector4 dx;
        hkVector4 tip;
        hkVector4 side;
        hkVector4 a0;
        a0.setTransformedPos(worldFromModel, modelSpacePose[n].getTranslation());

        float maxAxis = 1.0f;
        hkInt16 i = parentIndices[n];
        if (i == -1)
        {
            if (showRootTranslation)
            {
                side.set(0.0f, 0.0f, 0.0f, 0.0f);
                side.setTransformedPos(worldFromModel, side);
                displayLine(a0, side, color, id, tag);
            }
        }
        else
        {
            dx.setTransformedPos(worldFromModel, modelSpacePose[i].getTranslation());
            displayLine(a0, dx, color, id, tag);

            tip.setSub4(a0, dx);
            maxAxis = static_cast<float>(tip.length3());
            maxAxis = (maxAxis > 10.0f) ? 10.0f : maxAxis;
            maxAxis = (maxAxis < 0.1f) ? 0.1f : maxAxis;
        }

        hkVector4 t0;
        reinterpret_cast<__vector4 &>(t0) = reinterpret_cast<__vector4 const &>(a0);

        hkQuaternion rot;
        rot.setMul(worldFromModel.getRotation(), modelSpacePose[n].getRotation());


        a0 = t0;
        o.set(boneAxisSize * maxAxis, 0.0f, 0.0f, 0.0f);
        pos.setRotatedDir(rot, o);
        pos.add4(a0);
        displayLine(a0, pos, 0x7fff0000, id, tag);

        a0 = t0;
        o.set(0.0f, boneAxisSize * maxAxis, 0.0f, 0.0f);
        pos.setRotatedDir(rot, o);
        pos.add4(a0);
        displayLine(a0, pos, 0x7f00ff00, id, tag);

        a0 = t0;
        o.set(0.0f, 0.0f, boneAxisSize * maxAxis, 0.0f);
        pos.setRotatedDir(rot, o);
        pos.add4(a0);
        displayLine(a0, pos, 0x7f0000ff, id, tag);
    }
}

void hkDebugDisplay::displayLocalSpacePose(int numTransforms, hkInt16 const * parentIndices, hkQsTransform const * localSpacePose, hkQsTransform const & worldFromModel, int id, int tag, int color, float boneAxisSize, hkBool showRootTranslation)
{
    hkLocalBuffer<hkQsTransform> modelSpacePose(numTransforms, HK_NULL);
    for (int i = 0; i < numTransforms; ++i)
    {
        int parent = parentIndices[i];
#pragma push_macro("__FILE_HAVOK__")
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\hkDebugDisplay.cpp"
#line 459
        HK_ASSERT(0x675efb2b, (parentIndices[i] == -1) || (parentIndices[i] < i));
#pragma pop_macro("__FILE_HAVOK__")
        hkQsTransform const & p = (parent != -1) ? modelSpacePose[parent] : hkQsTransform::getIdentity();
        modelSpacePose[i].setMul(p, localSpacePose[i]);
    }
    displayModelSpacePose(numTransforms, parentIndices, modelSpacePose.begin(), worldFromModel, id, tag, color, boneAxisSize, showRootTranslation);
}

void hkDebugDisplay::displayText(char const * text, int color, int id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->displayText(text, color, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::display3dText(char const * text, hkVector4 const & position, int color, int id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->display3dText(text, position, color, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, hkTransform const & transform, int color, int id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->displayGeometry(geometries, transform, color, id, tag);
    }
    m_lock->leave();
}

void hkDebugDisplay::displayGeometry(hkArrayBase<hkDisplayGeometry *> const & geometries, int color, int id, int tag)
{
    m_lock->enter();
    for (int i = 0; i < m_handlers.getSize(); ++i)
    {
        m_handlers[i]->displayGeometry(geometries, color, id, tag);
    }
    m_lock->leave();
}

hkReferencedObject * hkDebugDisplaycreate()
{
    return new hkDebugDisplay();
}
