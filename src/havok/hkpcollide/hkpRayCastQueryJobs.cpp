#include "havok/hkpcollide/hkpRayCastQueryJobs.h"

void hkpShapeRayCastJob::setRunsOnSpuOrPpu()
{
    // Xenon has no SPU scheduling mode to select.
}

void hkpWorldRayCastJob::setRunsOnSpuOrPpu()
{
    // Xenon has no SPU scheduling mode to select.
}
