#pragma once

#include "havok/hkbase/hkFinishLoadedObjectFlag.h"
#include "havok/hkbase/hkError.h"

class hkpMaterial
{
public:
    enum ResponseType
    {
        RESPONSE_INVALID = 0,
        RESPONSE_SIMPLE_CONTACT = 1,
        RESPONSE_REPORTING = 2,
        RESPONSE_NONE = 3,
        RESPONSE_MAX_ID = 4
    };

    ResponseType getResponseType() const;
    float getFriction() const;
    float getRestitution() const;
    void setFriction(float newFriction);
    void setRestitution(float newRestitution);
    void setResponseType(ResponseType t);
    static float getCombinedFriction(float frictionA, float frictionB);
    static float getCombinedRestitution(float restitutionA, float restitutionB);
    static hkClass const & staticClass();
    static struct hkInternalClassMember const Members[];

    static void * operator new(unsigned int n, void * storage)
    {
        if (n != sizeof(hkpMaterial))
        {
            if (hkSingleton<hkError>::getInstance().message(hkError::MESSAGE_ASSERT,
                0x77bb90a1, "n == sizeof(hkpMaterial)",
                "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\Physics/Dynamics/Common/hkpMaterial.h", 17))
            {
                __debugbreak();
            }
        }
        return storage;
    }

    hkpMaterial()
        : m_friction(0.5f)
        , m_restitution(0.4f)
    {
    }

    explicit hkpMaterial(hkFinishLoadedObjectFlag flag)
    {
    }

    hkEnum<ResponseType, signed char> m_responseType;
    float m_friction;
    float m_restitution;
};
