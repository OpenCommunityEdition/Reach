#ifndef __REPLICATION_EVENT_H__
#define __REPLICATION_EVENT_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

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

private:
    void make_ready(void);

    e_replication_event_state m_state;           // 0x00
    long m_type;                                 // 0x04
    long m_unknown_08;                           // 0x08
    unsigned long m_timestamp;                   // 0x0C
    long m_cancel_timer_milliseconds;            // 0x10
    long m_entity_references[2];                 // 0x14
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

#endif // __REPLICATION_EVENT_H__
