#ifndef __ASYNC_HELPERS_H__
#define __ASYNC_HELPERS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\cseries\async_spasm.h"

/* ---------- constants */

/* ---------- definitions */

template<typename t_result>
struct s_async_result_traits
{
    static e_async_completion get_completion(t_result result);
};

template<>
struct s_async_result_traits<e_async_completion>
{
    static e_async_completion get_completion(e_async_completion result)
    {
        return result;
    }
};

template<>
struct s_async_result_traits<bool>
{
    static e_async_completion get_completion(bool const & result)
    {
        return _async_completion_retry;
    }
};

class c_async_task_base
{
public:
    c_async_task_base(void);
    ~c_async_task_base(void);

    bool is_valid(void) const;
    bool is_busy(void) const;
    bool is_complete(void) const;
    void yield_until_done(void);
    void reset(void);
    void set_priority(long priority);

    s_async_task_id m_task_id;
    c_async_completion_flag m_completion_flag;
};

template<typename t_result>
class c_async_task : public c_async_task_base
{
public:
    void set_result(t_result const & result)
    {
        m_result = result;
    }

    t_result const & get_result(void) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(118, is_complete());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        return m_result;
    }

    t_result m_result;
};

template<>
class c_async_task<void> : public c_async_task_base
{
};

template<typename t_class>
struct s_async_indirect_function0
{
    s_async_indirect_function0(t_class * in_function) :
        function(in_function)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(370, function);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    e_async_completion operator()(void)
    {
        return (*function)();
    }

    t_class * function;
};

template<typename t_class, typename t_arg0>
struct s_async_indirect_function1
{
    s_async_indirect_function1(t_class * in_function) :
        function(in_function)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(551, function);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    typename t_class::t_async_result operator()(t_arg0 arg0)
    {
        return (*function)(arg0);
    }

    t_class * function;
};

template<typename t_result, typename t_func, typename t_arg0>
class c_async_function1
{
public:
    c_async_function1(t_func function, t_arg0 arg0) :
        m_function(function),
        m_arg0(arg0)
    {
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return m_function(m_arg0);
    }

    t_func m_function;
    t_arg0 m_arg0;
};

template<typename t_class, typename t_arg0, typename t_arg1>
struct s_async_indirect_function2
{
    s_async_indirect_function2(t_class * in_function) :
        function(in_function)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(755, function);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    enum e_async_pending_bool operator()(t_arg0 arg0, t_arg1 arg1)
    {
        return (*function)(arg0, arg1);
    }

    t_class * function;
};

template<typename t_result, typename t_func>
class c_async_function0
{
public:
    c_async_function0(t_func function) :
        m_function(function)
    {
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return m_function();
    }

    t_func m_function;
};

template<typename t_result, typename t_func, typename t_arg0, typename t_arg1>
class c_async_function2
{
public:
    c_async_function2(t_func function, t_arg0 arg0, t_arg1 arg1) :
        m_function(function),
        m_arg0(arg0),
        m_arg1(arg1)
    {
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return m_function(m_arg0, m_arg1);
    }

    t_func m_function;
    t_arg0 m_arg0;
    t_arg1 m_arg1;
};

template<typename t_result, typename t_member_function, typename t_object, typename t_arg0, typename t_arg1>
class c_async_member_function2
{
public:
    c_async_member_function2(t_member_function member_function, t_object * object, t_arg0 arg0, t_arg1 arg1) :
        m_member_function(member_function),
        m_object(object),
        m_arg0(arg0),
        m_arg1(arg1)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(681, m_member_function);
        assert_tag_debug_untracked_jul_11_2011(682, m_object);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return (m_object->*m_member_function)(m_arg0, m_arg1);
    }

    t_member_function m_member_function;
    t_object * m_object;
    t_arg0 m_arg0;
    t_arg1 m_arg1;
};

template<typename t_class, typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3>
struct s_async_indirect_function4
{
    s_async_indirect_function4(t_class * in_function) :
        function(in_function)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(1217, function);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    enum e_async_pending_bool operator()(t_arg0 arg0, t_arg1 arg1, t_arg2 arg2, t_arg3 arg3)
    {
        return (*function)(arg0, arg1, arg2, arg3);
    }

    t_class * function;
};

template<typename t_result, typename t_func, typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3>
class c_async_function4
{
public:
    c_async_function4(t_func function, t_arg0 arg0, t_arg1 arg1, t_arg2 arg2, t_arg3 arg3) :
        m_function(function),
        m_arg0(arg0),
        m_arg1(arg1),
        m_arg2(arg2),
        m_arg3(arg3)
    {
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return m_function(m_arg0, m_arg1, m_arg2, m_arg3);
    }

    t_func m_function;
    t_arg0 m_arg0;
    t_arg1 m_arg1;
    t_arg2 m_arg2;
    t_arg3 m_arg3;
};

template<typename t_result, typename t_func>
struct s_async_callback_context
{
    s_async_callback_context(c_async_task<t_result> * task, t_func const & function) :
        m_task(task),
        m_function(function)
    {
    }

    static e_async_completion callback(void * context_ptr)
    {
        s_async_callback_context<t_result, t_func> * context = static_cast<s_async_callback_context<t_result, t_func> *>(context_ptr);
        typename t_func::t_function_result value = context->m_function();
        e_async_completion completion = s_async_result_traits<typename t_func::t_function_result>::get_completion(value);
        context->m_task->set_result(static_cast<t_result>(value));
        return completion;
    }

    c_async_task<t_result> * m_task;
    t_func m_function;
};

template<typename t_func>
struct s_async_callback_context<void, t_func>
{
    s_async_callback_context(c_async_task<void> * task, t_func const & function) :
        m_function(function)
    {
    }

    static e_async_completion callback(void * context_ptr)
    {
        s_async_callback_context<void, t_func> * context = static_cast<s_async_callback_context<void, t_func> *>(context_ptr);
        context->m_function();
        return _async_completion_retry;
    }

    t_func m_function;
};

struct s_async_task_functions
{
    template<typename t_result, typename t_func>
    static bool submit(t_func const & function, long priority, long category, c_async_task<t_result> * out_task)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(248, out_task);
        assert_tag_debug_untracked_jul_11_2011(249, !out_task->is_valid() || out_task->is_complete());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_async_callback_context<t_result, t_func> callback_context(out_task, function);
        s_async_task_id async_task_id = async_task_add(priority, &callback_context, category, s_async_callback_context<t_result, t_func>::callback, &out_task->m_completion_flag);
        out_task->m_task_id = async_task_id;
        return async_task_id_is_valid(async_task_id);
    }
};

/* ---------- prototypes */

template<typename t_class, typename t_arg0>
c_async_function1<typename t_class::t_async_result, s_async_indirect_function1<t_class, t_arg0>, t_arg0> async_function_make(
    t_class * object,
    t_arg0 arg0)
{
    return c_async_function1<typename t_class::t_async_result, s_async_indirect_function1<t_class, t_arg0>, t_arg0>(
        s_async_indirect_function1<t_class, t_arg0>(object),
        arg0);
}

template<typename t_class>
c_async_function0<e_async_completion, s_async_indirect_function0<t_class> > async_function_make(t_class * object)
{
    return c_async_function0<e_async_completion, s_async_indirect_function0<t_class> >(s_async_indirect_function0<t_class>(object));
}

template<typename t_result>
c_async_function0<t_result, t_result (*)(void)> async_function_make(t_result (*function)(void))
{
    return c_async_function0<t_result, t_result (*)(void)>(function);
}

template<typename t_class, typename t_arg0, typename t_arg1>
c_async_function2<enum e_async_pending_bool, s_async_indirect_function2<t_class, t_arg0, t_arg1>, t_arg0, t_arg1> async_function_make(
    t_class * object,
    t_arg0 arg0,
    t_arg1 arg1)
{
    return c_async_function2<enum e_async_pending_bool, s_async_indirect_function2<t_class, t_arg0, t_arg1>, t_arg0, t_arg1>(
        s_async_indirect_function2<t_class, t_arg0, t_arg1>(object),
        arg0,
        arg1);
}

template<typename t_result, typename t_object, typename t_param0, typename t_param1, typename t_arg0, typename t_arg1>
c_async_member_function2<t_result, t_result (t_object::*)(t_param0, t_param1), t_object, t_arg0, t_arg1> async_function_make(
    t_result (t_object::*member_function)(t_param0, t_param1),
    t_object * object,
    t_arg0 arg0,
    t_arg1 arg1)
{
    return c_async_member_function2<t_result, t_result (t_object::*)(t_param0, t_param1), t_object, t_arg0, t_arg1>(
        member_function,
        object,
        arg0,
        arg1);
}

template<typename t_result, typename t_arg0, typename t_function_arg0>
c_async_function1<t_result, t_result (*)(t_function_arg0), t_arg0> async_function_make(
    t_result (*function)(t_function_arg0),
    t_arg0 arg0)
{
    return c_async_function1<t_result, t_result (*)(t_function_arg0), t_arg0>(function, arg0);
}

template<typename t_result, typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3, typename t_function_arg0, typename t_function_arg1, typename t_function_arg2, typename t_function_arg3>
c_async_function4<t_result, t_result (*)(t_function_arg0, t_function_arg1, t_function_arg2, t_function_arg3), t_arg0, t_arg1, t_arg2, t_arg3> async_function_make(
    t_result (*function)(t_function_arg0, t_function_arg1, t_function_arg2, t_function_arg3),
    t_arg0 arg0,
    t_arg1 arg1,
    t_arg2 arg2,
    t_arg3 arg3)
{
    return c_async_function4<t_result, t_result (*)(t_function_arg0, t_function_arg1, t_function_arg2, t_function_arg3), t_arg0, t_arg1, t_arg2, t_arg3>(
        function,
        arg0,
        arg1,
        arg2,
        arg3);
}

template<typename t_class, typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3>
c_async_function4<enum e_async_pending_bool, s_async_indirect_function4<t_class, t_arg0, t_arg1, t_arg2, t_arg3>, t_arg0, t_arg1, t_arg2, t_arg3> async_function_make(
    t_class * object,
    t_arg0 arg0,
    t_arg1 arg1,
    t_arg2 arg2,
    t_arg3 arg3)
{
    return c_async_function4<enum e_async_pending_bool, s_async_indirect_function4<t_class, t_arg0, t_arg1, t_arg2, t_arg3>, t_arg0, t_arg1, t_arg2, t_arg3>(
        s_async_indirect_function4<t_class, t_arg0, t_arg1, t_arg2, t_arg3>(object),
        arg0,
        arg1,
        arg2,
        arg3);
}

template<typename t_result, typename t_func>
bool async_function_submit(
    t_func const & function,
    long priority,
    long category,
    c_async_task<t_result> * out_task)
{
    return s_async_task_functions::submit(function, priority, category, out_task);
}

/* ---------- globals */

/* ---------- public code */

inline c_async_task_base::c_async_task_base(void) :
    m_task_id(k_invalid_async_task_id)
{
}

inline c_async_task_base::~c_async_task_base(void)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
    assert_tag_debug_untracked_jul_11_2011(75, !is_valid() || is_complete());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
}

inline bool c_async_task_base::is_valid(void) const
{
    return async_task_id_is_valid(m_task_id);
}

inline bool c_async_task_base::is_busy(void) const
{
    return is_valid() && !m_completion_flag.is_done();
}

inline bool c_async_task_base::is_complete(void) const
{
    return is_valid() && m_completion_flag.is_done();
}

inline void c_async_task_base::yield_until_done(void)
{
    if (is_valid())
    {
        async_yield_until_done_internal(&m_completion_flag, true, false);
    }
}

inline void c_async_task_base::reset(void)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
    assert_tag_debug_untracked_jul_11_2011(85, !is_valid() || is_complete());
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    m_task_id = k_invalid_async_task_id;
    m_completion_flag.set(false);
}


template<typename t_result, typename t_func, typename t_arg0, typename t_arg1, typename t_arg2>
class c_async_function3
{
public:
    c_async_function3(t_func function, t_arg0 arg0, t_arg1 arg1, t_arg2 arg2) :
        m_function(function),
        m_arg0(arg0),
        m_arg1(arg1),
        m_arg2(arg2)
    {
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return m_function(m_arg0, m_arg1, m_arg2);
    }

    t_func m_function;
    t_arg0 m_arg0;
    t_arg1 m_arg1;
    t_arg2 m_arg2;
};

template<typename t_result, typename t_member_function, typename t_object, typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3>
class c_async_member_function4
{
public:
    c_async_member_function4(t_member_function member_function, t_object * object, t_arg0 arg0, t_arg1 arg1, t_arg2 arg2, t_arg3 arg3) :
        m_member_function(member_function),
        m_object(object),
        m_arg0(arg0),
        m_arg1(arg1),
        m_arg2(arg2),
        m_arg3(arg3)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(1133, m_member_function);
        assert_tag_debug_untracked_jul_11_2011(1134, m_object);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return (m_object->*m_member_function)(m_arg0, m_arg1, m_arg2, m_arg3);
    }

    t_member_function m_member_function;
    t_object * m_object;
    t_arg0 m_arg0;
    t_arg1 m_arg1;
    t_arg2 m_arg2;
    t_arg3 m_arg3;
};

template<typename t_result, typename t_func_arg0, typename t_func_arg1, typename t_func_arg2, typename t_arg0, typename t_arg1, typename t_arg2>
c_async_function3<t_result, t_result (*)(t_func_arg0, t_func_arg1, t_func_arg2), t_arg0, t_arg1, t_arg2> async_function_make(
    t_result (*function)(t_func_arg0, t_func_arg1, t_func_arg2),
    t_arg0 arg0,
    t_arg1 arg1,
    t_arg2 arg2)
{
    return c_async_function3<t_result, t_result (*)(t_func_arg0, t_func_arg1, t_func_arg2), t_arg0, t_arg1, t_arg2>(
        function, arg0, arg1, arg2);
}

template<typename t_result, typename t_object, typename t_param0, typename t_param1, typename t_param2, typename t_param3, typename t_arg0, typename t_arg1, typename t_arg2, typename t_arg3>
c_async_member_function4<t_result, t_result (t_object::*)(t_param0, t_param1, t_param2, t_param3), t_object, t_arg0, t_arg1, t_arg2, t_arg3> async_function_make(
    t_result (t_object::*member_function)(t_param0, t_param1, t_param2, t_param3),
    t_object * object,
    t_arg0 arg0,
    t_arg1 arg1,
    t_arg2 arg2,
    t_arg3 arg3)
{
    return c_async_member_function4<t_result, t_result (t_object::*)(t_param0, t_param1, t_param2, t_param3), t_object, t_arg0, t_arg1, t_arg2, t_arg3>(
        member_function, object, arg0, arg1, arg2, arg3);
}


template<typename t_result, typename t_member_function, typename t_object, typename t_arg0, typename t_arg1, typename t_arg2>
class c_async_member_function3
{
public:
    c_async_member_function3(t_member_function member_function, t_object * object, t_arg0 arg0, t_arg1 arg1, t_arg2 arg2) :
        m_member_function(member_function),
        m_object(object),
        m_arg0(arg0),
        m_arg1(arg1),
        m_arg2(arg2)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(898, m_member_function);
        assert_tag_debug_untracked_jul_11_2011(899, m_object);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return (m_object->*m_member_function)(m_arg0, m_arg1, m_arg2);
    }

    t_member_function m_member_function;
    t_object * m_object;
    t_arg0 m_arg0;
    t_arg1 m_arg1;
    t_arg2 m_arg2;
};

template<typename t_result, typename t_object, typename t_param0, typename t_param1, typename t_param2, typename t_arg0, typename t_arg1, typename t_arg2>
c_async_member_function3<t_result, t_result (t_object::*)(t_param0, t_param1, t_param2), t_object, t_arg0, t_arg1, t_arg2> async_function_make(
    t_result (t_object::*member_function)(t_param0, t_param1, t_param2),
    t_object * object,
    t_arg0 arg0,
    t_arg1 arg1,
    t_arg2 arg2)
{
    return c_async_member_function3<t_result, t_result (t_object::*)(t_param0, t_param1, t_param2), t_object, t_arg0, t_arg1, t_arg2>(
        member_function,
        object,
        arg0,
        arg1,
        arg2);
}

template<typename t_class, typename t_arg0, typename t_arg1, typename t_arg2>
struct s_async_indirect_function3
{
    s_async_indirect_function3(t_class * in_function) :
        function(in_function)
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"
        assert_tag_debug_untracked_jul_11_2011(977, function);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    }

    enum e_async_pending_bool operator()(t_arg0 arg0, t_arg1 arg1, t_arg2 arg2)
    {
        return (*function)(arg0, arg1, arg2);
    }

    t_class * function;
};

template<typename t_class, typename t_arg0, typename t_arg1, typename t_arg2>
c_async_function3<enum e_async_pending_bool, s_async_indirect_function3<t_class, t_arg0, t_arg1, t_arg2>, t_arg0, t_arg1, t_arg2> async_function_make(
    t_class * object,
    t_arg0 arg0,
    t_arg1 arg1,
    t_arg2 arg2)
{
    return c_async_function3<enum e_async_pending_bool, s_async_indirect_function3<t_class, t_arg0, t_arg1, t_arg2>, t_arg0, t_arg1, t_arg2>(
        s_async_indirect_function3<t_class, t_arg0, t_arg1, t_arg2>(object),
        arg0,
        arg1,
        arg2);
}

inline void c_async_task_base::set_priority(long priority)
{
    async_task_change_priority(m_task_id, priority);
}

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/async/async_helpers.h"

template<typename t_result, typename t_member_function, typename t_object, typename t_arg0>
class c_async_member_function1
{
public:
    c_async_member_function1(t_member_function member_function, t_object * object, t_arg0 arg0) :
        m_member_function(member_function),
        m_object(object),
        m_arg0(arg0)
    {
        assert_tag_debug_untracked_jul_11_2011(482, m_member_function);
        assert_tag_debug_untracked_jul_11_2011(483, m_object);
    }

    typedef t_result t_function_result;

    t_result operator()(void)
    {
        return (m_object->*m_member_function)(m_arg0);
    }

private:
    t_member_function m_member_function;
    t_object * m_object;
    t_arg0 m_arg0;
};

template<typename t_result, typename t_object, typename t_param0, typename t_arg0>
c_async_member_function1<t_result, t_result (t_object::*)(t_param0), t_object, t_arg0> async_function_make(
    t_result (t_object::*member_function)(t_param0), t_object * object, t_arg0 arg0)
{
    return c_async_member_function1<t_result, t_result (t_object::*)(t_param0), t_object, t_arg0>(
        member_function, object, arg0);
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __ASYNC_HELPERS_H__
