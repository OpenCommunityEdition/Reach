#ifndef __REPLICATION_EVENT_MANAGER_H__
#define __REPLICATION_EVENT_MANAGER_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\replication\\replication_event_manager.h"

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
    c_replication_outgoing_event * new_outgoing_event(void);
    void delete_outgoing_event(c_replication_outgoing_event * event);
    void send_event(unsigned long outgoing_view_mask, c_replication_outgoing_event * event);
    void validate(void) const;

    void register_client(c_simulation_event_handler * client)
    {
        assert_tag_debug_untracked_jul_11_2011(132, client!=NULL);
        assert_tag_debug_untracked_jul_11_2011(133, m_client==NULL);
        m_client = client;
    }

    void deregister_client(c_simulation_event_handler const * client)
    {
        assert_tag_debug_untracked_jul_11_2011(142, client!=NULL);
        assert_tag_debug_untracked_jul_11_2011(143, m_client==client);
        m_client = NULL;
    }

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

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __REPLICATION_EVENT_MANAGER_H__

