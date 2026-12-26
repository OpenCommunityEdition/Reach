#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\cseries_events.cpp"

#include "omaha\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\errors\events\event_log_folder_manager.h"
#include "omaha\tag_files\files.h"

extern bool events_build_report_file_path(char const * filename, e_report_file_location location, c_file_path * out_path);
extern void events_suppression_enable(bool enable);

s_file_reference * create_report_file_reference(s_file_reference * reference, char const * filename, bool use_reports_directory)
{
    s_file_reference * result = NULL;
    bool valid = false;
    s_static_string<256> path_string;
    c_file_path path;
    if (events_build_report_file_path(filename, static_cast<e_report_file_location>(!use_reports_directory), &path))
    {
        valid = true;
    }
    else
    {
        c_static_string<256> relative_path;
        relative_path.print("reports\\%s", filename);
        path.set_file_path(_file_location_development_relative, relative_path);
        valid = true;
    }

    if (valid)
    {
        result = file_reference_create_from_path(reference, path.get_full_path(&path_string), false);
        assert_tag_debug_untracked_jul_11_2011(44, result != NULL);
        if (result)
            file_create_parent_directories_if_not_present(result);
    }
    return result;
}

void events_disable_suppression(bool disable)
{
    events_suppression_enable(!disable);
}
