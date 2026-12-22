#ifndef __TAG_RESOURCE_CACHE_PAGING_H__
#define __TAG_RESOURCE_CACHE_PAGING_H__
#pragma once

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"

/* ---------- constants */

enum e_tag_resource_page_reservation
{
    _tag_resource_page_reservation_none = 0,
    _tag_resource_page_reservation_deferred,
    _tag_resource_page_reservation_pending,
    _tag_resource_page_reservation_required,
    k_number_of_tag_resource_page_reservations
};

/* ---------- definitions */

struct s_tag_resource_location_handle_struct;
class c_tag_resource_page_table_io_listener;

class c_tag_resource_page_table_control_interface
{
public:
    void set_page_reservation(s_tag_resource_location_handle_struct * page_handle, e_tag_resource_page_reservation reservation);
    bool page_reservation_is_at_least(s_tag_resource_location_handle_struct * page_handle, e_tag_resource_page_reservation reservation);
    bool page_reservation_is_at_most(s_tag_resource_location_handle_struct * page_handle, e_tag_resource_page_reservation reservation);
    void pin_page(s_tag_resource_location_handle_struct * page_handle);
    void unpin_page(s_tag_resource_location_handle_struct * page_handle);
    bool verify_page_is_pinned(s_tag_resource_location_handle_struct * page_handle);
    void demand_page(s_tag_resource_location_handle_struct * page_handle, unsigned long priority, c_tag_resource_page_table_io_listener * io_listener);
    void touch_page(s_tag_resource_location_handle_struct * page_handle);
    bool can_demand_more_pages(void);
    bool valid_page_not_loaded(s_tag_resource_location_handle_struct * page_handle);
    bool page_is_loading(s_tag_resource_location_handle_struct * page_handle);
    bool page_loaded(s_tag_resource_location_handle_struct * page_handle);
    c_basic_buffer<void> get_page_buffer_slow(s_tag_resource_location_handle_struct * page_handle);
    long get_page_snapshot(s_tag_resource_location_handle_struct * page_handle);
    unsigned long get_page_size(s_tag_resource_location_handle_struct * page_handle);
    bool page_needs_byteswapping(s_tag_resource_location_handle_struct * page_handle);
    void set_page_needs_byteswapping(s_tag_resource_location_handle_struct * page_handle, bool needs_byteswapping);
    void advance_cache_frame(void);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_RESOURCE_CACHE_PAGING_H__
