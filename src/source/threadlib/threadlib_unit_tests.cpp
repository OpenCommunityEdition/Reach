/* ---------- headers */

#include "threadlib\threadlib_unit_tests.h"

/* ---------- prototypes */

extern void output_message(char const * format, ...);

/* ---------- public code */

void threadlib_run_unit_tests(void)
{
    long const test_count = 5;
    output_message("threadlib_run_unit_tests started\r\n");
    for (long index = 0; index < test_count; ++index)
    {
        s_unit_test_function * test = &g_threadlib_unit_test_functions[index];
        output_message("running %s...\r\n", test->name);
        test->function();
    }
    output_message("threadlib_run_unit_tests completed\r\n");
}
