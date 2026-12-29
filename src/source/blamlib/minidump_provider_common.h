#pragma once
#ifndef __MINIDUMP_PROVIDER_COMMON_H__
#define __MINIDUMP_PROVIDER_COMMON_H__

/* ---------- headers */

#include <xtl.h>

/* ---------- constants */

/* ---------- definitions */

struct _MINIDUMP_HEADER;
struct _MINIDUMP_MISC_INFO;
struct _MINIDUMP_SYSTEM_INFO;
struct MINIDUMP_EXCEPTION_STREAM;

struct _MINIDUMP_LOCATION_DESCRIPTOR
{
    unsigned long DataSize;
    unsigned long Rva;
};

struct _MINIDUMP_MEMORY_DESCRIPTOR
{
    unsigned __int64 StartOfMemoryRange;
    _MINIDUMP_LOCATION_DESCRIPTOR Memory;
};

struct _MINIDUMP_THREAD
{
    unsigned long ThreadId;
    unsigned long SuspendCount;
    unsigned long PriorityClass;
    unsigned long Priority;
    unsigned __int64 Teb;
    _MINIDUMP_MEMORY_DESCRIPTOR Stack;
    _MINIDUMP_LOCATION_DESCRIPTOR ThreadContext;
};

struct _MINIDUMP_MODULE
{
    unsigned __int64 BaseOfImage;
    unsigned long SizeOfImage;
    unsigned long CheckSum;
    unsigned long TimeDateStamp;
    unsigned long ModuleNameRva;
};

struct s_thread_information
{
    _MINIDUMP_THREAD thread;
    CONTEXT context;
    long stack_address;
    long stack_size;
};

struct _MINIDUMP_HEADER
{
    unsigned long Signature;
    unsigned long Version;
    unsigned long NumberOfStreams;
    unsigned long StreamDirectoryRva;
    unsigned long CheckSum;
    union
    {
        unsigned long Reserved;
        unsigned long TimeDateStamp;
    };
    unsigned __int64 Flags;
};

struct _MINIDUMP_MISC_INFO
{
    unsigned long SizeOfInfo;
    unsigned long Flags1;
    unsigned long ProcessId;
    unsigned long ProcessCreateTime;
    unsigned long ProcessUserTime;
    unsigned long ProcessKernelTime;
};

struct _MINIDUMP_SYSTEM_INFO
{
    unsigned short ProcessorArchitecture;
    unsigned short ProcessorLevel;
    unsigned short ProcessorRevision;
    union
    {
        unsigned short Reserved0;
        struct
        {
            unsigned char NumberOfProcessors;
            unsigned char ProductType;
        };
    };
    unsigned long MajorVersion;
    unsigned long MinorVersion;
    unsigned long BuildNumber;
    unsigned long PlatformId;
    unsigned long CSDVersionRva;
    union
    {
        unsigned long Reserved1;
        struct
        {
            unsigned short SuiteMask;
            unsigned short Reserved2;
        };
    };
    union
    {
        struct
        {
            unsigned long VendorId[3];
            unsigned long VersionInformation;
            unsigned long FeatureInformation;
            unsigned long AMDExtendedCpuFeatures;
        } X86CpuInfo;
        struct
        {
            unsigned __int64 ProcessorFeatures[2];
        } OtherCpuInfo;
    } Cpu;
};

class c_minidump_provider_interface
{
public:
    virtual bool minidump_begin(struct _EXCEPTION_POINTERS * exception_pointers) = 0;
    virtual void minidump_end(void) = 0;
    virtual void suspend_non_calling_threads(void) = 0;
    virtual void resume_non_calling_threads(void) = 0;
    virtual void begin_thread_dump(void) = 0;
    virtual void end_thread_dump(void) = 0;
    virtual void get_thread_id_array(unsigned long * out_thread_ids, unsigned long max_thread_count, unsigned long * out_thread_count) = 0;
    virtual void get_thread_information(unsigned long thread_id, struct s_thread_information * out_thread_info) = 0;
    virtual void get_minidump_header(struct _MINIDUMP_HEADER * out_header, unsigned long stream_count) = 0;
    virtual void get_loaded_module_count(unsigned long * out_module_count) = 0;
    virtual void get_loaded_module(unsigned long module_index, struct _MINIDUMP_MODULE * out_module) = 0;
    virtual void get_loaded_module_name(unsigned long module_index, char * out_module_name, unsigned long name_buffer_size) = 0;
    virtual void get_misc_information(struct _MINIDUMP_MISC_INFO * out_misc_info) = 0;
    virtual void get_system_information(struct _MINIDUMP_SYSTEM_INFO * out_system_info) = 0;
    virtual void get_system_version_string(char * out_version_string, unsigned long buffer_size) = 0;
    virtual void update_exception_information(struct MINIDUMP_EXCEPTION_STREAM * out_exception_stream) = 0;
    virtual bool start_committed_region_query(void) = 0;
    virtual void end_committed_region_query(void) = 0;
    virtual void get_committed_region_count(unsigned long * out_region_count) = 0;
    virtual bool get_next_committed_region_info(unsigned long * out_base_address, unsigned long * out_size) = 0;
    virtual bool should_resolve_memory(void) = 0;
    virtual bool resolve_memory(void const * address, unsigned long size, void * out_buffer, unsigned long * out_bytes_read) = 0;
    virtual bool start_module_section_memory_query(unsigned long module_index) = 0;
    virtual void end_module_section_memory_query(void) = 0;
    virtual void get_loaded_module_section_count(unsigned long module_index, unsigned long * out_section_count) = 0;
    virtual bool get_next_module_section_memory_info(unsigned long * out_base_address, unsigned long * out_size) = 0;
    virtual ~c_minidump_provider_interface(void) {}
};

class c_minidump_provider_common : public c_minidump_provider_interface
{
public:
    c_minidump_provider_common(void);
    virtual ~c_minidump_provider_common(void) {}

    virtual void get_minidump_header(struct _MINIDUMP_HEADER * out_header, unsigned long stream_count);
    virtual void get_misc_information(struct _MINIDUMP_MISC_INFO * out_misc_info);
    virtual void get_system_information(struct _MINIDUMP_SYSTEM_INFO * out_system_info);
    virtual void get_system_version_string(char * out_version_string, unsigned long buffer_size);

protected:
    static unsigned long const k_minidump_header_version;
    static int const k_minidump_header_signature;
    static char const * const k_system_version_string;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MINIDUMP_PROVIDER_COMMON_H__
