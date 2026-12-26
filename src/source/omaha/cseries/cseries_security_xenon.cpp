#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\cseries_security_xenon.cpp"

/* ---------- headers */

#include "omaha\cseries\cseries_security_xenon.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport_security.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void security_generate_title_hash(
    void * buffer,
    long size,
    bool a3,
    s_security_title_hash * out_hash)
{
    memset(out_hash, 0, sizeof(*out_hash));
    if (!XTitleHash(buffer, size, out_hash->data, sizeof(out_hash->data)))
    {
        generate_event(_event_critical, "networking:security: XTitleHash failed!");
    }
}

void security_run_unit_tests(void)
{
    generate_event(_event_message, "networking:security: starting unit tests");

    s_security_title_hash hash;
    memset(&hash, 0, sizeof(hash));

    unsigned char salt[16];
    memset(salt, 0, sizeof(salt));

    if (!XTitleHash(salt, sizeof(salt), hash.data, sizeof(hash.data)))
    {
        generate_event(_event_error, "networking:security: XTitleHash failed!");
    }
    else
    {
        generate_event(
            _event_message,
            "networking:security: XTitleHash complete (salt %I64x... %d bytes, hash %I64x...)",
            *reinterpret_cast<unsigned __int64 *>(salt),
            sizeof(salt),
            *reinterpret_cast<unsigned __int64 *>(hash.data));
    }

    transport_secure_random(sizeof(salt), salt);

    if (!XTitleHash(salt, sizeof(salt), hash.data, sizeof(hash.data)))
    {
        generate_event(_event_error, "networking:security: XTitleHash failed!");
    }
    else
    {
        generate_event(
            _event_message,
            "networking:security: XTitleHash complete (salt %I64x... %d bytes, hash %I64x...)",
            *reinterpret_cast<unsigned __int64 *>(salt),
            sizeof(salt),
            *reinterpret_cast<unsigned __int64 *>(hash.data));
    }

    for (long index = 0; index < 8; index++)
    {
        s_security_title_hash check_hash;
        memset(&check_hash, 0, sizeof(check_hash));

        if (!XTitleHash(salt, sizeof(salt), check_hash.data, sizeof(check_hash.data)))
        {
            generate_event(_event_error, "networking:security: XTitleHash failed!");
        }

        vassert_tag_debug_untracked_jul_11_2011(
            500,
            memcmp(&hash, &check_hash, sizeof(hash)) == 0,
            "security unit test failed!");
    }
}

/* ---------- private code */
