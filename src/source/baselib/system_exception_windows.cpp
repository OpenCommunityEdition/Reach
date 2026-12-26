/* ---------- headers */

#include "baselib\system_exception_windows.h"
#include "omaha\cseries\cseries.h"

/* ---------- prototypes */

unsigned long int_min(int a, unsigned long b);

/* ---------- public code */

void system_build_exception_information(s_exception_pointers * exception_pointers, s_exception_information * exception_information)
{
    if (exception_information)
    {
        EXCEPTION_POINTERS * pointers = reinterpret_cast<EXCEPTION_POINTERS *>(exception_pointers);
        s_windows_exception_information * information = reinterpret_cast<s_windows_exception_information *>(exception_information);
        csmemset(information, 0, sizeof(*information));

        if (exception_pointers)
        {
            information->thread_id = GetCurrentThreadId();
            information->context = *pointers->ContextRecord;
            information->exception_code = pointers->ExceptionRecord->ExceptionCode;
            information->exception_flags = pointers->ExceptionRecord->ExceptionFlags;
            information->exception_address = pointers->ExceptionRecord->ExceptionAddress;
            if (pointers->ExceptionRecord->ExceptionInformation)
            {
                unsigned long parameter_count = int_min(4, pointers->ExceptionRecord->NumberParameters);
                information->parameter_count = parameter_count;
                csmemcpy(information->parameters, pointers->ExceptionRecord->ExceptionInformation,
                    parameter_count * sizeof(information->parameters[0]));
            }
        }
    }
}

unsigned long int_min(int a, unsigned long b)
{
    return int_min<unsigned long>(a, b);
}
