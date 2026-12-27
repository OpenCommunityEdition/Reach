/* ---------- headers */

#include "blamlib\retail_minidump_info_provider.h"
#include "blamlib\minidump_helper.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_retail_minidump_info_provider::c_retail_minidump_info_provider(void)
{
    memset(&m_committed_region_query, sizeof(m_committed_region_query), 0);
    memset(&m_module_section_query, sizeof(m_module_section_query), 0);
}

bool c_retail_minidump_info_provider::minidump_begin(_EXCEPTION_POINTERS * exception_pointers)
{
    return true;
}

void c_retail_minidump_info_provider::minidump_end(void)
{
}

void c_retail_minidump_info_provider::suspend_non_calling_threads(void)
{
    _THREAD_LIST thread_list;
    GetProcessThreads(2, &thread_list);
    for (unsigned long index = 0; index < thread_list.count; index++)
    {
        SuspendThread(thread_list.threads[index]);
        CloseHandle(thread_list.threads[index]);
    }
}

void c_retail_minidump_info_provider::resume_non_calling_threads(void)
{
    _THREAD_LIST thread_list;
    GetProcessThreads(2, &thread_list);
    for (unsigned long index = 0; index < thread_list.count; index++)
    {
        ResumeThread(thread_list.threads[index]);
        CloseHandle(thread_list.threads[index]);
    }
}

void c_retail_minidump_info_provider::begin_thread_dump(void)
{
}

void c_retail_minidump_info_provider::end_thread_dump(void)
{
}

void c_retail_minidump_info_provider::get_thread_id_array(unsigned long * thread_ids, unsigned long max_thread_count, unsigned long * out_thread_count)
{
    _THREAD_LIST thread_list;
    GetProcessThreads(1, &thread_list);
    if (thread_list.count > max_thread_count)
    {
        thread_list.count = max_thread_count;
    }
    if (out_thread_count)
    {
        *out_thread_count = thread_list.count;
    }
    if (thread_ids)
    {
        memcpy(thread_ids, thread_list.threads, thread_list.count * sizeof(unsigned long));
    }
}

void c_retail_minidump_info_provider::get_thread_information(unsigned long thread_id, s_thread_information * out_thread_information)
{
    _THREAD_INFO thread_info;
    __int64 stack_limit = 0;
    __int64 stack_base = 0;
    __int64 stack_pointer = 0;

    if (out_thread_information)
    {
        HANDLE thread_handle = OpenThread(thread_id);
        GetThreadInfo(thread_handle, &thread_info);
        out_thread_information->context.ContextFlags = CONTEXT_CONTROL | CONTEXT_FLOATING_POINT | CONTEXT_INTEGER | CONTEXT_VECTOR;
        GetThreadContext(thread_handle, &out_thread_information->context);
        out_thread_information->thread.Priority = thread_info.priority;
        out_thread_information->thread.PriorityClass = 0;
        out_thread_information->thread.SuspendCount = thread_info.suspend_count;
        out_thread_information->thread.Teb = convert_32bit_address_to_64bit_value(thread_info.teb);
        out_thread_information->thread.ThreadContext.DataSize = sizeof(CONTEXT);
        out_thread_information->thread.ThreadContext.Rva = 0;
        out_thread_information->thread.ThreadId = thread_id;

        stack_limit = convert_32bit_address_to_64bit_value(thread_info.stack_limit);
        stack_base = convert_32bit_address_to_64bit_value(thread_info.stack_base);
        stack_pointer = static_cast<long>(out_thread_information->context.Gpr1);

        if (stack_pointer >= stack_limit &&
            stack_pointer < stack_base &&
            stack_pointer - thread_info.stack_reserve_size >= stack_limit)
        {
            out_thread_information->stack_size = static_cast<long>(stack_base - (stack_pointer - thread_info.stack_reserve_size));
            out_thread_information->stack_address = static_cast<long>(stack_pointer - thread_info.stack_reserve_size);
        }
        else
        {
            out_thread_information->stack_size = static_cast<long>(stack_base - stack_limit);
            out_thread_information->stack_address = static_cast<long>(stack_limit);
        }

        out_thread_information->thread.Stack.Memory.DataSize = out_thread_information->stack_size;
        out_thread_information->thread.Stack.Memory.Rva = 0;
        out_thread_information->thread.Stack.StartOfMemoryRange = convert_32bit_address_to_64bit_value(reinterpret_cast<void const *>(out_thread_information->stack_address));
        CloseHandle(thread_handle);
    }
}

void c_retail_minidump_info_provider::get_loaded_module_count(unsigned long * out_module_count)
{
    if (out_module_count)
    {
        *out_module_count = GetModuleCount();
    }
}

void c_retail_minidump_info_provider::get_loaded_module(unsigned long module_index, _MINIDUMP_MODULE * out_module)
{
    _MODULE_INFO module_info = { 0 };
    if (out_module && GetModuleInfo(module_index, &module_info))
    {
        out_module->BaseOfImage = convert_32bit_address_to_64bit_value(module_info.base_address);
        out_module->SizeOfImage = module_info.size_of_image;
        out_module->CheckSum = module_info.check_sum;
        out_module->TimeDateStamp = module_info.time_date_stamp;
        out_module->ModuleNameRva = 0;
    }
}

void c_retail_minidump_info_provider::get_loaded_module_name(unsigned long module_index, char * out_name, unsigned long max_length)
{
    if (out_name)
    {
        bool is_dll = false;
        _MODULE_INFO module_info;
        GetModuleInfo(module_index, &module_info);
        strncpy(out_name, module_info.name, max_length);
        is_dll = (module_info.flags & 1) == 1;

        char const * exe_str;
        char const * d_exe_ext;
        char const * k_dll_suffix;
        char const * kernel_name;
        char const * xbox_xex_ext;
        char const * new_suffix;
        char * module_extension;
        module_extension = NULL;
        new_suffix = NULL;
        exe_str = ".exe";
        xbox_xex_ext = ".xex";
        kernel_name = "xboxkrnl";
        d_exe_ext = "d.exe";
        k_dll_suffix = ".dll";

        if (is_dll)
        {
            module_extension = strstr(out_name, xbox_xex_ext);
            new_suffix = k_dll_suffix;
        }
        else
        {
            module_extension = strstr(out_name, kernel_name);
            if (module_extension)
            {
                module_extension = strstr(out_name, exe_str);
                if (module_extension)
                {
                    new_suffix = d_exe_ext;
                }
            }
            else
            {
                new_suffix = NULL;
                module_extension = NULL;
                build_running_module_pe_name(out_name, max_length);
            }
        }

        if (module_extension && new_suffix)
        {
            strncpy(module_extension, new_suffix, strlen(new_suffix) + 1);
        }
    }
}

void c_retail_minidump_info_provider::update_exception_information(MINIDUMP_EXCEPTION_STREAM * out_exception_stream)
{
}

bool c_retail_minidump_info_provider::start_committed_region_query(void)
{
    m_committed_region_query.next_address = NULL;
    return true;
}

void c_retail_minidump_info_provider::end_committed_region_query(void)
{
    m_committed_region_query.next_address = NULL;
}

void c_retail_minidump_info_provider::get_committed_region_count(unsigned long * out_region_count)
{
    if (out_region_count)
    {
        *out_region_count = 0;
        _MEMORY_INFO memory_info;
        void * next_address = GetMemoryInfo(NULL, &memory_info);
        while (next_address)
        {
            if (is_valid_memory_range(reinterpret_cast<void const *>(memory_info.base_address), memory_info.region_size))
            {
                (*out_region_count)++;
            }
            next_address = GetMemoryInfo(next_address, &memory_info);
        }
    }
}

bool c_retail_minidump_info_provider::get_next_committed_region_info(unsigned long * out_base_address, unsigned long * out_size)
{
    void * next_address;
    bool result = false;
    if (out_base_address && out_size)
    {
        _MEMORY_INFO memory_info;
        next_address = GetMemoryInfo(m_committed_region_query.next_address, &memory_info);
        while (next_address && !result)
        {
            if (is_valid_memory_range(reinterpret_cast<void const *>(memory_info.base_address), memory_info.region_size))
            {
                *out_base_address = memory_info.base_address;
                *out_size = memory_info.region_size;
                result = true;
            }
            else
            {
                next_address = GetMemoryInfo(next_address, &memory_info);
            }
        }
        m_committed_region_query.next_address = next_address;
    }
    return result;
}

bool c_retail_minidump_info_provider::should_resolve_memory(void)
{
    return true;
}

bool c_retail_minidump_info_provider::resolve_memory(void const * source, unsigned long size, void * destination, unsigned long * out_bytes_read)
{
    bool success = false;
    if (source && destination && out_bytes_read && size > 0)
    {
        if (static_cast<unsigned char const *>(source) + size <= static_cast<unsigned char const *>(destination) ||
            static_cast<unsigned char const *>(destination) + size <= static_cast<unsigned char const *>(source))
        {
            if (!is_bad_read_ptr(source, size))
            {
                memcpy(destination, source, size);
                *out_bytes_read = size;
                success = true;
            }
        }
    }
    return success;
}

void c_retail_minidump_info_provider::get_loaded_module_section_count(unsigned long module_index, unsigned long * out_section_count)
{
    if (out_section_count)
    {
        *out_section_count = GetSectionCount(module_index);
    }
}

bool c_retail_minidump_info_provider::start_module_section_memory_query(unsigned long module_index)
{
    memset(&m_module_section_query, 0, sizeof(m_module_section_query));
    m_module_section_query.module_index = module_index;
    m_module_section_query.section_count = GetSectionCount(module_index);
    return true;
}

void c_retail_minidump_info_provider::end_module_section_memory_query(void)
{
    memset(&m_module_section_query, sizeof(m_module_section_query), 0);
}

bool c_retail_minidump_info_provider::get_next_module_section_memory_info(unsigned long * out_base_address, unsigned long * out_size)
{
    bool success = false;
    if (out_base_address && out_size)
    {
        if (m_module_section_query.current_section_index < m_module_section_query.section_count)
        {
            _SECTION_INFO section_info;
            if (GetSectionInfo(m_module_section_query.module_index, m_module_section_query.current_section_index, &section_info))
            {
                *out_base_address = section_info.virtual_address;
                *out_size = section_info.virtual_size;
                m_module_section_query.current_section_index++;
                success = true;
            }
        }
    }
    return success;
}

/* ---------- private code */

void build_running_module_pe_name(char * out_name, long max_length)
{
    if (out_name)
    {
        c_static_string<260> binary_filename;
        debug_get_binary_filename(&binary_filename);
        binary_filename.append(".exe");
        csstrnzcpy(out_name, binary_filename.get_string(), max_length);
    }
}

bool is_valid_memory_range(void const * base_address, unsigned long size)
{
    bool valid = false;
    if (reinterpret_cast<unsigned long>(base_address) < c_retail_minidump_info_provider::k_max_virtual_memory_address)
    {
        valid = true;
    }
    return valid;
}
