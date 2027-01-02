#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\files\\file_errors.cpp"

/* ---------- headers */

#include "foundation\baselib\files\file_errors.h"
#include "foundation\baselib\files\file_platform_errors_windows.h"
#include "foundation\baselib\files\file_synchronous_io.h"
#include "foundation\baselib\errors\events\event_globals.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

/* ---------- constants */

/* ---------- definitions */

#define TLS_DATA_GET_VALUE_REFERENCE(variable) (variable)

struct s_file_error_state
{
    long suppression_level;
};

/* ---------- prototypes */

bool file_errors_suppressed(void);

/* ---------- globals */

static __declspec(thread) s_file_error_state g_file_error_state;

/* ---------- public code */

void file_errors_suppress_push(void)
{
    TLS_DATA_GET_VALUE_REFERENCE(g_file_error_state).suppression_level++;
}

void file_errors_suppress_pop(void)
{
    assert_tag_debug_untracked_jul_11_2011(43, TLS_DATA_GET_VALUE_REFERENCE(g_file_error_state).suppression_level>0);
    TLS_DATA_GET_VALUE_REFERENCE(g_file_error_state).suppression_level--;
}

bool file_errors_suppressed(void)
{
    return TLS_DATA_GET_VALUE_REFERENCE(g_file_error_state).suppression_level > 0;
}

void file_error(char const * location, e_file_error_mode error_mode, s_file_accessor const * file)
{
    assert_tag_debug_untracked_jul_11_2011(61, location);
    assert_tag_debug_untracked_jul_11_2011(62, file_valid(file));

    s_file_platform_error platform_error;
    s_static_string<1024> error_description;
    file_platform_get_error(&platform_error);

    if (error_mode != _file_error_silent)
    {
        s_static_string<1024> parameter_description;

        parameter_description.print("'%s'", file->path.get_string());
        file_platform_format_error(&platform_error, error_description.get_buffer(), s_static_string<1024>::max_length());

        if (!file_errors_suppressed())
        {
            static volatile long x_event_category_index = -1;
            s_event_properties properties = { _event_warning, 0, x_event_category_index };
            if (event_query(&properties))
            {
                long event_id = event_process(&properties, "files: %s(%s) error %s", location, parameter_description.get_string(), error_description.get_string());
                if (properties.category_index == -1)
                {
                    event_store_category(event_id, &x_event_category_index);
                }
            }
        }
        else
        {
            events_internal_error("files: %s(%s) error %s", location, parameter_description.get_string(), error_description.get_string());
        }
    }

    file_platform_clear_last_error();
}

void file_utility_error(char const * location, e_file_error_mode error_mode, c_file_path const * path, c_file_path const * other_path)
{
    assert_tag_debug_untracked_jul_11_2011(101, location);
    assert_tag_debug_untracked_jul_11_2011(102, path);

    s_file_platform_error platform_error;
    s_static_string<1024> error_description;
    file_platform_get_error(&platform_error);

    if (error_mode != _file_error_silent)
    {
        s_static_string<256> path_string;
        path->get_full_path(&path_string);

        {
            s_static_string<1024> parameter_description;

            if (other_path != NULL)
            {
                s_static_string<256> other_path_string;
                other_path->get_full_path(&other_path_string);
                parameter_description.print("'%s', '%s'", path_string.get_string(), other_path_string.get_string());
            }
            else
            {
                parameter_description.print("'%s'", path_string.get_string());
            }

            file_platform_format_error(&platform_error, error_description.get_buffer(), s_static_string<1024>::max_length());

            if (!file_errors_suppressed())
            {
                static volatile long x_event_category_index = -1;
                s_event_properties properties = { _event_warning, 0, x_event_category_index };
                if (event_query(&properties))
                {
                    long event_id = event_process(&properties, "files: %s(%s) error %s", location, parameter_description.get_string(), error_description.get_string());
                    if (properties.category_index == -1)
                    {
                        event_store_category(event_id, &x_event_category_index);
                    }
                }
            }
            else
            {
                events_internal_error("files: %s(%s) error %s", location, parameter_description.get_string(), error_description.get_string());
            }
        }
    }

    file_platform_clear_last_error();
}
