#pragma once
#ifndef __TAG_FILE_INDEX_H__
#define __TAG_FILE_INDEX_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_tag_file_index_accelerator;
struct s_tag_file_index_header;

struct s_tag_file_index_entry
{
	__int64 get_wide_block_index(void) const;

	unsigned long group_tag;
	unsigned char last_modification_date[8];
	long unknown[2];
	char name[260];
};

struct tag_file_index_iterator
{
	long current_index;
	s_tag_file_index_header const * header;
	long count;
	struct s_tag_group const * group;
	char const * filter;
	bool match_exact;
};

/* ---------- prototypes */

extern bool tag_file_index_lookup_from_short_name_identifier(s_tag_file_index_accelerator const * accelerator, unsigned long short_name_identifier, s_tag_file_index_entry * out_entry);
extern void tag_file_index_iterator_new(tag_file_index_iterator * iterator, void const * index, unsigned long group_tag, char const * filter, bool match_exact);
extern bool tag_file_index_iterator_next(tag_file_index_iterator * iterator, s_tag_file_index_entry * out_entry);

/* ---------- globals */

/* ---------- public code */

#endif // __TAG_FILE_INDEX_H__
