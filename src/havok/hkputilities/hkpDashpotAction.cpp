/* ---------- headers */

#include "havok\hkputilities\hkpDashpotAction.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#include "havok/hkbase/hkMathTypes.h"
#include "havok/hkbase/hkStepInfo.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkpdynamics/hkpRigidBody.h"
#include <ppcintrinsics.h>

#define __FILE_HAVOK__ ".\\Actions\\Dashpot\\hkpDashpotAction.cpp"

hkpDashpotAction::hkpDashpotAction(hkpRigidBody * a, hkpRigidBody * b, unsigned long userData)
    : hkpBinaryAction(a, b, userData), m_strength(0.1f), m_damping(0.01f)
{
    m_point[0].setZero4();
    m_point[1].setZero4();
}

void hkpDashpotAction::applyAction(hkStepInfo const & step)
{
    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand * timer = reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
            timer->m_commandAndMonitor = "TtDashpot";
            timer->setTime();
            stream.setEnd(reinterpret_cast<char *>(timer + 1));
        }
    }
    const float scale = 151.0f;
    const float dt = scale * step.m_deltaTime;
    hkpRigidBody * ra = static_cast<hkpRigidBody *>(m_entityA);
    hkpRigidBody * rb = static_cast<hkpRigidBody *>(m_entityB);
#line 39
    HK_ASSERT2(0xf568efca, ra && rb, "Bodies not set in dashpot.");

    hkVector4 pa;
    pa.setTransformedPos(ra->getTransform(), m_point[0]);
    hkVector4 const & va = ra->getLinearVelocity();
    hkVector4 pb;
    pb.setTransformedPos(rb->getTransform(), m_point[1]);
    hkVector4 const & vb = rb->getLinearVelocity();

    {
        hkVector4 deltaPos;
        hkVector4 deltaVel;
        deltaPos.setSub4(pa, pb);
        deltaVel.setSub4(va, vb);
        m_impulse.setMul4(dt * m_strength, deltaPos);
        deltaVel.mul4(dt * m_damping);
        m_impulse.add4(deltaVel);

        hkVector4 negativeImpulse;
        negativeImpulse.setMul4(-1.0f, m_impulse);
        ra->applyPointImpulse(negativeImpulse, pa);
        rb->applyPointImpulse(m_impulse, pb);
    }
    {
        hkMonitorStream & stream = hkMonitorStream::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand * timer = reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
            timer->m_commandAndMonitor = "Et";
            timer->setTime();
            stream.setEnd(reinterpret_cast<char *>(timer + 1));
        }
    }
}

hkpAction * hkpDashpotAction::clone(hkArray<hkpEntity *> const & newEntities,
    hkArray<hkpPhantom *> const & newPhantoms) const
{
#line 86
    HK_ASSERT2(0xf568efca, newEntities.getSize() == 2, "Wrong clone parameters given to a spring action (needs 2 bodies).");
    if (newEntities.getSize() != 2)
        return 0;
#line 90
    HK_ASSERT2(0x736ad5a4, newPhantoms.getSize() == 0, "Wrong clone parameters given to a spring action (needs 0 phantoms).");
    if (newPhantoms.getSize() != 0)
        return 0;

    hkpDashpotAction * action = new hkpDashpotAction(static_cast<hkpRigidBody *>(newEntities[0]),
        static_cast<hkpRigidBody *>(newEntities[1]), m_userData);
    action->m_point[0] = m_point[0];
    action->m_point[1] = m_point[1];
    action->m_strength = m_strength;
    action->m_damping = m_damping;
    action->m_impulse = m_impulse;
    return action;
}
#undef __FILE_HAVOK__

void hkMonitorStream::setEnd(char * end)
{
    m_end = end;
}

void hkMonitorStream::TimerCommand::setTime()
{
    m_time0 = static_cast<unsigned int>(__mftb());
}

/* ---------- private code */

/* ---------- reverse engineering */

// public: hkpDashpotAction::hkpDashpotAction(class hkpRigidBody *, class hkpRigidBody *, unsigned long);
// public: virtual void hkpDashpotAction::applyAction(class hkStepInfo const &);
// public: virtual class hkpAction * hkpDashpotAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const;
// public: void hkMonitorStream::setEnd(char *);
// public: void hkMonitorStream::TimerCommand::setTime(void);

//public: hkpDashpotAction::hkpDashpotAction(class hkpRigidBody *, class hkpRigidBody *, unsigned long)
//{
//    mangled_ppc("??0hkpDashpotAction@@QAA@PAVhkpRigidBody@@0K@Z");
//};

//public: virtual void hkpDashpotAction::applyAction(class hkStepInfo const &)
//{
//    mangled_ppc("?applyAction@hkpDashpotAction@@UAAXABVhkStepInfo@@@Z");
//};

//public: virtual class hkpAction * hkpDashpotAction::clone(class hkArray<class hkpEntity *, struct hkContainerHeapAllocator> const &, class hkArray<class hkpPhantom *, struct hkContainerHeapAllocator> const &) const
//{
//    mangled_ppc("?clone@hkpDashpotAction@@UBAPAVhkpAction@@ABV?$hkArray@PAVhkpEntity@@UhkContainerHeapAllocator@@@@ABV?$hkArray@PAVhkpPhantom@@UhkContainerHeapAllocator@@@@@Z");
//};

//public: void hkMonitorStream::setEnd(char *)
//{
//    mangled_ppc("?setEnd@hkMonitorStream@@QAAXPAD@Z");
//};

//public: void hkMonitorStream::TimerCommand::setTime(void)
//{
//    mangled_ppc("?setTime@TimerCommand@hkMonitorStream@@QAAXXZ");
//};

