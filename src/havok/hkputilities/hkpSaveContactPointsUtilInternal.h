#pragma once

#ifdef HK_SAVECONTACTPOINTSUTIL_INTERNAL
namespace
{
    class hkEntitySelectorAll : public hkpSaveContactPointsUtil::EntitySelector
    {
    public:
        hkEntitySelectorAll() {}
        virtual int isEntityOk(hkpEntity const *) { return true; }
    };

    class hkEntitySelectorListed : public hkpSaveContactPointsUtil::EntitySelector
    {
    public:
        hkEntitySelectorListed(hkpEntity ** entities, int numEntities)
        {
            m_entities.clear();
            m_entities.reserve(numEntities);
            for (int i = 0; i < numEntities; ++i)
            {
                m_entities.insert(reinterpret_cast<unsigned long>(entities[i]), 1);
            }
        }

        virtual int isEntityOk(hkpEntity const * entity)
        {
            return m_entities.getWithDefault(reinterpret_cast<unsigned long>(entity), 0);
        }

    private:
        hkMap<unsigned long, unsigned long> m_entities;
    };
}
#endif // HK_SAVECONTACTPOINTSUTIL_INTERNAL
