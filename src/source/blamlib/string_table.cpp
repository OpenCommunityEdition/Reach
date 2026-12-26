/* ---------- headers */

#include "omaha\game\megalogamengine\string_table.h"
#include "omaha\physics\havok_memory.h"

/* ---------- constants */

static long const k_string_table_scratch_buffer_size = 300 * 1024;

/* ---------- globals */

static c_havok_overflow_memory_borrower borrower;

/* ---------- public code */

c_string_table_scratch_buffer::c_string_table_scratch_buffer(void)
{
    borrower.initialize("string table scratch buffer", k_string_table_scratch_buffer_size);
}

c_string_table_scratch_buffer::~c_string_table_scratch_buffer(void)
{
    borrower.dispose();
}

void * c_string_table_scratch_buffer::get_buffer(void)
{
    return borrower.get_buffer();
}

unsigned long c_string_table_scratch_buffer::get_buffer_size(void)
{
    return borrower.get_buffer_size();
}
