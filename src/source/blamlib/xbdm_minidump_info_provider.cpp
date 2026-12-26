/* ---------- headers */

#include "blamlib\xbdm_minidump_info_provider.h"
#include "blamlib\minidump_helper.h"
#include "baselib\system_executable_windows.h"
#include "core\corelib\cseries\cseries_string.h"
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_xbdm_minidump_info_provider::c_xbdm_minidump_info_provider(void) :
    c_minidump_provider_common()
{
    memset(&m_walk_handle, sizeof(m_walk_handle) + sizeof(m_module_name), 0);
}

bool c_xbdm_minidump_info_provider::minidump_begin(struct _EXCEPTION_POINTERS * exception_pointers)
{
    return true;
}

void c_xbdm_minidump_info_provider::minidump_end(void)
{
}

void c_xbdm_minidump_info_provider::suspend_non_calling_threads(void)
{
    DWORD thread_ids[32] = { 0 };
    DWORD thread_count = 32;
    DWORD current_thread_id = GetCurrentThreadId();
    DmGetThreadList(thread_ids, &thread_count);
    for (DWORD index = 0; index < thread_count; index++)
    {
        if (thread_ids[index] != current_thread_id)
        {
            DmSuspendThread(thread_ids[index]);
        }
    }
}

void c_xbdm_minidump_info_provider::resume_non_calling_threads(void)
{
    DWORD thread_ids[32] = { 0 };
    DWORD thread_count = 32;
    DWORD current_thread_id = GetCurrentThreadId();
    DmGetThreadList(thread_ids, &thread_count);
    for (DWORD index = 0; index < thread_count; index++)
    {
        if (thread_ids[index] != current_thread_id)
        {
            DmResumeThread(thread_ids[index]);
        }
    }
}

void c_xbdm_minidump_info_provider::begin_thread_dump(void)
{
}

void c_xbdm_minidump_info_provider::end_thread_dump(void)
{
}

void c_xbdm_minidump_info_provider::get_thread_id_array(unsigned long * out_thread_ids, unsigned long max_thread_count, unsigned long * out_thread_count)
{
    DWORD thread_count = max_thread_count;
    if (out_thread_ids != NULL)
    {
        DmGetThreadList(out_thread_ids, &thread_count);
        if (out_thread_count != NULL)
        {
            *out_thread_count = thread_count;
        }
    }
}

void c_xbdm_minidump_info_provider::get_thread_information(unsigned long thread_id, struct s_thread_information * out_thread_info)
{
    __int64 stack_limit = 0;
    __int64 stack_base = 0;
    __int64 stack_pointer = 0;
    if (out_thread_info != NULL)
    {
        DM_THREADINFOEX dm_thread_info;
        dm_thread_info.Size = sizeof(dm_thread_info);
        DmGetThreadInfoEx(thread_id, &dm_thread_info);

        out_thread_info->context.ContextFlags = CONTEXT_FULL;
        DmGetThreadContext(thread_id, &out_thread_info->context);

        out_thread_info->thread.Priority = dm_thread_info.Priority;
        out_thread_info->thread.PriorityClass = 0;
        out_thread_info->thread.SuspendCount = dm_thread_info.SuspendCount;
        out_thread_info->thread.Teb = convert_32bit_address_to_64bit_value(dm_thread_info.TlsBase);
        out_thread_info->thread.ThreadContext.DataSize = sizeof(out_thread_info->context);
        out_thread_info->thread.ThreadContext.Rva = 0;
        out_thread_info->thread.ThreadId = thread_id;

        stack_limit = convert_32bit_address_to_64bit_value(dm_thread_info.StackLimit);
        stack_base = convert_32bit_address_to_64bit_value(dm_thread_info.StackBase);
        stack_pointer = static_cast<long>(static_cast<unsigned long>(out_thread_info->context.Gpr1));
        if (stack_pointer >= stack_limit &&
            stack_pointer < stack_base &&
            (stack_pointer - dm_thread_info.StackSlackSpace) >= stack_limit)
        {
            out_thread_info->stack_size = static_cast<long>(stack_base - (stack_pointer - dm_thread_info.StackSlackSpace));
            out_thread_info->stack_address = static_cast<long>(stack_pointer - dm_thread_info.StackSlackSpace);
        }
        else
        {
            out_thread_info->stack_size = static_cast<long>(stack_base - stack_limit);
            out_thread_info->stack_address = static_cast<long>(stack_limit);
        }

        out_thread_info->thread.Stack.Memory.DataSize = out_thread_info->stack_size;
        out_thread_info->thread.Stack.Memory.Rva = 0;
        out_thread_info->thread.Stack.StartOfMemoryRange = convert_32bit_address_to_64bit_value(reinterpret_cast<void const *>(out_thread_info->stack_address));
    }
}

void c_xbdm_minidump_info_provider::get_loaded_module_count(unsigned long * out_module_count)
{
    HRESULT result = E_FAIL;
    PDM_WALK_MODULES walk = NULL;
    DMN_MODLOAD_EX load_info = { 0 };
    *out_module_count = 0;
    if (out_module_count != NULL)
    {
        load_info.SizeOfStruct = sizeof(load_info);
        result = DmWalkLoadedModulesEx(&walk, &load_info);
        while (result == XBDM_NOERR)
        {
            (*out_module_count)++;
            result = DmWalkLoadedModulesEx(&walk, &load_info);
        }
        DmCloseLoadedModules(walk);
    }
}

void c_xbdm_minidump_info_provider::get_loaded_module(unsigned long module_index, struct _MINIDUMP_MODULE * out_module)
{
    HRESULT result = E_FAIL;
    PDM_WALK_MODULES walk = NULL;
    DMN_MODLOAD_EX load_info = { 0 };
    unsigned long index = 0;
    if (out_module != NULL)
    {
        load_info.SizeOfStruct = sizeof(load_info);
        result = DmWalkLoadedModulesEx(&walk, &load_info);
        while (result == XBDM_NOERR)
        {
            if (module_index == index)
            {
                out_module->BaseOfImage = convert_32bit_address_to_64bit_value(load_info.BaseAddress);
                out_module->SizeOfImage = load_info.OriginalSize;
                out_module->CheckSum = load_info.CheckSum;
                out_module->TimeDateStamp = load_info.TimeStamp;
                out_module->ModuleNameRva = 0;
                break;
            }
            index++;
            result = DmWalkLoadedModulesEx(&walk, &load_info);
        }
        DmCloseLoadedModules(walk);
    }
}

void c_xbdm_minidump_info_provider::get_loaded_module_name(unsigned long module_index, char * out_module_name, unsigned long name_buffer_size)
{
    if (out_module_name != NULL)
    {
        bool is_dll = false;
        get_loaded_module_name_internal(module_index, out_module_name, name_buffer_size);
        is_dll = is_module_dll(out_module_name);

        char * found_extension = NULL;
        char const * replacement_extension = NULL;
        char const * exe_str = ".exe";
        char const * xex_extension = ".xex";
        char const * xboxkrnl_string = "xboxkrnl";
        char const * d_exe_ext = "d.exe";
        char const * dll_extension = ".dll";

        if (is_dll)
        {
            found_extension = strstr(out_module_name, xex_extension);
            replacement_extension = dll_extension;
        }
        else
        {
            found_extension = strstr(out_module_name, xboxkrnl_string);
            if (found_extension != NULL)
            {
                found_extension = strstr(out_module_name, exe_str);
                if (found_extension != NULL)
                {
                    replacement_extension = d_exe_ext;
                }
            }
            else
            {
                replacement_extension = NULL;
                found_extension = NULL;
                build_running_module_pe_name(out_module_name, name_buffer_size);
            }
        }

        if (found_extension != NULL && replacement_extension != NULL)
        {
            strncpy(found_extension, replacement_extension, strlen(replacement_extension) + 1);
        }
    }
}

void c_xbdm_minidump_info_provider::update_exception_information(struct MINIDUMP_EXCEPTION_STREAM * out_exception_stream)
{
}

bool c_xbdm_minidump_info_provider::start_committed_region_query(void)
{
    m_walk_handle = NULL;
    return true;
}

void c_xbdm_minidump_info_provider::end_committed_region_query(void)
{
    if (m_walk_handle != NULL)
    {
        DmCloseCommittedMemory(reinterpret_cast<PDM_WALK_MEMORY>(m_walk_handle));
    }
    m_walk_handle = NULL;
}

void c_xbdm_minidump_info_provider::get_committed_region_count(unsigned long * out_region_count)
{
    DM_MEMORY_REGION region;
    PDM_WALK_MEMORY walk_handle = NULL;
    if (out_region_count != NULL)
    {
        *out_region_count = 0;
        memset(&region, 0, sizeof(region));
        DWORD result = DmWalkCommittedMemory(&walk_handle, &region);
        while (result == XBDM_NOERR)
        {
            if (reinterpret_cast<unsigned long>(region.BaseAddress) < 0x7FFFFFFFUL)
            {
                (*out_region_count)++;
            }
            result = DmWalkCommittedMemory(&walk_handle, &region);
        }
        DmCloseCommittedMemory(walk_handle);
    }
}

bool c_xbdm_minidump_info_provider::get_next_committed_region_info(unsigned long * out_base_address, unsigned long * out_size)
{
    bool success = false;
    DWORD result = S_OK;
    PDM_WALK_MEMORY walk_handle = reinterpret_cast<PDM_WALK_MEMORY>(m_walk_handle);
    DM_MEMORY_REGION memory_region;
    if (out_base_address != NULL && out_size != NULL)
    {
        memset(&memory_region, 0, sizeof(memory_region));
        result = DmWalkCommittedMemory(&walk_handle, &memory_region);
        while (result == XBDM_NOERR && !success)
        {
            if (reinterpret_cast<unsigned long>(memory_region.BaseAddress) < 0x7FFFFFFFUL)
            {
                *out_base_address = reinterpret_cast<unsigned long>(memory_region.BaseAddress);
                *out_size = memory_region.Size;
                success = true;
            }
            else
            {
                result = DmWalkCommittedMemory(&walk_handle, &memory_region);
            }
        }
    }
    m_walk_handle = walk_handle;
    return success;
}

bool c_xbdm_minidump_info_provider::should_resolve_memory(void)
{
    return true;
}

bool c_xbdm_minidump_info_provider::resolve_memory(void const * address, unsigned long size, void * out_buffer, unsigned long * out_bytes_read)
{
    bool success = false;
    if (address != NULL && out_buffer != NULL && out_bytes_read != NULL && size > 0)
    {
        if (DmGetMemory(address, size, out_buffer, out_bytes_read) == XBDM_NOERR)
        {
            success = (*out_bytes_read > 0);
        }
    }
    return success;
}

bool c_xbdm_minidump_info_provider::start_module_section_memory_query(unsigned long module_index)
{
    m_walk_handle = NULL;
    get_loaded_module_name_internal(module_index, m_module_name, sizeof(m_module_name));
    return true;
}

void c_xbdm_minidump_info_provider::end_module_section_memory_query(void)
{
    if (m_walk_handle != NULL)
    {
        DmCloseModuleSections(reinterpret_cast<PDM_WALK_MODSECT>(m_walk_handle));
    }
    m_walk_handle = NULL;
}

void c_xbdm_minidump_info_provider::get_loaded_module_section_count(unsigned long module_index, unsigned long * out_section_count)
{
    HRESULT status = S_OK;
    PDM_WALK_MODSECT section_walk = NULL;
    char filename[MAX_PATH];
    DMN_SECTIONLOAD section_load;
    if (out_section_count != NULL)
    {
        memset(filename, 0, sizeof(filename));
        memset(&section_load, 0, sizeof(section_load));
        *out_section_count = 0;
        get_loaded_module_name_internal(module_index, filename, sizeof(filename));
        status = DmWalkModuleSections(&section_walk, filename, &section_load);
        while (status == XBDM_NOERR)
        {
            if (is_valid_memory_section_size(section_load.Size))
            {
                (*out_section_count)++;
            }
            status = DmWalkModuleSections(&section_walk, filename, &section_load);
        }
        DmCloseModuleSections(section_walk);
    }
}

bool c_xbdm_minidump_info_provider::get_next_module_section_memory_info(unsigned long * out_base_address, unsigned long * out_size)
{
    bool success = false;
    PDM_WALK_MODSECT walk_handle = reinterpret_cast<PDM_WALK_MODSECT>(m_walk_handle);
    DMN_SECTIONLOAD section_load;
    HRESULT result;
    if (out_base_address != NULL && out_size != NULL)
    {
        result = DmWalkModuleSections(&walk_handle, m_module_name, &section_load);
        while (result == XBDM_NOERR && !success)
        {
            if (is_valid_memory_section_size(section_load.Size))
            {
                *out_base_address = reinterpret_cast<unsigned long>(section_load.BaseAddress);
                *out_size = section_load.Size;
                success = true;
            }
            else
            {
                result = DmWalkModuleSections(&walk_handle, m_module_name, &section_load);
            }
        }
    }
    m_walk_handle = walk_handle;
    return success;
}

void c_xbdm_minidump_info_provider::get_loaded_module_name_internal(unsigned long module_index, char * out_module_name, unsigned long name_buffer_size)
{
    if (out_module_name != NULL)
    {
        HRESULT result = E_FAIL;
        PDM_WALK_MODULES walk = NULL;
        DMN_MODLOAD_EX load_info = { 0 };
        unsigned long index = 0;
        load_info.SizeOfStruct = sizeof(load_info);
        result = DmWalkLoadedModulesEx(&walk, &load_info);
        while (result == XBDM_NOERR)
        {
            if (module_index == index)
            {
                strncpy(out_module_name, load_info.Name, name_buffer_size);
                break;
            }
            index++;
            result = DmWalkLoadedModulesEx(&walk, &load_info);
        }
        DmCloseLoadedModules(walk);
    }
}

bool c_xbdm_minidump_info_provider::is_module_dll(char const * module_name)
{
    bool is_dll = false;
    if (module_name != NULL)
    {
        HRESULT result = E_FAIL;
        PDM_WALK_MODULES walk = NULL;
        DMN_MODLOAD_EX load_info = { 0 };
        load_info.SizeOfStruct = sizeof(load_info);
        result = DmWalkLoadedModulesEx(&walk, &load_info);
        while (result == XBDM_NOERR)
        {
            if (strcmp(load_info.Name, module_name) == 0)
            {
                is_dll = (load_info.Flags & DMN_MODFLAG_DLL) == DMN_MODFLAG_DLL;
                break;
            }
            result = DmWalkLoadedModulesEx(&walk, &load_info);
        }
        DmCloseLoadedModules(walk);
    }
    return is_dll;
}

bool is_valid_memory_section_size(long section_size)
{
    return section_size > 0 && section_size < 0x20000000;
}

void build_running_module_pe_name(char * out_module_name, long buffer_size)
{
    if (out_module_name != NULL)
    {
        c_static_string<260> binary_filename;
        debug_get_binary_filename(&binary_filename);
        binary_filename.append(".exe");
        csstrnzcpy(out_module_name, binary_filename.get_string(), buffer_size);
    }
}

/* ---------- private code */
