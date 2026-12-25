#ifndef __ONLINE_FILE_TRANSFER_H__
#define __ONLINE_FILE_TRANSFER_H__
#pragma once

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_transfer_id
{
    unsigned __int64 file_id;
    unsigned char data[0x3C8];
};

class c_online_file_transfer
{
public:
    bool is_valid(void) const;
    s_online_file_transfer_id const& get_id(void) const;
};

/* ---------- prototypes */

extern bool operator==(s_online_file_transfer_id const& a, s_online_file_transfer_id const& b);
extern bool operator!=(s_online_file_transfer_id const& a, s_online_file_transfer_id const& b);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_TRANSFER_H__

