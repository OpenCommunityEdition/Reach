#pragma once
#ifndef __OBJECT_MARKING_INL__
#define __OBJECT_MARKING_INL__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\memory\static_arrays.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\objects\\object_marking.inl"

/* ---------- constants */

enum
{
    k_maximum_objects_per_map = 2048,
    k_object_markign_signature = 0xFE12ABCC,
};

/* ---------- definitions */

struct s_object_marking_data
{
    s_object_marking_data(void);

    unsigned long signature;
    c_big_flags_typed_no_init<long, k_maximum_objects_per_map> flags;
};

struct s_object_user_marking_data : public s_object_marking_data
{
    s_object_user_marking_data(void);

    s_static_array<long, k_maximum_objects_per_map> user_data;
};

/* ---------- prototypes */

extern s_object_marking_data * object_marker_begin(s_object_marking_data * object_marking_handle);
extern s_object_user_marking_data * object_marker_begin(s_object_user_marking_data * object_marking_handle);
extern void object_marker_end(s_object_marking_data * object_marking_handle);
extern bool object_mark(long object_index, s_object_marking_data * object_marking_handle);

/* ---------- public code */

inline bool object_unmarked(long object_index, s_object_marking_data * object_marking_handle)
{
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index);
#line 52
    assert_tag_debug_untracked_jul_11_2011(52, object_marking_handle->signature==k_object_markign_signature);
    return !object_marking_handle->flags.test(index);
}

inline bool object_mark_with_user_data(long object_index, long user_data, s_object_user_marking_data * object_marking_handle)
{
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index);
#line 65
    assert_tag_debug_untracked_jul_11_2011(65, object_marking_handle->signature==k_object_markign_signature);
#line 66
    assert_tag_debug_untracked_jul_11_2011(66, object_marking_handle);
    bool is_marked = object_mark(object_index, object_marking_handle);
    if (is_marked)
    {
        object_marking_handle->user_data[index] = user_data;
    }
    return is_marked;
}

inline bool object_mark_get_user_data(long object_index, long * user_data, s_object_user_marking_data * object_marking_handle)
{
    long index = DATUM_INDEX_TO_ABSOLUTE_INDEX(object_index);
    bool is_marked = object_marking_handle->flags.test(index);
#line 86
    assert_tag_debug_untracked_jul_11_2011(86, object_marking_handle->signature==k_object_markign_signature);
#line 87
    assert_tag_debug_untracked_jul_11_2011(87, object_marking_handle);
    if (is_marked)
    {
        *user_data = object_marking_handle->user_data[index];
    }
    return is_marked;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __OBJECT_MARKING_INL__
