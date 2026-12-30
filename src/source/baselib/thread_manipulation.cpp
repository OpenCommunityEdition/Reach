#include "baselib\thread_manipulation.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\multithreading\threads\thread_manipulation_windows.h"

/* ---------- constants */

enum
{
    k_maximum_thread_name_length = 128
};

/* ---------- globals */

static __declspec(thread) unsigned long g_current_thread_user_index;
static __declspec(thread) char g_current_thread_name[k_maximum_thread_name_length];
static __declspec(thread) bool g_current_thread_name_set;

/* ---------- public code */

void thread_set_current_thread_user_index(unsigned long user_index)
{
    g_current_thread_user_index = user_index;
}

unsigned long thread_get_current_thread_user_index(void)
{
    return g_current_thread_user_index;
}

void thread_set_current_thread_name(char const * name)
{
    csstrnzcpy(g_current_thread_name, name, sizeof(g_current_thread_name));
    g_current_thread_name_set = true;
    thread_set_current_thread_name_for_platform(name);
}

char const * thread_get_current_thread_name(void)
{
    char const * result = NULL;
    if (g_current_thread_name_set)
    {
        result = g_current_thread_name;
    }
    return result;
}
