/* ---------- headers */

#include "blamlib\minidump_provider_common.h"
#include "core\corelib\cseries\cseries_string.h"
#include <time.h>

/* ---------- constants */

unsigned long const c_minidump_provider_common::k_minidump_header_version = 0x600EA793;
int const c_minidump_provider_common::k_minidump_header_signature = 0x504D444D;
char const * const c_minidump_provider_common::k_system_version_string = "Xenon";

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_minidump_provider_common::c_minidump_provider_common(void)
{
}

void c_minidump_provider_common::get_minidump_header(
    struct _MINIDUMP_HEADER * out_header,
    unsigned long stream_count)
{
    if (out_header != NULL)
    {
        time_t current_time;
        time(&current_time);
        out_header->Signature = k_minidump_header_signature;
        out_header->Version = k_minidump_header_version;
        out_header->NumberOfStreams = stream_count;
        out_header->StreamDirectoryRva = 32;
        out_header->CheckSum = 0;
        out_header->TimeDateStamp = static_cast<unsigned long>(current_time);
        out_header->Flags = 0;
    }
}

void c_minidump_provider_common::get_misc_information(
    struct _MINIDUMP_MISC_INFO * out_misc_info)
{
    if (out_misc_info != NULL)
    {
        out_misc_info->SizeOfInfo = 24;
        out_misc_info->Flags1 = 1;
        out_misc_info->ProcessId = 0xA5C0B46F;
        out_misc_info->ProcessCreateTime = 0;
        out_misc_info->ProcessUserTime = 0;
        out_misc_info->ProcessKernelTime = 0;
    }
}

void c_minidump_provider_common::get_system_information(
    struct _MINIDUMP_SYSTEM_INFO * out_system_info)
{
    if (out_system_info != NULL)
    {
        out_system_info->ProcessorArchitecture = 3;
        out_system_info->ProcessorLevel = 1;
        out_system_info->ProcessorRevision = 1;
        out_system_info->NumberOfProcessors = 2;
        out_system_info->ProductType = 1;
        out_system_info->MajorVersion = 5;
        out_system_info->MinorVersion = 1;
        out_system_info->BuildNumber = 2920;
        out_system_info->PlatformId = 2;
        out_system_info->SuiteMask = 0;
        out_system_info->Cpu.OtherCpuInfo.ProcessorFeatures[0] = 0;
        out_system_info->Cpu.OtherCpuInfo.ProcessorFeatures[1] = 0;
        out_system_info->CSDVersionRva = 0;
    }
}

void c_minidump_provider_common::get_system_version_string(
    char * out_version_string,
    unsigned long buffer_size)
{
    if (out_version_string != NULL)
    {
        csstrnzcpy(out_version_string, k_system_version_string, buffer_size);
    }
}
