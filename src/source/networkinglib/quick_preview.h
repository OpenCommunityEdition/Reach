#pragma once
#ifndef __QUICK_PREVIEW_H__
#define __QUICK_PREVIEW_H__

/* ---------- headers */

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\single_tag_instance_reloader.h"
#include "omaha\tag_files\tag_field_visitor.h"

/* ---------- constants */

enum e_quick_preview_status
{
    _quick_preview_status_none = 0,
    _quick_preview_status_tag_not_loaded = 2,
    _quick_preview_status_tag_not_prepared = 3,
    _quick_preview_status_invalid_group = 7,
    _quick_preview_status_invalid_data = 8,
    _quick_preview_status_data_received = 9,
    _quick_preview_status_sync_begin = 10,
    _quick_preview_status_sync_end = 11,
};

/* ---------- definitions */

struct s_file_reference;

class c_quick_preview
{
public:
    c_quick_preview(void);
    ~c_quick_preview(void);

    static void initialize(void);
    static void dispose(void);
    static e_quick_preview_status get_status(void);
    static void quick_preview_tag(char const * name, unsigned long group_tag, bool needs_byteswapping, void const * data, long data_size);
    static void quick_preview_prepare_ifp_tag(char const * name, unsigned long group_tag, bool needs_byteswapping, void const * data, long data_size);
    static void quick_preview_individual_fields(char const * name, unsigned long group_tag, long field_count, bool needs_byteswapping, void const * data, long data_size);
    static void quick_preview_tag_from_file(char const * name, unsigned long group_tag, bool needs_byteswapping, s_file_reference * out_file);
    static void quick_preview_create_file_reference(char const * name, unsigned long group_tag, bool needs_byteswapping, s_file_reference * out_file);
    static void set_status(e_quick_preview_status status);

    static void begin(void)
    {
        set_status(_quick_preview_status_sync_begin);
    }

    static void end(void)
    {
        set_status(_quick_preview_status_sync_end);
    }

private:
    static e_quick_preview_status m_status;
    static c_single_tag_instance_reloader m_tag_reloader;
};

class c_set_tag_field_visitor :
    public c_tag_field_visitor
{
public:
    c_set_tag_field_visitor(__int64 field_locator, void * field_data, long field_data_size);
    virtual void initialize_tag_scanner(c_tag_field_scanner * scanner);
    virtual bool visit_field(s_tag_field const * field, c_basic_buffer<void> & data);

private:
    __int64 m_field_locator;
    void * m_field_data;
    unsigned long m_field_data_size;
};

/* ---------- prototypes */

/* ---------- globals */

extern bool g_use_in_place_field_preview;

/* ---------- public code */

#endif // __QUICK_PREVIEW_H__

