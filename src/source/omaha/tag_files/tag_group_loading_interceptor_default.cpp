#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_loading_interceptor_default.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_group_loading_interceptor_default.h"
#include "core\corelib\cseries\cseries_asserts.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_tag_file_backend_loader::load_into_block(s_tag_block * block, s_tag_group const * group, char const * name, c_load_tag_flag flags, e_tag_file_open_result * out_open_result, bool * out_read_only, unsigned long * out_checksum, c_tag_alternate_stream_consumer * stream_consumer)
{
    return tag_load_from_backend(block, group, name, flags, out_open_result, out_read_only, out_checksum, stream_consumer);
}

c_tag_instance_loader * c_default_tag_instance_loader_redirector::lookup_instance_loader(s_tag_group const * group, char const * name, c_load_tag_flag flags)
{
    return &m_default_loader;
}

char const * c_default_tag_instance_loader_redirector::get_name(void)
{
    return "default";
}

void c_default_tag_instance_loader_redirector::release_instance_loader(c_tag_instance_loader * instance_loader)
{
    assert_tag_debug_untracked_jul_11_2011(50, &m_default_loader==instance_loader);
}

/* ---------- private code */
