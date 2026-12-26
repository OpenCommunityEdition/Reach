#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\bink\\bink_definitions.cpp"

/* ---------- headers */

#include "omaha\bink\bink_definitions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

extern long const bink_bs_codes[] = { _begin_bs_array, 1, _4byte, _end_bs_array };

#line 7
static byte_swap_definition bink_bs_definition = { "bink", sizeof(long), bink_bs_codes, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, __LINE__, 'bysw', false };

static s_tag_struct_legacy_vtable bink_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition bink_struct_definition_manual_fixup;

s_tag_group_legacy_vtable legacy_bink_vtable;
s_tag_group_stream_definition legacy_bink_stream_definition;
s_tag_group_sync_definition legacy_bink_xsync_declaration;

c_tag_struct_vtable<c_null_tag_vtable> bink_resource_struct_vtable;
c_tag_resource_vtable<c_null_tag_vtable> bink_resource_resource_vtable;

static c_legacy_tag_struct_vtable_shim bink_struct_definition_vtable_shim(&bink_struct_definition_legacy_vtable, &bink_struct_definition_manual_fixup);
c_legacy_tag_group_vtable_shim legacy_bink_vtable_shim(&legacy_bink_vtable, &legacy_bink_stream_definition, &legacy_bink_xsync_declaration);

/* ---------- public code */

void byte_swap_bink_resource_data(void * definition, void * data, long size, bool to_disk)
{
    if (!to_disk && size > 0)
    {
        long count = (size - 1) / 4 + 1;
        byte_swap_data(&bink_bs_definition, data, count);
    }
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_block_definition bink_block; // "?bink_block@@3Us_tag_block_definition@@A"
// struct s_tag_struct_definition bink_resource_struct; // "?bink_resource_struct@@3Us_tag_struct_definition@@A"
// struct s_tag_resource_definition bink_resource; // "?bink_resource@@3Us_tag_resource_definition@@A"
// struct s_tag_group bink_group; // "?bink_group@@3Us_tag_group@@A"
