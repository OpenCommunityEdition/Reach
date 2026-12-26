/* ---------- headers */

#include "blamlib\HaloAutoTest.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\input\input_xinput.h"

/* ---------- constants */

enum e_halo_auto_test_mode
{
    _hat_disabled = 0,
    _hat_raw_write = 3,
    _hat_raw_read = 4,
    _hat_raw_loop_read = 5,
};

/* ---------- globals */

static HANDLE g_hat_state_file;
static e_halo_auto_test_mode g_hat_mode;

/* ---------- public code */

void HATInit(void)
{
    HATReadMain();

    if (g_hat_mode == _hat_raw_write)
    {
        c_debug_output_path path;
        g_hat_state_file = CreateFileA(path.get_path("state.data"), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    }
    else if (g_hat_mode == _hat_raw_read || g_hat_mode == _hat_raw_loop_read)
    {
        c_debug_output_path path;
        g_hat_state_file = CreateFileA(path.get_path("state.data"), GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    }
}

void HATCleanup(void)
{
    if (g_hat_state_file)
        CloseHandle(g_hat_state_file);
}

void HATReadMain(void)
{
    c_debug_output_path path;
    if (GetFileAttributesA(path.get_path("write.xts")) != (DWORD)-1)
        g_hat_mode = _hat_raw_write;
    else if (GetFileAttributesA(path.get_path("read.xts")) != (DWORD)-1)
        g_hat_mode = _hat_raw_read;
    else if (GetFileAttributesA(path.get_path("loop.xts")) != (DWORD)-1)
        g_hat_mode = _hat_raw_loop_read;
}

void HATRun(gamepad_state * state)
{
    switch (g_hat_mode)
    {
    case _hat_raw_write:
        HATRawWrite(state);
        break;
    case _hat_raw_read:
        HATRawRead(state);
        break;
    case _hat_raw_loop_read:
        HATRawLoopRead(state);
        break;
    }
}

void HATRawRead(gamepad_state * state)
{
    DWORD bytes_read = 0;
    ReadFile(g_hat_state_file, state, sizeof(*state), &bytes_read, NULL);
}

void HATRawLoopRead(gamepad_state * state)
{
    DWORD bytes_read = 0;
    ReadFile(g_hat_state_file, state, sizeof(*state), &bytes_read, NULL);
    if (bytes_read == 0)
    {
        SetFilePointer(g_hat_state_file, 0, NULL, FILE_BEGIN);
        ReadFile(g_hat_state_file, state, sizeof(*state), &bytes_read, NULL);
    }
}

void HATRawWrite(gamepad_state const * state)
{
    DWORD bytes_written = 0;
    WriteFile(g_hat_state_file, state, sizeof(*state), &bytes_written, NULL);
}
