/* ---------- headers */

#include "blamlib\megalogamengine_map_permissions.h"

#include "core\corelib\cseries\cseries_events.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_options.h"
#include "omaha\memory\bitstream.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void c_megalogamengine_map_permissions::initialize(void)
{
    memset(this, 0, sizeof(*this));
    m_default_permission = true;
}

bool c_megalogamengine_map_permissions::is_valid(void) const
{
    return m_exceptions.count() >= 0 && m_exceptions.count() <= k_maximum_megalogamengine_map_permission_exceptions;
}

void c_megalogamengine_map_permissions::encode(c_bitstream * bitstream) const
{
    bitstream->write_count<k_maximum_megalogamengine_map_permission_exceptions>("exception-count", m_exceptions.count());
    for (long index = 0; index < m_exceptions.count(); index++)
    {
        bitstream->write_signed_integer("map-id", m_exceptions[index], 16);
    }
    bitstream->write_bool("default-permission", m_default_permission);
}

void c_megalogamengine_map_permissions::decode(c_bitstream * bitstream)
{
    initialize();
    long exception_count = bitstream->read_count<k_maximum_megalogamengine_map_permission_exceptions>("exception-count");
    if (exception_count >= 0 && exception_count <= k_maximum_megalogamengine_map_permission_exceptions)
    {
        m_exceptions.resize(exception_count);
        for (long index = 0; index < exception_count; index++)
        {
            m_exceptions[index] = static_cast<short>(bitstream->read_signed_integer("map-id", 16));
        }
        m_default_permission = bitstream->read_bool("default-permission");
    }
    else
    {
        generate_event(_event_error, "megalogamengine:map_permissions: read out-of-range exception count %d", exception_count);
    }
}

bool c_megalogamengine_map_permissions::is_default_map_allowed(e_map_id map_id) const
{
    bool allowed = m_default_permission;
    if (map_in_exception_list(map_id))
    {
        allowed = !allowed;
    }
    return allowed;
}

/* ---------- private code */

bool c_megalogamengine_map_permissions::map_in_exception_list(e_map_id map_id) const
{
    bool found = false;
    for (long index = 0; index < m_exceptions.count(); index++)
    {
        if (m_exceptions[index] == map_id)
        {
            found = true;
            break;
        }
    }
    return found;
}
