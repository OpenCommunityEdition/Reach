#ifndef __REPLICATION_EVENT_H__
#define __REPLICATION_EVENT_H__
#pragma once

/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\cseries\cseries.h"
#include "omaha\networking\network_memory.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_event.h"

/* ---------- constants */

enum
{
    k_replication_event_maximum_type_count = 64,
    k_event_entity_reference_count = 2,
};

enum e_replication_event_state
{
    _replication_event_state_initializing = 0,
    _replication_event_state_ready,
    k_replication_event_state_count,
};

/* ---------- definitions */

class c_replication_outgoing_event
{
    friend class c_replication_event_manager;
    friend class c_replication_event_manager_view;

public:
    void validate(void) const;
    long get_type(void) const
    {
        return m_type;
    }

    void set_type(long type)
    {
        assert_tag_debug_untracked_jul_11_2011(166, type>=0 && type<k_replication_event_maximum_type_count);
        m_type = type;
    }

    void set_entity_reference(long reference_index, long entity_index)
    {
        assert_tag_debug_untracked_jul_11_2011(172, reference_index>=0 && reference_index<k_event_entity_reference_count);
        m_entity_references[reference_index] = entity_index;
    }

    long get_entity_reference(long reference_index) const
    {
        assert_tag_debug_untracked_jul_11_2011(178, reference_index>=0 && reference_index<k_event_entity_reference_count);
        return m_entity_references[reference_index];
    }

    bool set_payload(unsigned char const * payload, long payload_size)
    {
        void * payload_block = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 184, _network_memory_block_replication_event_payload, payload_size);
        bool success = false;
        if (payload_block != NULL)
        {
            m_payload_data_size = payload_size;
            m_payload_data = static_cast<unsigned char *>(payload_block);
            memcpy(m_payload_data, payload, payload_size);
            success = true;
        }
        return success;
    }

    unsigned char const * get_payload_data(void) const;

    long get_payload_size(void) const
    {
        return m_payload_data_size;
    }

    void set_cancel_timer(long milliseconds)
    {
        assert_tag_debug_untracked_jul_11_2011(216, milliseconds==NONE||milliseconds>0);
        m_cancel_timer_milliseconds = milliseconds;
    }

    void set_replication_family_index(long replication_family_index)
    {
        m_replication_family_index = replication_family_index;
    }

    long get_replication_family_index(void);

private:
    void make_ready(void);

    e_replication_event_state m_state;           // 0x00
    long m_type;                                 // 0x04
    long m_replication_family_index;             // 0x08
    unsigned long m_timestamp;                   // 0x0C
    long m_cancel_timer_milliseconds;            // 0x10
    long m_entity_references[k_event_entity_reference_count]; // 0x14
    unsigned char * m_payload_data;              // 0x1C
    long m_payload_data_size;                    // 0x20
    unsigned long m_outgoing_mask;               // 0x24
    unsigned long m_pending_acknowledgement_mask;// 0x28
    c_replication_outgoing_event * m_next;       // 0x2C
    long m_event_manager_index;                  // 0x30
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __REPLICATION_EVENT_H__
