#include "havok/hkpcollide/hkpCollisionQueryJobs.h"

void hkpPairLinearCastJob::setRunsOnSpuOrPpu()
{
    // Xenon has no SPU scheduling mode to select.
}

void hkpWorldLinearCastJob::setRunsOnSpuOrPpu()
{
    // Xenon has no SPU scheduling mode to select.
}

void hkpPairGetClosestPointsJob::setRunsOnSpuOrPpu()
{
    // Xenon has no SPU scheduling mode to select.
}

void hkpWorldGetClosestPointsJob::setRunsOnSpuOrPpu()
{
    // Xenon has no SPU scheduling mode to select.
}
