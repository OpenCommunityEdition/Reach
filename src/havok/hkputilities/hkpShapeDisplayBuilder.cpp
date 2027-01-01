/* ---------- headers */

#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"
#include "havok/hkbase/hkAabb.h"
#include "havok/hkbase/hkSphereClass.h"
#include "havok/hkvisualize/hkDebugDisplay.h"
#include "havok/hkvisualize/hkDisplayPlane.h"
#include "havok/hkvisualize/hkDisplaySphere.h"
#include "havok/hkvisualize/hkDisplayCapsule.h"
#include "havok/hkpcollide/hkpMultiRayShapeClass.h"
#include "havok/hkpcollide/hkpMultiSphereShapeClass.h"
#include "havok/hkpcollide/hkpPlaneShapeClass.h"
#include "havok/hkpcollide/hkpListShapeClass.h"
#include "havok/hkpcollide/hkpCapsuleShapeClass.h"
#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkinternal/hkGeometryUtility.h"
#include "havok/hkvisualize/hkDisplayBox.h"
#include "havok/hkvisualize/hkDisplayCylinder.h"
#include "havok/hkvisualize/hkDisplayConvex.h"
#include "havok/hkpcollide/hkpShapeCollection.h"
#include "havok/hkpcollide/hkpConvexPieceShape.h"
#include "havok/hkpcollide/hkpTriangleShape.h"
#include "havok/hkpcollide/hkpTriangleUtil.h"
#include "havok/hkpcollide/hkpBvShapeClass.h"
#include "havok/hkpcollide/hkpBvTreeShape.h"
#include "havok/hkpcollide/hkpCylinderShapeClass.h"
#include "havok/hkpcollide/hkpBoxShapeClass.h"
#include "havok/hkpcollide/hkpTransformShapeClass.h"
#include "havok/hkpcollide/hkpConvexTranslateShapeClass.h"
#include "havok/hkpcollide/hkpConvexTransformShapeClass.h"
#include "havok/hkpcollide/hkpConvexVerticesShapeClass.h"

#include "havok\hkputilities\hkpShapeDisplayBuilder.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\VisualDebugger\\Viewer\\hkpShapeDisplayBuilder.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

template<typename T>
inline hkSingleton<T>::hkSingleton()
{
}

template<typename T>
inline T & hkSingleton<T>::getInstance()
{
    return *s_instance;
}

template<>
hkpUserShapeDisplayBuilder * hkSingleton<hkpUserShapeDisplayBuilder>::s_instance = HK_NULL;

hkReferencedObject * hkpUserShapeDisplayBuildercreate()
{
    return new hkpUserShapeDisplayBuilder;
}

static hkSingletonInitNode hkSingletonRegisterhkpUserShapeDisplayBuilder("hkpUserShapeDisplayBuilder",
    hkpUserShapeDisplayBuildercreate, reinterpret_cast<void **>(&hkSingleton<hkpUserShapeDisplayBuilder>::s_instance));

hkpShapeDisplayBuilder::hkpShapeDisplayBuilderEnvironment::hkpShapeDisplayBuilderEnvironment()
    : m_sphereThetaRes(8), m_spherePhiRes(8)
{
}

hkpShapeDisplayBuilder::hkpShapeDisplayBuilder(hkpShapeDisplayBuilderEnvironment const & environment)
    : m_environment(environment), m_currentRawGeometry(HK_NULL)
{
}

void hkpShapeDisplayBuilder::operator delete(void * p)
{
    hkReferencedObject * object = static_cast<hkReferencedObject *>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags);
}

void hkpShapeDisplayBuilder::buildDisplayGeometries(hkpShape const * shape, hkArray<hkDisplayGeometry *> & geometries)
{
    hkTransform transform;
    transform.setIdentity();
    resetCurrentRawGeometry();
    geometries.clear();
    buildShapeDisplay(shape, transform, geometries);
}

void hkpShapeDisplayBuilder::buildShapeDisplay(hkpShape const * shape,
    hkTransform const & transform, hkArray<hkDisplayGeometry *> & geometries)
{
    switch (shape->getType())
    {
    case HK_SHAPE_SPHERE:
    {
        hkpConvexShape const * sphereShape = static_cast<hkpConvexShape const *>(shape);
        hkVector4 origin;
        origin.setZero4();
        hkSphere sphere(origin, sphereShape->getRadius());
        hkDisplaySphere * display = new hkDisplaySphere(sphere, m_environment.m_spherePhiRes, m_environment.m_sphereThetaRes);
        display->getTransform() = transform;
        geometries.pushBack(display);
        break;
    }
    case HK_SHAPE_MULTI_SPHERE:
    {
        hkpMultiSphereShape const * multiSphere = static_cast<hkpMultiSphereShape const *>(shape);
        hkVector4 const * spheres = multiSphere->getSpheres();
        for (int i = 0; i < multiSphere->getNumSpheres(); ++i)
        {
            hkSphere sphere(hkVector4::getZero(), spheres[i](3));
            hkDisplaySphere * display = new hkDisplaySphere(sphere, m_environment.m_spherePhiRes, m_environment.m_sphereThetaRes);
            display->getTransform().setIdentity();
            display->getTransform().setTranslation(spheres[i]);
            geometries.pushBack(display);
        }
        break;
    }
    case HK_SHAPE_PLANE:
    {
        hkpPlaneShape const * planeShape = static_cast<hkpPlaneShape const *>(shape);
        {
            // Construct the display geometry in the plane's local space.
            hkVector4 const & normal = planeShape->getPlane();
            hkAabb bounds;
            planeShape->getAabb(hkTransform::getIdentity(), 0.001f, bounds);
            hkVector4 origin;
            origin.setSub4(bounds.m_max, bounds.m_min);
            hkVector4 plane;
            plane.setZero4();
            plane(origin.getMajorAxis()) = 1.0f;
            origin.mul4(0.5f);
            hkVector4 extent = origin;
            origin.add4(bounds.m_min);
            hkDisplayPlane * display = new hkDisplayPlane(normal, plane, origin, extent);
            display->getTransform() = transform;
            geometries.pushBack(display);
        }
        break;
    }
    case HK_SHAPE_CAPSULE:
    {
        hkpCapsuleShape const * surface = static_cast<hkpCapsuleShape const *>(shape);
        hkDisplayCapsule * display = new hkDisplayCapsule(surface->getVertex(1), surface->getVertex(0), surface->getRadius(), 6, 1);
        display->getTransform() = transform;
        geometries.pushBack(display);
        break;
    }
    case HK_SHAPE_CYLINDER:
    {
        hkpCylinderShape const * cylinderShape = static_cast<hkpCylinderShape const *>(shape);
        hkVector4 top;
        top.setTransformedPos(transform, cylinderShape->getVertex(1));
        hkVector4 bottom;
        bottom.setTransformedPos(transform, cylinderShape->getVertex(0));
        hkDisplayCylinder * displayCylinder = new hkDisplayCylinder(top, bottom, cylinderShape->getCylinderRadius(), 9, 1);
        displayCylinder->getTransform() = transform;
        geometries.pushBack(displayCylinder);
        break;
    }
    case HK_SHAPE_MULTI_RAY:
    {
        hkpMultiRayShape const * rayShape = static_cast<hkpMultiRayShape const *>(shape);
        hkDisplayGeometry * displayGeom = getCurrentRawGeometry(geometries);
        hkGeometry * geom = displayGeom->getGeometry();
#line 161
        HK_ASSERT(0x142cb874, geom != HK_NULL);
        int index = 0;
        for (int i = 0; i < rayShape->getRays().getSize(); ++i)
        {
            hkpMultiRayShape::Ray ray = rayShape->getRays()[i];
            hkVector4 * start = geom->m_vertices.expandBy(1);
            *start = ray.m_start;
            start->setTransformedPos(transform, *start);
            hkVector4 * trianglePoint = geom->m_vertices.expandBy(1);
            *trianglePoint = ray.m_start;
            hkVector4 axis;
            axis.set(0.01f, 0, 0, 0);
            trianglePoint->add4(axis);
            hkVector4 * end = geom->m_vertices.expandBy(1);
            *end = ray.m_end;
            end->setTransformedPos(transform, *end);
            hkGeometry::Triangle * face = geom->m_triangles.expandBy(1);
            face->set(index, index + 1, index + 2);
            index += 3;
        }
        break;
    }
    case HK_SHAPE_BOX:
    {
        hkpBoxShape const * boxShape = static_cast<hkpBoxShape const *>(shape);
        hkDisplayBox * display = new hkDisplayBox(boxShape->getHalfExtents());
        display->getTransform() = transform;
        geometries.pushBack(display);
        break;
    }
    case HK_SHAPE_CONVEX_TRANSLATE:
    {
        hkpConvexTranslateShape const * translateShape = static_cast<hkpConvexTranslateShape const *>(shape);
        hkTransform local;
        local.setIdentity();
        local.setTranslation(translateShape->getTranslation());
        hkTransform combined;
        combined.setMul(transform, local);
        buildShapeDisplay(translateShape->getChildShape(), combined, geometries);
        break;
    }
    case HK_SHAPE_CONVEX_TRANSFORM:
    {
        hkpConvexTransformShape const * transformShape = static_cast<hkpConvexTransformShape const *>(shape);
        hkTransform combined;
        combined.setMul(transform, transformShape->getTransform());
        buildShapeDisplay(transformShape->getChildShape(), combined, geometries);
        break;
    }
    case HK_SHAPE_TRANSFORM:
    {
        hkpTransformShape const * transformShape = static_cast<hkpTransformShape const *>(shape);
        hkTransform combined;
        combined.setMul(transform, transformShape->getTransform());
        buildShapeDisplay(transformShape->getChildShape(), combined, geometries);
        break;
    }
    case HK_SHAPE_BV:
    {
        hkpBvShape const * bv = static_cast<hkpBvShape const *>(shape);
        buildShapeDisplay(bv->getBoundingVolumeShape(), transform, geometries);
        break;
    }
    case HK_SHAPE_BV_TREE:
    case HK_SHAPE_MOPP:
    {
        hkpBvTreeShape const * tree = static_cast<hkpBvTreeShape const *>(shape);
        hkpShapeContainer const * container = tree->getContainer();
        __declspec(align(16)) hkpShapeBuffer buffer;
        for (hkpShapeKey key = container->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = container->getNextKey(key))
        {
            hkpShape const * child = container->getChildShape(key, buffer);
            buildShapeDisplay(child, transform, geometries);
        }
        break;
    }
    case HK_SHAPE_LIST:
    {
        hkpListShape const * list = static_cast<hkpListShape const *>(shape);
        for (hkpShapeKey key = list->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = list->getNextKey(key))
        {
            hkpShape const * child = list->getChildShapeInl(key);
            buildShapeDisplay(child, transform, geometries);
        }
        break;
    }
    case HK_SHAPE_COLLECTION:
    case HK_SHAPE_CONVEX_LIST:
    case HK_SHAPE_TRIANGLE_COLLECTION:
    case HK_SHAPE_EXTENDED_MESH:
    case HK_SHAPE_COMPRESSED_MESH:
    {
        hkpShapeContainer const * container = shape->getContainer();
        __declspec(align(16)) hkpShapeBuffer buffer;
        for (hkpShapeKey key = container->getFirstKey(); key != HK_INVALID_SHAPE_KEY; key = container->getNextKey(key))
        {
            hkpShape const * child = container->getChildShape(key, buffer);
            buildShapeDisplay(child, transform, geometries);
        }
        break;
    }
    case HK_SHAPE_TRIANGLE:
    {
        hkpTriangleShape const * triangleShape = static_cast<hkpTriangleShape const *>(shape);
        hkDisplayGeometry * displayGeom = getCurrentRawGeometry(geometries);
        hkGeometry * geom = displayGeom->getGeometry();
#line 292
        HK_ASSERT(0x4b5bb14e, geom != HK_NULL);
        int index = geom->m_vertices.getSize();
        geom->m_vertices.expandBy(1)->setTransformedPos(transform, triangleShape->getVertex(0));
        geom->m_vertices.expandBy(1)->setTransformedPos(transform, triangleShape->getVertex(1));
        geom->m_vertices.expandBy(1)->setTransformedPos(transform, triangleShape->getVertex(2));
        hkGeometry::Triangle * tri = geom->m_triangles.expandBy(1);
        tri->set(index, index + 1, index + 2);
        if (triangleShape->getExtrusion().length3() > 0.0f)
        {
            hkVector4 v0;
            v0.setAdd4(triangleShape->getVertex(0), triangleShape->getExtrusion());
            hkVector4 v2;
            v2.setAdd4(triangleShape->getVertex(1), triangleShape->getExtrusion());
            hkVector4 v1;
            v1.setAdd4(triangleShape->getVertex(2), triangleShape->getExtrusion());
            geom->m_vertices.expandBy(1)->setTransformedPos(transform, v0);
            geom->m_vertices.expandBy(1)->setTransformedPos(transform, v2);
            geom->m_vertices.expandBy(1)->setTransformedPos(transform, v1);
            hkGeometry::Triangle * faces = geom->m_triangles.expandBy(7);
            faces[0].set(index + 3, index + 1, index);
            faces[1].set(index + 3, index + 4, index + 1);
            faces[2].set(index + 4, index + 5, index + 1);
            faces[3].set(index + 5, index + 2, index + 1);
            faces[4].set(index + 5, index, index + 2);
            faces[5].set(index + 5, index + 3, index);
            faces[6].set(index + 5, index + 4, index + 3);
        }
        break;
    }
    case HK_SHAPE_CONVEX_VERTICES:
    {
        hkpSphereRepShape const * source = static_cast<hkpSphereRepShape const *>(shape);
        int numVerts = source->getNumCollisionSpheres();
        hkLocalArray<hkSphere> tempSpheres(numVerts);
        tempSpheres.setSize(numVerts);
        hkSphere const * spheres = source->getCollisionSpheres(tempSpheres.begin());
        hkArray<hkVector4> transformedVertices;
        transformedVertices.setSize(numVerts);
        for (int i = 0; i < numVerts; ++i)
        {
            transformedVertices[i].setTransformedPos(transform, spheres[i].getPosition());
        }
        hkGeometry * geom = new hkGeometry;
        hkGeometryUtility::createConvexGeometry(transformedVertices, *geom);
        hkDisplayConvex * displayGeom = new hkDisplayConvex(geom);
        geometries.pushBack(displayGeom);
        break;
    }
    case HK_SHAPE_CONVEX_PIECE:
    {
        hkpConvexPieceShape const * input = static_cast<hkpConvexPieceShape const *>(shape);
        __declspec(align(16)) hkpShapeBuffer scratch;
        hkGeometry * geom = new hkGeometry;
        for (int i = 0; i < input->m_numDisplayShapeKeys; ++i)
        {
            hkpTriangleShape const * triangleShape = static_cast<hkpTriangleShape const *>(
                input->m_displayMesh->getChildShape(input->m_displayShapeKeys[i], scratch));
            hkGeometry::Triangle * tri = geom->m_triangles.expandBy(1);
            int index = geom->m_vertices.getSize();
            tri->set(index, index + 1, index + 2);
            for (int j = 0; j < 3; ++j)
            {
                hkVector4 * vertex = geom->m_vertices.expandBy(1);
                vertex->setTransformedPos(transform, triangleShape->getVertex(j));
            }
        }
        hkDisplayConvex * displayGeom = new hkDisplayConvex(geom);
        geometries.pushBack(displayGeom);
        break;
    }
    case HK_SHAPE_SAMPLED_HEIGHT_FIELD:
    {
        hkpSampledHeightFieldShape const * heightField = static_cast<hkpSampledHeightFieldShape const *>(shape);
        hkDisplayGeometry * display = getCurrentRawGeometry(geometries);
        hkGeometry * geom = display->getGeometry();
#line 393
        HK_ASSERT(0x34673afe, geom != HK_NULL);
        hkVector4 scale = heightField->m_intToFloatScale;
        for (int x = 0; x < heightField->m_xRes - 1; ++x)
        {
            for (int z = 0; z < heightField->m_zRes - 1; ++z)
            {
                hkVector4 start;
                start.set(x + 0.0f, heightField->getHeightAt(x, z), z + 0.0f, 0);
                start.mul4(scale);
                hkVector4 v1;
                v1.set(x + 0.0f, heightField->getHeightAt(x, z + 1), z + 1.0f, 0);
                v1.mul4(scale);
                hkVector4 v2;
                v2.set(x + 1.0f, heightField->getHeightAt(x + 1, z), z + 0.0f, 0);
                v2.mul4(scale);
                hkVector4 v3;
                v3.set(x + 1.0f, heightField->getHeightAt(x + 1, z + 1), z + 1.0f, 0);
                v3.mul4(scale);
                int v0 = geom->m_vertices.getSize();
                geom->m_vertices.expandBy(1)->setTransformedPos(transform, start);
                geom->m_vertices.expandBy(1)->setTransformedPos(transform, v1);
                geom->m_vertices.expandBy(1)->setTransformedPos(transform, v2);
                geom->m_vertices.expandBy(1)->setTransformedPos(transform, v3);
                if (heightField->getTriangleFlip())
                {
                    geom->m_triangles.expandBy(1)->set(v0, v0 + 1, v0 + 3);
                    geom->m_triangles.expandBy(1)->set(v0, v0 + 3, v0 + 2);
                }
                else
                {
                    geom->m_triangles.expandBy(1)->set(v0, v0 + 1, v0 + 2);
                    geom->m_triangles.expandBy(1)->set(v0 + 3, v0 + 2, v0 + 1);
                }
            }
        }
        break;
    }
    default:
        for (int i = 0; i < hkpUserShapeDisplayBuilder::getInstance().m_builders.getSize(); ++i)
        {
            if (hkpUserShapeDisplayBuilder::getInstance().m_builders[i].m_type == shape->getType())
            {
                hkpUserShapeDisplayBuilder::getInstance().m_builders[i].m_builder(shape, transform, geometries, this);
                continue;
            }
        }
    }
}

hkDisplayGeometry * hkpShapeDisplayBuilder::getCurrentRawGeometry(hkArray<hkDisplayGeometry *> & geometries)
{
    if (!m_currentRawGeometry)
    {
        hkGeometry * geometry = new hkGeometry;
        m_currentRawGeometry = new hkDisplayConvex(geometry);
        geometries.pushBack(m_currentRawGeometry);
    }
    return m_currentRawGeometry;
}

void hkpShapeDisplayBuilder::resetCurrentRawGeometry()
{
    m_currentRawGeometry = HK_NULL;
}

void hkpUserShapeDisplayBuilder::registerUserShapeDisplayBuilder(BuildFunction builder, hkpShapeType type)
{
    for (int i = 0; i < m_builders.getSize(); ++i)
    {
        if (m_builders[i].m_type == type)
        {
#line 473
            HK_WARN(0x7bbfa3c4, "You have registered two shape display builders for user type" << type << ". Do you have two different shapes with this type?");
            return;
        }
    }
    UserShapeBuilder entry;
    entry.m_builder = builder;
    entry.m_type = type;
    m_builders.pushBack(entry);
}

void hkpShapeDisplayBuilder::addObjectToDebugDisplay(hkpShape const * shape, hkTransform & transform, unsigned long id)
{
    hkpShapeDisplayBuilderEnvironment env;
    hkpShapeDisplayBuilder builder(env);
    hkArray<hkDisplayGeometry *> displayGeometries;
    builder.buildDisplayGeometries(shape, displayGeometries);
    hkDebugDisplay::getInstance().addGeometry(displayGeometries, transform, id, 0, reinterpret_cast<unsigned long>(shape));
    while (displayGeometries.getSize())
    {
        delete displayGeometries[0];
        displayGeometries.removeAt(0);
    }
}

hkSphere::hkSphere()
{
}

hkVector4 const & hkSphere::getPosition() const
{
    return m_pos;
}

void * hkGeometry::operator new(unsigned int nbytes)
{
#undef __FILE_HAVOK__
#define __FILE_HAVOK__ "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Common/Base/Types/Geometry/hkGeometry.h"
#line 19
    HK_ASSERT(0x6c787b7f, nbytes == sizeof(hkGeometry));
    void * object = hkMemoryRouter::getInstance().heap().blockAlloc(nbytes);
    return object;
}

hkpShape const * hkpListShape::getChildShapeInl(int index) const
{
    return m_childInfo[index].m_shape;
}

hkVector4 const & hkpTriangleShape::getExtrusion() const
{
    return m_extrusion;
}

float hkpSampledHeightFieldShape::getHeightAt(int x, int z) const
{
    return getHeightAtImpl(x, z);
}

hkBool hkpSampledHeightFieldShape::getTriangleFlip() const
{
    return getTriangleFlipImpl();
}

hkVector4 const & hkpPlaneShape::getPlane() const
{
    return m_plane;
}

hkArray<hkpMultiRayShape::Ray> const & hkpMultiRayShape::getRays() const
{
    return m_rays;
}

void * hkDisplayGeometry::operator new(unsigned int size)
{
    HK_ASSERT_OBJECT_SIZE_OK_FUNC(size);
    hkReferencedObject * object = static_cast<hkReferencedObject *>(hkMemoryRouter::getInstance().heap().blockAlloc(size));
    object->m_memSizeAndFlags = static_cast<hkUint16>(size);
    return object;
}

hkTransform & hkDisplayGeometry::getTransform()
{
    return m_transform;
}
