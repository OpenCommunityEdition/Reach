#pragma once
#ifndef __ONLINE_FILE_TRANSFER_MANAGER_H__
#define __ONLINE_FILE_TRANSFER_MANAGER_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

enum e_map_memory_configuration;

/* ---------- prototypes */

class c_online_file_transfer;

extern c_online_file_transfer const* online_file_transfer_manager_get_transfer(void);
extern void online_file_transfer_manager_memory_initialize(e_map_memory_configuration configuration);
extern void online_file_transfer_manager_memory_dispose(void);
extern void online_file_transfer_manager_update(void);
extern bool online_file_transfer_manager_start(void);
extern bool online_file_transfer_manager_stop(void);
extern void online_file_transfer_manager_set_upstream_quota(long bytes_per_second);
extern bool online_file_transfer_manager_processing_system_transfers(void);
extern void online_file_transfer_manager_set_test_upstream_quota_override(long bytes_per_second);
extern void online_file_transfer_manager_delete_transfer(c_online_file_transfer const * transfer);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_TRANSFER_MANAGER_H__

