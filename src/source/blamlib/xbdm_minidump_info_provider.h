#pragma once
#ifndef __XBDM_MINIDUMP_INFO_PROVIDER_H__
#define __XBDM_MINIDUMP_INFO_PROVIDER_H__

/* ---------- headers */

#include <xtl.h>
#include <xbdm.h>
#include "blamlib\minidump_provider_common.h"

/* ---------- constants */

/* ---------- definitions */

class c_xbdm_minidump_info_provider : public c_minidump_provider_common
{
public:
    c_xbdm_minidump_info_provider(void);
    virtual ~c_xbdm_minidump_info_provider(void) {}

    virtual bool minidump_begin(struct _EXCEPTION_POINTERS * exception_pointers);
    virtual void minidump_end(void);
    virtual void suspend_non_calling_threads(void);
    virtual void resume_non_calling_threads(void);
    virtual void begin_thread_dump(void);
    virtual void end_thread_dump(void);
    virtual void get_thread_id_array(unsigned long * out_thread_ids, unsigned long max_thread_count, unsigned long * out_thread_count);
    virtual void get_thread_information(unsigned long thread_id, struct s_thread_information * out_thread_info);
    virtual void get_loaded_module_count(unsigned long * out_module_count);
    virtual void get_loaded_module(unsigned long module_index, struct _MINIDUMP_MODULE * out_module);
    virtual void get_loaded_module_name(unsigned long module_index, char * out_module_name, unsigned long name_buffer_size);
    virtual void update_exception_information(struct MINIDUMP_EXCEPTION_STREAM * out_exception_stream);
    virtual bool start_committed_region_query(void);
    virtual void end_committed_region_query(void);
    virtual void get_committed_region_count(unsigned long * out_region_count);
    virtual bool get_next_committed_region_info(unsigned long * out_base_address, unsigned long * out_size);
    virtual bool should_resolve_memory(void);
    virtual bool resolve_memory(void const * address, unsigned long size, void * out_buffer, unsigned long * out_bytes_read);
    virtual bool start_module_section_memory_query(unsigned long module_index);
    virtual void end_module_section_memory_query(void);
    virtual void get_loaded_module_section_count(unsigned long module_index, unsigned long * out_section_count);
    virtual bool get_next_module_section_memory_info(unsigned long * out_base_address, unsigned long * out_size);

private:
    static void get_loaded_module_name_internal(unsigned long module_index, char * out_module_name, unsigned long name_buffer_size);
    static bool is_module_dll(char const * module_name);

    void * m_walk_handle;
    char m_module_name[MAX_PATH];
};

/* ---------- prototypes */

bool is_valid_memory_section_size(long section_size);
void build_running_module_pe_name(char * out_module_name, long buffer_size);

/* ---------- globals */

/* ---------- public code */

#endif // __XBDM_MINIDUMP_INFO_PROVIDER_H__
