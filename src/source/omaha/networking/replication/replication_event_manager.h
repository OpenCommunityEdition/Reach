#ifndef __REPLICATION_EVENT_MANAGER_H__
#define __REPLICATION_EVENT_MANAGER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_replication_entity_manager;
class c_replication_event_manager_view;
class c_replication_outgoing_event;
class c_simulation_event_handler;

class c_replication_event_manager
{
public:
    c_replication_event_manager(void);
    ~c_replication_event_manager(void);
    void initialize(c_replication_entity_manager * entity_manager);
    void reset(void);
    void destroy(void);
    void register_view(long view_index, c_replication_event_manager_view * view);
    void deregister_view(long view_index);
    void validate(void) const;

private:
    c_replication_entity_manager * m_entity_manager; // 0x0
    c_simulation_event_handler * m_client; // 0x4
    unsigned long m_view_mask; // 0x8
    c_replication_event_manager_view * m_views[15]; // 0xC
    long m_outgoing_event_count; // 0x48
    c_replication_outgoing_event * m_outgoing_event_list; // 0x4C
}; // 0x50

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __REPLICATION_EVENT_MANAGER_H__

