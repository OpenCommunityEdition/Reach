#pragma once
#ifndef __ASSERT_HANDLER_INSTANCE_H__
#define __ASSERT_HANDLER_INSTANCE_H__

/* ---------- headers */

#include "core\corelib\cseries\asserts\assert_handler.h"

/* ---------- constants */

/* ---------- definitions */

struct s_slim_assert_info
{
    char const * expression;
    char const * file;
    long line;
};

class c_engine_assert_interface
{
public:
    virtual bool should_handle_assert(void) = 0;
    virtual void pre_crash_report(char const * expression, char const * file, long line) = 0;
    virtual void post_report(void) = 0;
    virtual void report_string(char const * message) = 0;
    virtual void handle_crash(char const * expression, char const * file, long line) = 0;
    virtual void post_assert(char const * expression, char const * file, long line) = 0;
};

class c_assert_handler_instance : public c_assert_handler
{
public:
    c_assert_handler_instance(void);

private:
    virtual long register_tracked_assert(char const * expression, long line);
    virtual void log_tracked_assert(long assert_index);
    virtual bool debugger_present(void);
    virtual bool handle_assert(char const * expression, char const * file, long line);
    virtual void halt_execution(void);
    virtual void handle_slim_assert_constant(s_slim_assert_info const * info);
    virtual void handle_slim_assert_dynamic(s_slim_assert_info const * info, c_assert_string const & string);

    void report_assertion(char const * expression, char const * file, long line);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ASSERT_HANDLER_INSTANCE_H__

