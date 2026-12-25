#pragma once
#ifndef __ONLINE_FILES_H__
#define __ONLINE_FILES_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_map_memory_configuration;

struct s_content_item_metadata;

class c_online_file_transfer;

/* ---------- prototypes */

extern void online_files_initialize(void);
extern void online_files_dispose(void);
extern void online_files_update(void);
extern void online_files_memory_initialize(e_map_memory_configuration configuration);
extern void online_files_memory_dispose(void);
extern void online_files_start(void);
extern void online_files_stop(void);
extern void online_files_set_upstream_quota(long bytes_per_second);
extern bool online_files_processing_system_transfers(void);
extern bool online_files_create_system_upload(char const * filename, s_content_item_metadata const * metadata, unsigned __int64 share_id);
extern bool online_files_create_transfer(c_online_file_transfer const * transfer);
extern void online_files_test_upload(char const * filename);
extern void online_files_test_throttle_bandwidth(long bytes_per_second);

/* ---------- globals */

extern bool g_shared_files_enable;

/* ---------- public code */

#endif // __ONLINE_FILES_H__

