#pragma once

/* ---------- definitions */

#include "havok/hkpcollide/hkpAgentNnMachine.h"

struct hkpBodyVelocity;
struct hkpSimpleConstraintInfoInitInput;

class hkpDynamicsContactMgr : public hkpContactMgr
{
public:
    explicit hkpDynamicsContactMgr(Type type);
    virtual ~hkpDynamicsContactMgr();
    virtual hkpContactPointProperties * getContactPointProperties(unsigned short id);
    virtual hkContactPoint * getContactPoint(unsigned short id);
    virtual void getAllContactPointIds(hkArray<unsigned short> & ids) const;
    virtual Type getType() const = 0;
    virtual void toiCollisionResponseBeginCallback(hkContactPoint const & point, hkpSimpleConstraintInfoInitInput & a, hkpBodyVelocity & va,
                                                hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb);
    virtual void toiCollisionResponseEndCallback(hkContactPoint const & point, float impulse, hkpSimpleConstraintInfoInitInput & a,
                                              hkpBodyVelocity & va, hkpSimpleConstraintInfoInitInput & b, hkpBodyVelocity & vb);
};
