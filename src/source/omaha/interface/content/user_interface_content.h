#ifndef __USER_INTERFACE_CONTENT_H__
#define __USER_INTERFACE_CONTENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\interface\cui\cui_vector.h"

/* ---------- constants */

/* ---------- definitions */

struct s_content_enumeration_result;

class c_ui_content_cache
{
public:
    typedef c_cui_vector<s_content_enumeration_result, c_cui_dynamic_allocator<s_content_enumeration_result> > t_enumeration_results;
    c_ui_content_cache(void);
    ~c_ui_content_cache(void);

    bool is_busy(void) const;
    bool is_ready(void) const;
    bool is_invalid(void) const;
    bool is_inadequate(void) const;
    bool is_owner_valid(void) const;
    bool is_owner(e_controller_index controller_index) const;
    e_controller_index get_controller_index(void) const;
    long get_reference_count(void) const;
    void set_controller_index(e_controller_index controller_index);
    void acquire(void);
    void release(void);
    void resize(unsigned int capacity);
    void invalidate(void);
    bool add(s_content_enumeration_result const & enumeration_result);
    void remove(s_content_enumeration_result const & enumeration_result);
    void set_busy(void);
    void set_ready(void);
    c_cui_vector<s_content_enumeration_result, c_cui_dynamic_allocator<s_content_enumeration_result> > const & get_enumeration_results(void) const;

private:
    union
    {
        unsigned char m_cache_storage[64];
        struct
        {
            long m_reference_count;
            long m_state;
        };
    };
};

class c_ui_content_cache_ptr
{
public:
    typedef c_ui_content_cache * c_ui_content_cache_ptr::* t_safe_bool;

    c_ui_content_cache_ptr(void);
    c_ui_content_cache_ptr(c_ui_content_cache * cache);
    ~c_ui_content_cache_ptr(void);

    void reset(void);
    void swap(c_ui_content_cache_ptr & other);
    operator t_safe_bool(void) const;
    c_ui_content_cache * operator->(void) const;

private:
    c_ui_content_cache * m_cache;
};

class c_ui_content_change_listener
{
public:
    c_ui_content_change_listener(void);
    c_ui_content_change_listener(c_ui_content_change_listener const & other);
    virtual ~c_ui_content_change_listener(void);
    virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    virtual void handle_metadata_change(e_controller_index controller_index, s_content_item_platform_handle const & platform_handle, s_content_item_metadata const & metadata);

    c_ui_content_change_listener * get_next(void) const;

private:
    c_ui_content_change_listener * m_prev;
    c_ui_content_change_listener * m_next;
};

template<typename t_task>
class c_ui_content_task_pointer;

class c_ui_content_task_detail
{
    template<typename t_task>
    friend class c_ui_content_task_pointer;

public:
    bool in_progress(void) const;
    bool is_complete(void) const;
    void block_until_complete(void) const;
    c_ui_content_task_detail * get_next(void) const;

protected:
    c_ui_content_task_detail(c_content_task * content_task);
    long get_reference_count(void) const;
    c_content_task * get_content_task(void) const;

private:
    static void acquire(c_ui_content_task_detail * detail);
    static void release(c_ui_content_task_detail * detail);

    c_content_task * m_content_task;
    long m_reference_count;
    c_ui_content_task_detail * m_prev;
    c_ui_content_task_detail * m_next;
};

template<typename t_task>
class c_ui_content_task :
    public c_ui_content_task_detail
{
    friend class c_ui_content_task_functions;
    friend class c_ui_content_task_pointer<t_task>;

private:
    c_ui_content_task(t_task * content_task) :
        c_ui_content_task_detail(content_task)
    {
    }

    t_task * get_content_task(void) const
    {
        return static_cast<t_task *>(c_ui_content_task_detail::get_content_task());
    }
};

template<typename t_task>
class c_ui_content_task_pointer
{
    friend class c_ui_content_task_functions;

public:
    typedef bool (c_ui_content_task_pointer::* t_safe_bool)(void) const;

    c_ui_content_task_pointer(void) :
        m_task(0)
    {
    }

    c_ui_content_task_pointer(c_ui_content_task_pointer const & other) :
        m_task(other.m_task)
    {
        acquire();
    }

    ~c_ui_content_task_pointer(void)
    {
        release();
    }

    c_ui_content_task_pointer & operator=(c_ui_content_task_pointer const & other)
    {
        c_ui_content_task_pointer(other).swap(*this);
        return *this;
    }

    void swap(c_ui_content_task_pointer & other)
    {
        c_ui_content_task<t_task> * temp = other.m_task;
        other.m_task = m_task;
        m_task = temp;
    }

    void reset(void)
    {
        c_ui_content_task_pointer().swap(*this);
    }

    operator t_safe_bool(void) const
    {
        return m_task != 0 ? &c_ui_content_task_pointer::unique : 0;
    }

    t_task * operator->(void) const
    {
        return get();
    }

    bool unique(void) const
    {
        return m_task != 0 && m_task->get_reference_count() == 1;
    }

    t_task * get(void) const
    {
        assert_decomp(m_task, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 150);
        return m_task->get_content_task();
    }

private:
    c_ui_content_task_pointer(c_ui_content_task<t_task> * task) :
        m_task(task)
    {
        acquire();
    }

    void acquire(void)
    {
        if (m_task != 0)
        {
            c_ui_content_task_detail::acquire(m_task);
        }
    }

    void release(void)
    {
        if (m_task != 0)
        {
            c_ui_content_task_detail::release(m_task);
        }
    }

    c_ui_content_task<t_task> * m_task;
};

class c_ui_content_task_functions
{
public:
    template<typename t_task>
    static c_ui_content_task_pointer<t_task> make(void)
    {
        c_ui_content_task<t_task> * task = 0;
        t_task * content_task = 0;
        if (allocate(&task, &content_task))
        {
            new (task) c_ui_content_task<t_task>(content_task);
            new (content_task) t_task();
        }
        return c_ui_content_task_pointer<t_task>(task);
    }

    template<typename t_task, typename t_arg0>
    static c_ui_content_task_pointer<t_task> make(t_arg0 arg0)
    {
        c_ui_content_task<t_task> * task = 0;
        t_task * content_task = 0;
        if (allocate(&task, &content_task))
        {
            new (task) c_ui_content_task<t_task>(content_task);
            new (content_task) t_task(arg0);
        }
        return c_ui_content_task_pointer<t_task>(task);
    }

    template<typename t_task, typename t_arg0, typename t_arg1>
    static c_ui_content_task_pointer<t_task> make(t_arg0 arg0, t_arg1 arg1)
    {
        c_ui_content_task<t_task> * task = 0;
        t_task * content_task = 0;
        if (allocate(&task, &content_task))
        {
            new (task) c_ui_content_task<t_task>(content_task);
            new (content_task) t_task(arg0, arg1);
        }
        return c_ui_content_task_pointer<t_task>(task);
    }

    template<typename t_task>
    static bool submit(e_controller_index controller_index, c_ui_content_task_pointer<t_task> const & task)
    {
        assert_decomp(VALID_CONTROLLER(controller_index), "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 359);
        return content_submit_task(controller_index, task.get());
    }

private:
    template<typename t_task>
    static bool allocate(c_ui_content_task<t_task> ** out_task, t_task ** out_content_task)
    {
        assert_decomp(out_task, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 254);
        assert_decomp(out_content_task, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 255);
        void * memory = user_interface_malloc_tracked(
            sizeof(c_ui_content_task<t_task>) + sizeof(t_task),
            "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h",
            258);
        if (memory != 0)
        {
            *out_task = static_cast<c_ui_content_task<t_task> *>(memory);
            *out_content_task = reinterpret_cast<t_task *>(static_cast<unsigned char *>(memory) + sizeof(c_ui_content_task<t_task>));
        }
        return memory != 0;
    }
};

/* ---------- prototypes */

template<typename t_task>
c_ui_content_task_pointer<t_task> ui_content_task_make(void)
{
    return c_ui_content_task_functions::make<t_task>();
}

template<typename t_task, typename t_arg0>
c_ui_content_task_pointer<t_task> ui_content_task_make(t_arg0 const & arg0)
{
    return c_ui_content_task_functions::make<t_task>(arg0);
}

template<typename t_task, typename t_arg0, typename t_arg1>
c_ui_content_task_pointer<t_task> ui_content_task_make(t_arg0 arg0, t_arg1 arg1)
{
    return c_ui_content_task_functions::make<t_task>(arg0, arg1);
}

template<typename t_task>
bool ui_content_task_submit(e_controller_index controller_index, c_ui_content_task_pointer<t_task> const & task)
{
    return c_ui_content_task_functions::submit(controller_index, task);
}

extern c_ui_content_cache * user_interface_content_acquire_cache(void);
extern void user_interface_content_broadcast_deletion_change(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
extern void user_interface_content_broadcast_metadata_change(e_controller_index controller_index, s_content_item_platform_handle const & platform_handle, s_content_item_metadata const & metadata);

/* ---------- globals */

/* ---------- public code */

inline bool c_ui_content_cache::is_invalid(void) const
{
    return m_state == 0;
}

inline bool c_ui_content_cache::is_inadequate(void) const
{
    return m_state == 3;
}

inline void c_ui_content_cache::acquire(void)
{
    assert_decomp(m_reference_count >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 447);
    m_reference_count++;
}

inline c_ui_content_cache_ptr::c_ui_content_cache_ptr(c_ui_content_cache * cache) :
    m_cache(cache)
{
    if (m_cache != 0)
    {
        m_cache->acquire();
    }
}

inline c_ui_content_task_detail::c_ui_content_task_detail(c_content_task * content_task) :
    m_content_task(content_task),
    m_reference_count(0),
    m_prev(0),
    m_next(0)
{
    assert_decomp(m_content_task, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 75);
}

inline void c_ui_content_task_detail::acquire(c_ui_content_task_detail * detail)
{
    assert_decomp(detail->m_reference_count >= 0, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/content/user_interface_content.h", 95);
    detail->m_reference_count++;
}

#endif // __USER_INTERFACE_CONTENT_H__
