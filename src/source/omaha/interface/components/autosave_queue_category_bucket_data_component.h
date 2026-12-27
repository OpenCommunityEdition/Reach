#ifndef __AUTOSAVE_QUEUE_CATEGORY_BUCKET_DATA_COMPONENT_H__
#define __AUTOSAVE_QUEUE_CATEGORY_BUCKET_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\autosave_queue_tasks.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/autosave_queue_category_bucket_data_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_autosave_queue_category_bucket_data_component :
    public c_cui_object_component
{
public:
    c_autosave_queue_category_bucket_data_component(void);
    c_autosave_queue_category_bucket_data_component(c_autosave_queue_category_bucket_data_component const & other);
    virtual ~c_autosave_queue_category_bucket_data_component(void);

    bool is_busy(void) const
    {
        return m_enumerate_task.is_busy();
    }

    long get_bucket_count(void) const
    {
        return k_bucket_count;
    }

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_bucket_category(long bucket_index) const
    {
#line 75
        assert_tag_debug_untracked_jul_11_2011(75, VALID_INDEX(bucket_index, get_bucket_count()));
        return g_buckets[bucket_index].category;
    }

    unsigned long get_bucket_item_count(long bucket_index) const
    {
#line 83
        assert_tag_debug_untracked_jul_11_2011(83, VALID_INDEX(bucket_index, get_bucket_count()));
        return this->*g_buckets[bucket_index].item_count;
    }

    unsigned long get_screenshot_count(void) const
    {
        return 0;
    }

    unsigned long get_film_count(void) const
    {
        return m_film_count;
    }

    unsigned long get_map_variant_count(void) const
    {
        return m_map_variant_count;
    }

    unsigned long get_game_variant_count(void) const
    {
        return m_game_variant_count;
    }

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

private:
    struct s_bucket
    {
        e_content_item_category category;
        unsigned long c_autosave_queue_category_bucket_data_component::* item_count;
    };

    static unsigned int const k_bucket_count = 3;
    static s_bucket g_buckets[k_bucket_count];

    s_autosave_queue_item m_items[c_autosave_queue_enumerate_async::k_max_item_count];
    unsigned int m_item_count;
    c_synchronized_int32 m_cancel;
    c_typed_opaque_data<c_autosave_queue_enumerate_async, 2420, 4> m_enumerate_async;
    c_async_task<e_async_completion> m_enumerate_task;
    unsigned long m_film_count;
    unsigned long m_map_variant_count;
    unsigned long m_game_variant_count;
};

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __AUTOSAVE_QUEUE_CATEGORY_BUCKET_DATA_COMPONENT_H__

