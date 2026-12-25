#ifndef __SIMULATION_ENTITY_UPDATE_THROTTLER_H__
#define __SIMULATION_ENTITY_UPDATE_THROTTLER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

template<long k_ticks_between_updates>
class c_entity_update_throttler
{
public:
    bool notify_update_desired(void)
    {
        bool update_now = false;
        if (m_ticks_until_update_allowed > 0)
        {
            m_update_pending = true;
        }
        else
        {
            update_now = true;
            m_ticks_until_update_allowed = k_ticks_between_updates;
        }
        return update_now;
    }

private:
    unsigned char m_ticks_until_update_allowed; // 0x0
    bool m_update_pending; // 0x1
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SIMULATION_ENTITY_UPDATE_THROTTLER_H__

