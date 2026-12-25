#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\threadlib\\multithreading\\test\\lockfree_event_queue_tests.cpp"

/* ---------- headers */

#include "foundation\threadlib\multithreading\test\lockfree_event_queue_tests.h"

#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

void lockfree_event_queue_run_unit_test(void)
{
    t_event_queue<s_test_event, 32> event_queue;

    event_queue.initialize();
    event_queue.set_name("test-event-queue");

    {
        s_test_event * event = event_queue.allocate_event();
        assert_tag_debug_untracked_jul_11_2011(39, event);
        event->payload = 5;
        event_queue.queue_event(event);
        assert_tag_debug_untracked_jul_11_2011(42, event_queue.peek_pending_count()==1);
    }

    {
        s_test_event * event = event_queue.acquire_top_event();
        assert_tag_debug_untracked_jul_11_2011(48, event);
        assert_tag_debug_untracked_jul_11_2011(49, event->payload==5);
        assert_tag_debug_untracked_jul_11_2011(50, event_queue.peek_pending_count()==0);
        event = event_queue.release_chain_top_event(event);
        assert_tag_debug_untracked_jul_11_2011(52, event==NULL);

        event = event_queue.acquire_top_event();
        assert_tag_debug_untracked_jul_11_2011(55, event==NULL);
    }

    {
        s_test_event * event1 = event_queue.allocate_event();
        s_test_event * event2 = event_queue.allocate_event();

        assert_tag_debug_untracked_jul_11_2011(65, event1);
        assert_tag_debug_untracked_jul_11_2011(66, event2);
        event1->payload = 9;
        event2->payload = 10;
        event_queue.queue_event(event1);
        event_queue.queue_event(event2);
        assert_tag_debug_untracked_jul_11_2011(71, event_queue.peek_pending_count()==2);
    }

    {
        s_test_event * event_chain = event_queue.acquire_event_chain(_event_queue_chain_order_lifo);

        assert_tag_debug_untracked_jul_11_2011(77, event_chain);
        assert_tag_debug_untracked_jul_11_2011(78, event_chain->payload==9);

        event_chain = event_queue.requeue_chain_top_event(event_chain);
        assert_tag_debug_untracked_jul_11_2011(81, event_chain);
        assert_tag_debug_untracked_jul_11_2011(82, event_chain->payload==10);

        event_chain = event_queue.requeue_chain_top_event(event_chain);
        assert_tag_debug_untracked_jul_11_2011(85, event_chain==NULL);
        assert_tag_debug_untracked_jul_11_2011(86, event_queue.peek_pending_count()==2);
    }

    {
        s_test_event * event_chain = event_queue.acquire_event_chain(_event_queue_chain_order_fifo);

        assert_tag_debug_untracked_jul_11_2011(92, event_chain);
        assert_tag_debug_untracked_jul_11_2011(93, event_chain->payload==10);

        event_chain = event_queue.release_chain_top_event(event_chain);
        assert_tag_debug_untracked_jul_11_2011(96, event_chain);
        assert_tag_debug_untracked_jul_11_2011(97, event_chain->payload==9);

        event_chain = event_queue.release_chain_top_event(event_chain);
        assert_tag_debug_untracked_jul_11_2011(100, event_chain==NULL);
        assert_tag_debug_untracked_jul_11_2011(101, event_queue.acquire_top_event()==NULL);
        assert_tag_debug_untracked_jul_11_2011(102, event_queue.peek_pending_count()==0);
    }

    {
        s_test_event * event = event_queue.allocate_event();

        assert_tag_debug_untracked_jul_11_2011(110, event);
        event->payload = 12;
        event_queue.queue_event(event);
        assert_tag_debug_untracked_jul_11_2011(113, event_queue.peek_pending_count()==1);

        event_queue.reset();
        assert_tag_debug_untracked_jul_11_2011(116, event_queue.acquire_top_event()==NULL);
        assert_tag_debug_untracked_jul_11_2011(117, event_queue.peek_pending_count()==0);
    }

    event_queue.dispose();
}

/* ---------- private code */
