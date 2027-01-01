#define HK_DISABLE_MATH_CONSTRUCTORS

/* ---------- headers */

#include "havok\hkpcollide\hkpSymmetricAgentLinearCast.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

/* ---------- private code */

void hkpSymmetricAgentFlipCollector::addCdPoint(hkpCdPoint const & point)
{
    hkpCdPoint flipped(point.m_cdBodyB, point.m_cdBodyA);
    flipped.m_contact.setFlipped(point.m_contact);
    m_collector.addCdPoint(flipped);
    m_earlyOutDistance = m_collector.getEarlyOutDistance();
}

void hkpSymmetricAgentFlipCastCollector::addCdPoint(hkpCdPoint const & point)
{
    hkpCdPoint flipped(point.m_cdBodyB, point.m_cdBodyA);
    flipped.m_contact.getPosition().setAddMul4(point.m_contact.getPosition(), m_path, point.m_contact.getDistanceSimdReal());
    flipped.m_contact.getSeparatingNormal().setNeg3(point.m_contact.getSeparatingNormal());
    m_collector.addCdPoint(flipped);
    m_earlyOutDistance = m_collector.getEarlyOutDistance();
}

void hkpSymmetricAgentFlipBodyCollector::addCdBodyPair(hkpCdBody const & bodyA, hkpCdBody const & bodyB)
{
    m_collector.addCdBodyPair(bodyB, bodyA);
    m_earlyOut = m_collector.getEarlyOut();
}

/* ---------- reverse engineering */

// public: virtual void hkpSymmetricAgentFlipCollector::addCdPoint(struct hkpCdPoint const &);
// public: virtual void hkpSymmetricAgentFlipCastCollector::addCdPoint(struct hkpCdPoint const &);
// public: virtual void hkpSymmetricAgentFlipBodyCollector::addCdBodyPair(class hkpCdBody const &, class hkpCdBody const &);
// public: class hkVector4const & hkContactPoint::getSeparatingNormal(void) const;
// public: class hkSimdReal hkContactPoint::getDistanceSimdReal(void) const;
// public: hkpCdPoint::hkpCdPoint(class hkpCdBody const &, class hkpCdBody const &);
// public: float hkpCdPointCollector::getEarlyOutDistance(void) const;

//public: virtual void hkpSymmetricAgentFlipCollector::addCdPoint(struct hkpCdPoint const &)
//{
//    mangled_ppc("?addCdPoint@hkpSymmetricAgentFlipCollector@@UAAXABUhkpCdPoint@@@Z");
//};

//public: virtual void hkpSymmetricAgentFlipCastCollector::addCdPoint(struct hkpCdPoint const &)
//{
//    mangled_ppc("?addCdPoint@hkpSymmetricAgentFlipCastCollector@@UAAXABUhkpCdPoint@@@Z");
//};

//public: virtual void hkpSymmetricAgentFlipBodyCollector::addCdBodyPair(class hkpCdBody const &, class hkpCdBody const &)
//{
//    mangled_ppc("?addCdBodyPair@hkpSymmetricAgentFlipBodyCollector@@UAAXABVhkpCdBody@@0@Z");
//};

//public: class hkVector4const & hkContactPoint::getSeparatingNormal(void) const
//{
//    mangled_ppc("?getSeparatingNormal@hkContactPoint@@QBAABVhkVector4@@XZ");
//};

//public: class hkSimdReal hkContactPoint::getDistanceSimdReal(void) const
//{
//    mangled_ppc("?getDistanceSimdReal@hkContactPoint@@QBA?AVhkSimdReal@@XZ");
//};

//public: hkpCdPoint::hkpCdPoint(class hkpCdBody const &, class hkpCdBody const &)
//{
//    mangled_ppc("??0hkpCdPoint@@QAA@ABVhkpCdBody@@0@Z");
//};

//public: float hkpCdPointCollector::getEarlyOutDistance(void) const
//{
//    mangled_ppc("?getEarlyOutDistance@hkpCdPointCollector@@QBAMXZ");
//};

