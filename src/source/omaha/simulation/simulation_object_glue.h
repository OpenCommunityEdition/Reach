#ifndef __SIMULATION_OBJECT_GLUE_H__
#define __SIMULATION_OBJECT_GLUE_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_data_array.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_object_glue.h"

/* ---------- constants */

/* ---------- definitions */

class c_bitstream;
struct s_data_array;

struct s_simulation_object_glue
{
    unsigned char m_pad_00[0x8];
    long object_index;
};

struct s_simulation_queue_object_glue_clear_data
{
    c_big_flags_typed_no_init<long, 2048> clear_flags;
};

/* ---------- prototypes */

extern void simulation_object_glue_clear_by_flags(s_simulation_queue_object_glue_clear_data const * clear_data);
extern long simulation_object_glue_create(void);
extern long simulation_object_glue_create_at_index(long simulation_object_glue_index);
extern void simulation_object_glue_delete(long simulation_object_glue_index);
extern __declspec(thread) s_data_array * simulation_object_glue_data;

inline long simulation_object_glue_get_object_index(long simulation_object_glue_index)
{
    long object_index;
    {
        s_simulation_object_glue * glue = NULL;
        object_index = NONE;
        assert_tag_debug_untracked_jul_11_2011(106, simulation_object_glue_index != NONE);
        glue = static_cast<s_simulation_object_glue *>(datum_try_and_get(simulation_object_glue_data, simulation_object_glue_index));
        if (glue != NULL)
        {
            object_index = glue->object_index;
        }
    }
    return object_index;
}
extern long simulation_object_glue_get_simulation_entity_index(long simulation_object_glue_index);
extern void simulation_object_glue_set_object_index(long simulation_object_glue_index, bool is_object, long object_index);
extern void simulation_object_glue_set_simulation_entity_index(long simulation_object_glue_index, long entity_index);
extern void simulation_object_glue_index_decode(c_bitstream * bitstream, long * simulation_object_glue_index);
extern void simulation_object_glue_index_encode(c_bitstream * bitstream, long simulation_object_glue_index);
extern bool simulation_object_glue_index_valid(long simulation_object_glue_index);

/* ---------- globals */

extern __declspec(thread) s_data_array * simulation_object_glue_data;

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __SIMULATION_OBJECT_GLUE_H__
