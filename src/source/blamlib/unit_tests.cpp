/* ---------- headers */

#include "blamlib\unit_tests.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "foundation\baselib\errors\output\output_globals.h"
#include "omaha\math\real_math.h"
#include "omaha\profiler\profiler_stopwatch.h"

/* ---------- prototypes */

extern void static_arrays_test(void);
extern void real_math_test(void);

/* ---------- public code */

void unit_test_initialize(void)
{
    c_stop_watch timer;
    static_arrays_test();
    real_math_test();

    s_static_string<256> message;
    message.print("unit_test_initialize() took %dms\n",
        static_cast<long>(timer.total_elapsed_time_in_seconds() * 1000.0f +
            real_sgn(timer.total_elapsed_time_in_seconds() * 1000.0f) * 0.5f));
    output_debug_string(message);
}

void unit_test_dispose(void)
{
}

void unit_test_update(void)
{
}
