#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\toolbox\\misc_helpers.cpp"

/* ---------- headers */

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

#include "omaha\toolbox\misc_helpers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

char const *path_remove_all_parent_directories(char const *original_path)
{
	assert_tag_debug_untracked_jul_11_2011(250, original_path);

	char const *result = strrchr(original_path, '\\');
	if (result)
	{
		result++;
	}
	else
	{
		result = original_path;
	}

	return result;
}

char const *path_add_parent_directory(char const *original_path, char const *stripped_path)
{
	char const *path_end = original_path + strlen(original_path);
	assert_tag_debug_untracked_jul_11_2011(272, IN_RANGE_INCLUSIVE(stripped_path, original_path, path_end));

	char const *path_start = MAX(stripped_path - 1, original_path);
	while (path_start > original_path && path_start[-1] != '\\')
	{
		path_start--;
	}

	return path_start;
}

char const *path_get_name_with_parent_directories(char const *path, long parent_directory_count)
{
	char const *result = path_remove_all_parent_directories(path);
	while (parent_directory_count-- > 0)
	{
		result = path_add_parent_directory(path, result);
	}

	return result;
}

/* ---------- private code */
