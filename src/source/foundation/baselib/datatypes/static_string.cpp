#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\datatypes\\static_string.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

#ifndef TAG
#define TAG(a, b, c, d) (((unsigned long)(unsigned char)(a) << 24) | ((unsigned long)(unsigned char)(b) << 16) | ((unsigned long)(unsigned char)(c) << 8) | (unsigned long)(unsigned char)(d))
#endif

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

char * c_static_string_utilities::wchar_string_to_ascii_string(wchar_t const * source, char * dest, long dest_length)
{
	::wchar_string_to_ascii_string(source, dest, dest_length, NULL);
	return dest;
}

char * c_static_string_utilities::tag_to_string(unsigned long source, char * dest, long dest_length)
{
	unsigned long tag = source;
#line 37
	assert_tag_debug_untracked_jul_11_2011(37, dest_length>sizeof(tag));
	*reinterpret_cast<unsigned long *>(dest) = tag;
	dest[4] = '\0';
#line 42
	assert_tag_debug_untracked_jul_11_2011(42, source==TAG(dest[0], dest[1], dest[2], dest[3]));
	return dest;
}

unsigned long c_static_string_utilities::string_to_tag(char const * string)
{
	unsigned long value = *reinterpret_cast<unsigned long const *>(string);
	unsigned long result = value;
#line 53
	assert_tag_debug_untracked_jul_11_2011(53, result==TAG(string[0], string[1], string[2], string[3]));
	return result;
}

void wchar_string_to_ascii_string(wchar_t const * source, char * dest, long dest_length, long * out_length)
{
	wchar_t const * src = source;
	char * dst = dest;
	long characters_remaining = dest_length;
	long count = 0;

#line 72
	assert_tag_debug_untracked_jul_11_2011(72, ((void *)src) != ((void *)dst));
	while (characters_remaining > 0)
	{
		wchar_t character = *src;
		if (characters_remaining == 1)
		{
			*dst = '\0';
		}
		else if (character <= 127)
		{
			*dst = static_cast<char>(character);
		}
		else
		{
			*dst = '?';
		}
		src++;
		dst++;
		characters_remaining--;
		count++;
		if (character == L'\0')
		{
			break;
		}
	}
	if (out_length)
	{
		*out_length = count;
	}
}

/* ---------- private code */
