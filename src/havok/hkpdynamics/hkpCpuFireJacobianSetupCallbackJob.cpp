/* ---------- headers */

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_LIBRARY_BUILD
#define HK_SOURCE_ROOT "c:\\omaha\\main\\shared\\libraries\\havok\\Source\\"

#include "havok/hkpdynamics/hkpCpuFireJacobianSetupCallbackJob.h"
#include "havok/hkpdynamics/hkpEntity.h"
#include "havok/hkpdynamics/hkpSimulationIsland.h"
#include "havok/hkpdynamics/hkpSimpleContactConstraintData.h"
#include "havok/hkpdynamics/hkpWorldConstraintUtil.h"
#include "havok/hkbase/hkMonitorStream.h"
#include "havok/hkbase/hkMemoryRouter.h"
#include "havok/hkbase/hkError.h"

/* ---------- constants */

#undef __FILE_HAVOK__
#define __FILE_HAVOK__ ".\\World\\Simulation\\Multithreaded\\Cpu\\hkpCpuFireJacobianSetupCallbackJob.cpp"

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

hkpModifierConstraintAtom * hkpConstraintInstance::getConstraintModifiers() const
{
    return m_constraintModifiers;
}

hkJobQueue::JobStatus hkpSingleThreadedJobsOnIsland::cpuFireJacobianSetupCallbackJob(
    hkpMtThreadStructure & tlStruct,
    hkJobQueue & jobQueue,
    hkJobQueue::JobQueueEntry & nextJobOut)
{
    hkpFireJacobianSetupCallback * job = reinterpret_cast<hkpFireJacobianSetupCallback *>(&nextJobOut);
    hkpBuildJacobianTaskHeader * taskHeader = job->m_taskHeader;
    hkpConstraintQueryIn in = tlStruct.m_constraintQueryIn;

    if (taskHeader->m_tasks.m_numCallbackPairs > 0)
    {
        HK_MONITOR_TIMER_LIST("LtIntegrate", "StConstraintCallbacks");

        for (int i = 0; i < taskHeader->m_tasks.m_numCallbackPairs; i++)
        {
            hkConstraintInternal * ci = taskHeader->m_tasks.m_callbackPairs[i].m_internal;

            in.m_constraintInstance = ci->m_constraint;
            in.m_constraintRuntime = ci->m_runtime;
            in.m_bodyA = hkAddByteOffset(taskHeader->m_accumulatorsBase, ci->m_entities[0]->m_solverData);
            in.m_bodyB = hkAddByteOffset(taskHeader->m_accumulatorsBase, ci->m_entities[1]->m_solverData);

            hkpEntity * bodyA = ci->m_entities[0];
            hkpEntity * bodyB = ci->m_entities[1];

            if (!bodyA->isFixed())
            {
                bodyA->markForWrite();
            }
            if (!bodyB->isFixed())
            {
                bodyB->markForWrite();
            }

            in.m_transformA = &ci->m_constraint->getEntityA()->getCollidable()->getTransform();
            in.m_transformB = &ci->m_constraint->getEntityB()->getCollidable()->getTransform();

            if (ci->m_callbackRequest & (0xf & ~(hkConstraintInternal::CALLBACK_REQUEST_SETUP_PPU_ONLY | hkConstraintInternal::CALLBACK_REQUEST_SETUP_CALLBACK)))
            {
#line 59
                HK_ASSERT2(0x0451ace7, ( ci->m_constraint->getData()->getType() == hkpConstraintData::CONSTRAINT_TYPE_CONTACT ), "Only contact constraints can have these callback requests");

                hkpSimpleContactConstraintData * contactData = static_cast<hkpSimpleContactConstraintData *>(ci->m_constraint->getDataRw());
                hkpModifierConstraintAtom * prevModifiers = ci->m_constraint->getConstraintModifiers();
                hkpConstraintAtom * terminalAtom = hkpWorldConstraintUtil::getTerminalAtom(ci);
                hkpSimpleContactConstraintAtom * atom = static_cast<hkpSimpleContactConstraintAtom *>(terminalAtom);

                hkSimpleContactConstraintData_fireCallbacks(contactData, &in, atom, hkpContactPointEvent::TYPE_EXPAND_MANIFOLD);

                hkpModifierConstraintAtom * curModifiers = ci->m_constraint->getConstraintModifiers();
                if (prevModifiers != curModifiers)
                {
                    hkpConstraintAtom const ** taskAtom = taskHeader->m_tasks.m_callbackPairs[i].m_taskAtom;
                    *taskAtom = curModifiers;
                    *reinterpret_cast<hkUint16 *>(reinterpret_cast<char *>(taskAtom) + 20) = curModifiers->m_modifierAtomSize;
                }
            }

            if (ci->m_callbackRequest & hkConstraintInternal::CALLBACK_REQUEST_SETUP_CALLBACK)
            {
                ci->m_constraint->getDataRw()->buildJacobianCallback(in);
            }

            if (!bodyB->isFixed())
            {
                bodyB->unmarkForWrite();
            }
            if (!bodyA->isFixed())
            {
                bodyA->unmarkForWrite();
            }
        }

        taskHeader->m_tasks.m_callbackPairs[0].m_internal->getMasterEntity()->getSimulationIsland()->getMultiThreadCheck().unmarkForRead();

        hkDeallocateChunk(taskHeader->m_tasks.m_callbackPairs, taskHeader->m_tasks.m_numCallbackPairs, 3);
        taskHeader->m_tasks.m_callbackPairs = 0;
        taskHeader->m_tasks.m_numCallbackPairs = 0;

        HK_MONITOR_TIMER("lt");
    }

    return jobQueue.finishJobAndGetNextJob(&nextJobOut, nextJobOut, hkJobQueue::WAIT_FOR_NEXT_JOB);
}
