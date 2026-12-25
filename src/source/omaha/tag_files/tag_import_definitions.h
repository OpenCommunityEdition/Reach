#pragma once
#ifndef __TAG_IMPORT_DEFINITIONS_H__
#define __TAG_IMPORT_DEFINITIONS_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\errors\events\event_listener.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\files.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_tag_import_information_stream_tag = 'info',
    k_tag_import_event_block_growth = 4096,
};

#ifndef UNSIGNED_SHORT_MAX
#define UNSIGNED_SHORT_MAX 0xFFFF
#endif
#define MAXIMUM_TAG_IMPORT_FILE_ZIPPED_DATA_SIZE_IN_BYTES 0x8000000
#define MAXIMUM_FILES_PER_TAG_IMPORT_INFO 1024

/* ---------- definitions */

struct s_tag_import_file
{
    char path[256];
    char modification_date[32];
    s_file_last_modification_date last_modification_date;
    unsigned long checksum;
    long size;
    s_tag_data zipped_data;
    long parent_file_index;
};

struct s_tag_import_event
{
    c_enum<e_event_level, long, _event_verbose, k_event_level_count> level;
    s_tag_data event_text;
};

struct s_tag_import_information
{
    long build_number;
    char version[256];
    char import_date[32];
    char culprit[32];
    long build_number_sequence_identifier;
    long importer_version;
    long source_content_checksums[2];
    char import_time[32];
    long import_start_milliseconds;
    s_tag_block files;
    s_tag_block events;
};

class c_tag_import_event_logger :
    public c_event_listener
{
public:
    c_tag_import_event_logger(long tag_index, char const * category_name, e_event_level minimum_level);
    ~c_tag_import_event_logger(void);

    virtual void handle_event(e_event_level level, char const * event_text);

private:
    long m_tag_index;
    long m_event_count;
    e_event_level m_minimum_level;
};

/* ---------- prototypes */

extern bool tag_import_check_previous_version(s_tag_block const * import_info_block);
extern bool tag_import_begin(s_tag_block * import_info_block);
extern bool tag_import_add_file(s_tag_block * import_info_block, s_file_reference * file);
extern void tag_import_end(s_tag_block * import_info_block, long * out_checksum);
extern long tag_import_build_checksum(s_tag_import_information const * import_info_block);
extern bool tag_import_extract_to_file(s_tag_block const * import_info_block, long file_index, s_file_reference * file);
extern s_tag_block * tag_try_and_get_import_information(long tag_index);
extern s_tag_block * tag_get_or_create_import_information(long tag_index);
extern void tag_clear_import_information(long tag_index);

/* ---------- globals */

extern struct s_tag_block_definition tag_import_file_block;
extern struct s_tag_stream_definition tag_import_information_stream_definition;

/* ---------- public code */

#endif // __TAG_IMPORT_DEFINITIONS_H__
