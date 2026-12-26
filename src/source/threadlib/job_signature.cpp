/* ---------- headers */

#include "threadlib\job_signature.h"
#include "foundation\baselib\datatypes\hash.h"
#include "core\corelib\cseries\cseries_string.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_job_pre_post::c_job_pre_post(void (*pre)(void), void (*post)(void), char const * context)
{
    m_pre = pre;
    m_post = post;
    m_context_name = context;
    m_context = context_string_hash(context);
}

unsigned long context_string_hash(char const * context)
{
    c_hash hash;
    hash.add_data_range(context, csstrnlen(context, 256));
    return hash.get_hash();
}

/* ---------- private code */
