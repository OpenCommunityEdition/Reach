#pragma once
#ifndef __SAVED_GAME_FILES_H__
#define __SAVED_GAME_FILES_H__

/* ---------- headers */

#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

/* ---------- definitions */

struct s_file_reference;

#pragma pack(push, 1)
struct s_blffile_saved_game_file
{
    s_blffile_saved_game_file(void)
    {
    }

    s_blf_chunk_start_of_file start_of_file; // 0x0
    s_blf_chunk_content_header content_header; // 0x30
}; // 0x2F0
#pragma pack(pop)

/* ---------- prototypes */

extern s_content_item_metadata const * saved_game_files_find_metadata_in_buffer(
    s_blffile_saved_game_file const * buffer,
    unsigned int buffer_size);
extern bool saved_game_files_read_metadata_from_buffer(
    s_blffile_saved_game_file const * buffer,
    unsigned int buffer_size,
    s_content_item_metadata * out_metadata);
extern bool saved_game_read_metadata_from_file_blocking(
    s_file_reference * file_reference,
    s_content_item_metadata * out_metadata);
extern bool saved_game_write_metadata_to_file_blocking(
    s_file_reference * file_reference,
    s_content_item_metadata const * metadata,
    bool update_modification_information);
extern char const * saved_game_files_get_filename_for_type(e_content_item_type content_type);
extern char const * saved_game_files_get_extension_for_type(e_content_item_type content_type, bool autosave);
extern void saved_game_files_delete_campaign_save(enum e_controller_index controller_index);

/* ---------- globals */

/* ---------- public code */

#endif // __SAVED_GAME_FILES_H__
