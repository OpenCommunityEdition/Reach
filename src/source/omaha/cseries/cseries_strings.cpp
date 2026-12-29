/* ---------- headers */

#include <string.h>

#include "omaha\memory\wrapped_arrays.h"
#include "omaha\cseries\cseries_strings.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\cseries\\cseries_strings.cpp"

char const * find_string_end(char const * string, char const * delimiters)
{
	assert_tag_debug_untracked_jul_11_2011(14, string);
	assert_tag_debug_untracked_jul_11_2011(15, delimiters);
	size_t end_offset = strcspn(string, delimiters);
	char const * result = string + end_offset;
	return result;
}

char const * find_string_end_not_in_delimiter(char const * string, char const * delimiters)
{
	assert_tag_debug_untracked_jul_11_2011(27, string);
	assert_tag_debug_untracked_jul_11_2011(28, delimiters);
	size_t end_offset = strspn(string, delimiters);
	char const * result = string + end_offset;
	return result;
}

void string_terminate_at_first_delimiter(char * string, char const * delimiters)
{
	size_t index = strcspn(string, delimiters);
	string[index] = '\0';
}

bool string_is_not_empty(char const * string)
{
	return string != NULL && *string != '\0';
}

long string_list_find(char const * string, long count, char const * const * const list)
{
	long result = NONE;
	for (long index = 0; index < count; index++)
	{
		if (ascii_stricmp(string, list[index]) == 0)
		{
			result = index;
			break;
		}
	}
	return result;
}

long string_list_find_explicit(c_wrapped_array<char const> const & string, c_wrapped_array<char const *> const & string_list)
{
	long result = NONE;
	for (long index = 0; index < string_list.count(); index++)
	{
		char const * candidate = string_list[index];
		long length = strlen(candidate);
		if (length == string.count() && ascii_strnicmp(string.get_elements(), candidate, string.count()) == 0)
		{
			result = index;
			break;
		}
	}
	return result;
}

void string_replace_character(char * string, char find, char replace)
{
	char * current = string;
	while ((current = strchr(current, find)) != NULL)
	{
		*current = replace;
		current++;
	}
}

void string_copy_until_delimiter(c_wrapped_array<char> out_dest, char const * source, char const * delimiters)
{
	csstrnzcpy(out_dest.begin(), source, out_dest.count());
	string_terminate_at_first_delimiter(out_dest.begin(), delimiters);
}

void string_copy_bounded(c_wrapped_array<char> out_dest_string, c_wrapped_array<char const> const source_string)
{
	assert_tag_debug_untracked_jul_11_2011(124, out_dest_string.count()>0);
	long count = (out_dest_string.count() - 1 > source_string.count()) ? source_string.count() : (out_dest_string.count() - 1);
	_memccpy(out_dest_string.begin(), source_string.begin(), '\0', count);
	out_dest_string[count] = '\0';
}

void parse_flags_string(char const * flags_string, c_wrapped_array<char const *> const & flag_names, c_wrapped_flags out_flags)
{
	char const * current = flags_string;
	while (string_is_not_empty(current))
	{
		char const * end = find_string_end(current, "|");
		c_wrapped_array<char const> token(current, end);
		long flag_index = string_list_find_explicit(token, flag_names);
		if (flag_index != NONE)
		{
			out_flags.set(flag_index, true);
		}
		current = (end != NULL && string_is_not_empty(end)) ? (end + 1) : end;
	}
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

/* ---------- private code */
