#pragma once
#ifndef __RETAIL_MINIDUMP_INFO_PROVIDER_H__
#define __RETAIL_MINIDUMP_INFO_PROVIDER_H__

/* ---------- headers */

#include "blamlib\minidump_provider_common.h"

/* ---------- constants */

enum
{
    k_max_retail_minidump_threads = 63,
    k_max_retail_minidump_module_path = 260,
};

/* ---------- definitions */

struct _THREAD_LIST
{
    unsigned long count;
    HANDLE threads[k_max_retail_minidump_threads];
};

struct _THREAD_INFO
{
    unsigned long suspend_count;
    unsigned long priority;
    void * teb;
    unsigned long thread_id;
    void * stack_base;
    void * stack_limit;
    unsigned long create_time_low;
    unsigned long create_time_high;
    unsigned long stack_reserve_size;
    unsigned char thread_state;
    unsigned long processor_number;
};

struct _MODULE_INFO
{
    void * base_address;
    unsigned long size_of_image;
    unsigned long time_date_stamp;
    unsigned long check_sum;
    unsigned long flags;
    char name[k_max_retail_minidump_module_path];
};

struct _SECTION_INFO
{
    unsigned long virtual_address;
    unsigned long virtual_size;
    unsigned long name_part0;
    unsigned long name_part1;
    char reserved[256];
};

struct _MEMORY_INFO
{
    unsigned long base_address;
    unsigned long region_size;
    unsigned long protect;
};

struct s_committed_region_query_state
{
    void * next_address;
};

struct s_module_section_query_state
{
    unsigned long module_index;
    unsigned long current_section_index;
    unsigned long section_count;
};

class c_retail_minidump_info_provider : public c_minidump_provider_common
{
public:
    static unsigned long const k_max_virtual_memory_address = 0x7FFFFFFF;

    c_retail_minidump_info_provider(void);
    virtual ~c_retail_minidump_info_provider(void) {}

    virtual bool minidump_begin(_EXCEPTION_POINTERS * exception_pointers);
    virtual void minidump_end(void);
    virtual void suspend_non_calling_threads(void);
    virtual void resume_non_calling_threads(void);
    virtual void begin_thread_dump(void);
    virtual void end_thread_dump(void);
    virtual void get_thread_id_array(unsigned long * thread_ids, unsigned long max_thread_count, unsigned long * out_thread_count);
    virtual void get_thread_information(unsigned long thread_id, s_thread_information * out_thread_information);
    virtual void get_loaded_module_count(unsigned long * out_module_count);
    virtual void get_loaded_module(unsigned long module_index, _MINIDUMP_MODULE * out_module);
    virtual void get_loaded_module_name(unsigned long module_index, char * out_name, unsigned long max_length);
    virtual void update_exception_information(MINIDUMP_EXCEPTION_STREAM * out_exception_stream);
    virtual bool start_committed_region_query(void);
    virtual void end_committed_region_query(void);
    virtual void get_committed_region_count(unsigned long * out_region_count);
    virtual bool get_next_committed_region_info(unsigned long * out_base_address, unsigned long * out_size);
    virtual bool should_resolve_memory(void);
    virtual bool resolve_memory(void const * source, unsigned long size, void * destination, unsigned long * out_bytes_read);
    virtual bool start_module_section_memory_query(unsigned long module_index);
    virtual void end_module_section_memory_query(void);
    virtual void get_loaded_module_section_count(unsigned long module_index, unsigned long * out_section_count);
    virtual bool get_next_module_section_memory_info(unsigned long * out_base_address, unsigned long * out_size);

private:
    s_committed_region_query_state m_committed_region_query;
    s_module_section_query_state m_module_section_query;
};

/* ---------- prototypes */

extern void GetProcessThreads(unsigned long flags, _THREAD_LIST * out_threads);
extern HANDLE OpenThread(unsigned long thread_id);
extern void GetThreadInfo(HANDLE thread_handle, _THREAD_INFO * out_info);
extern void GetThreadContext(HANDLE thread_handle, _CONTEXT * out_context);
extern unsigned long GetModuleCount(void);
extern int GetModuleInfo(unsigned long module_index, _MODULE_INFO * out_info);
extern unsigned long GetSectionCount(unsigned long module_index);
extern int GetSectionInfo(unsigned long module_index, unsigned long section_index, _SECTION_INFO * out_info);
extern void * GetMemoryInfo(void * address, _MEMORY_INFO * out_info);

void build_running_module_pe_name(char * out_name, long max_length);
bool is_valid_memory_range(void const * base_address, unsigned long size);

/* ---------- globals */

/* ---------- public code */

#endif // __RETAIL_MINIDUMP_INFO_PROVIDER_H__

