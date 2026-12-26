/* ---------- headers */

#include "blamlib\tag_files_sync_source_default.h"

#include "omaha\tag_files\tag_groups_sync.h"
#include "omaha\tag_files\tag_files.h"

/* ---------- public code */

void c_default_tag_file_sync_source::idle(void)
{
    tag_files_sync_idle();
}

bool c_default_tag_file_sync_source::any_changes(void)
{
    return tag_files_sync_tags_changed();
}

void c_default_tag_file_sync_source::begin(void)
{
    tag_files_sync_reload_begin();
}

c_tag_file_difference_iterator * c_default_tag_file_sync_source::get_difference_iterator(void)
{
    return tag_files_sync_get_difference_iterator();
}

void c_default_tag_file_sync_source::dispose_difference_iterator(
    c_tag_file_difference_iterator * iterator)
{
    tag_files_sync_dispose_difference_iterator(iterator);
}

void c_default_tag_file_sync_source::end(void)
{
    tag_files_sync_reload_end();
}

char const * c_default_tag_file_sync_source::get_name(void)
{
    return "tag_files";
}
