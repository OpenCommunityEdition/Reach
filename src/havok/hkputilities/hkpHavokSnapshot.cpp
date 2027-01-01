/* ---------- headers */

#include "havok/hkputilities/hkpHavokSnapshot.h"

#include "havok/hkbase/hkError.h"
#include "havok/hkserialize/hkLoader.h"
#include "havok/hkserialize/hkPackfileData.h"
#include "havok/hkserialize/hkRootLevelContainerClass.h"
#include "havok/hkserialize/hkBinaryPackfileWriter.h"
#include "havok/hkserialize/hkXmlPackfileWriter.h"
#include "havok/hkputilities/hkpPhysicsDataClass.h"
#include "havok/hkpdynamics/hkpWorld.h"
#include "havok/hkpdynamics/hkpRigidBodyClass.h"
#include "havok/hkpcollide/hkpStorageMeshShapeClass.h"
#include "havok/hkpcollide/hkpStorageExtendedMeshShapeClass.h"
#include "havok/hkpcollide/hkpStorageSampledHeightFieldShapeClass.h"

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\Serialize\\hkpHavokSnapshot.cpp"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpPhysicsData * hkpHavokSnapshot::load(hkStreamReader * reader, hkPackfileData ** allocatedData)
{
#line 32
    HK_ASSERT2(0x74de3808, reader, "Null hkStreamReader pointer was passed to hkpHavokSnapshot::load");
#line 33
    HK_ASSERT2(0x54c68870, allocatedData, "Null hkPackfileReader::AllocatedData pointer was passed to hkpHavokSnapshot::load");

    if (!reader || !allocatedData)
    {
        return HK_NULL;
    }

    hkLoader loader;
    hkRootLevelContainer * container = loader.load(reader);
    if (!container)
    {
#line 46
        HK_WARN(0x764219fe, "Could not load a hkRootLevelContainer from given stream.");
        return HK_NULL;
    }

    hkpPhysicsData * data = static_cast<hkpPhysicsData *>(container->findObjectByType(hkpPhysicsDataClass.getName()));
    if (!data)
    {
        char const * names[] = { "SnapshotSave", "hkpPhysicsData", HK_NULL };
        for (int i = 0; names[i] != HK_NULL; ++i)
        {
            data = static_cast<hkpPhysicsData *>(container->findObjectByName(names[i]));
            if (data)
            {
                break;
            }
        }
    }

    if (data)
    {
        *allocatedData = loader.m_loadedData[0];
        (*allocatedData)->addReference();
    }

    return data;
}

hkpHavokSnapshot::ConvertListener::~ConvertListener()
{
    for (int i = 0; i < m_objects.getSize(); ++i)
    {
        delete m_objects[i];
    }
}

void hkpHavokSnapshot::ConvertListener::addObjectCallback(void const * & object, hkClass const * & klass)
{
    if (hkpMeshShapeClass.isSuperClass(*klass) && klass != &hkpStorageMeshShapeClass)
    {
        hkpMeshShape const * mesh = static_cast<hkpMeshShape const *>(object);
        hkpStorageMeshShape * storageMesh = new hkpStorageMeshShape(mesh);
        m_objects.pushBack(storageMesh);
        object = storageMesh;
        klass = &hkpStorageMeshShapeClass;
    }
    if (hkpExtendedMeshShapeClass.isSuperClass(*klass) && klass != &hkpStorageExtendedMeshShapeClass)
    {
        hkpExtendedMeshShape const * mesh = static_cast<hkpExtendedMeshShape const *>(object);
        hkpStorageExtendedMeshShape * storageMesh = new hkpStorageExtendedMeshShape(mesh);
        m_objects.pushBack(storageMesh);
        object = storageMesh;
        klass = &hkpStorageExtendedMeshShapeClass;
    }
    else if (hkpSampledHeightFieldShapeClass.isSuperClass(*klass))
    {
        hkpSampledHeightFieldShape const * field = static_cast<hkpSampledHeightFieldShape const *>(object);
        if (field->m_heightfieldType == hkpSampledHeightFieldShape::HEIGHTFIELD_USER)
        {
            hkpStorageSampledHeightFieldShape * storageField = new hkpStorageSampledHeightFieldShape(field);
            m_objects.pushBack(storageField);
            object = storageField;
            klass = &hkpStorageSampledHeightFieldShapeClass;
        }
    }
    else if (hkpRigidBodyClass.isSuperClass(*klass))
    {
        hkpRigidBody const * body = static_cast<hkpRigidBody const *>(object);
        if (hkpWorld * world = body->getWorld())
        {
            if (world->getFixedRigidBody() == body)
            {
                object = HK_NULL;
                klass = HK_NULL;
            }
        }
    }
}

hkBool hkpHavokSnapshot::save(hkpWorld const * world, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout, bool saveContactPoints)
{
#line 137
    HK_ASSERT2(0x4bb93313, world, "Null hkpWorld pointer passed to hkpHavokSnapshot::save.");
#line 138
    HK_ASSERT2(0x23ec02e2, writer, "Null hkStreamWriter passed to hkpHavokSnapshot::save.");

    if (!world || !writer)
    {
        return false;
    }

    hkpWorld * nonConstWorld = const_cast<hkpWorld *>(world);
    hkBool result;
    nonConstWorld->markForWrite();
    {
        hkpPhysicsData physicsData;
        physicsData.populateFromWorld(nonConstWorld, saveContactPoints);
        result = save(&physicsData, writer, binary, layout);
    }
    nonConstWorld->unmarkForWrite();
    return result;
}

hkBool hkpHavokSnapshot::save(hkpPhysicsData const * data, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout)
{
    return saveUnderRootLevel(data, hkpPhysicsDataClass, writer, binary, layout);
}

hkBool hkpHavokSnapshot::saveUnderRootLevel(void const * data, hkClass const & klass, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout)
{
    hkRootLevelContainer container;
    container.m_namedVariants.expandOne().set(klass.getName(), const_cast<void *>(data), &klass);
    return save(&container, hkRootLevelContainerClass, writer, binary, layout, HK_NULL);
}

hkBool hkpHavokSnapshot::save(void const * data, hkClass const & klass, hkStreamWriter * writer, hkBool binary, hkStructureLayout::LayoutRules const * layout, hkPackfileWriter::AddObjectListener * userListener)
{
    bool result = false;
    if (writer)
    {
        hkPackfileWriter * pw;
        if (binary)
        {
            pw = new hkBinaryPackfileWriter();
        }
        else
        {
            pw = new hkXmlPackfileWriter();
        }
        ConvertListener listener;
        hkPackfileWriter::AddObjectListener * l = userListener ? userListener : &listener;
        pw->setContents(data, klass, l);
        char tag[4];
        {
            hkPackfileWriter::Options options;
            tag[0] = 's';
            tag[1] = 'n';
            tag[2] = 'a';
            tag[3] = 'p';
            options.m_userTag = *reinterpret_cast<unsigned int *>(tag);
            if (layout)
            {
                options.m_layout = hkStructureLayout(*layout);
            }
            result = (pw->save(writer, options) == HK_SUCCESS);
        }
        pw->removeReference();
    }
    return result;
}

/* ---------- private code */
