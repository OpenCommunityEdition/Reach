#ifndef __ONLINE_FILE_TRANSFER_TRACKER_H__
#define __ONLINE_FILE_TRANSFER_TRACKER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

class c_online_file_transfer;

class c_online_file_transfer_tracker
{
public:
    bool enqueue_insert(c_online_file_transfer const & transfer);
};

/* ---------- prototypes */

extern void online_file_transfer_tracker_initialize(void);
extern void online_file_transfer_tracker_dispose(void);
extern void online_file_transfer_tracker_update(void);
extern void online_file_transfer_tracker_start(void);
extern void online_file_transfer_tracker_stop(void);
extern c_online_file_transfer_tracker * online_file_transfer_tracker_get(void);
extern unsigned int online_file_transfer_tracker_get_token(void);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_TRANSFER_TRACKER_H__

