#pragma once
#ifndef __ONLINE_FILE_IDENTIFIER_LIST_H__
#define __ONLINE_FILE_IDENTIFIER_LIST_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern size_t write_to_buffer(void * buffer, size_t buffer_size, void * data, size_t data_size);
extern size_t online_file_identifier_list_build(char * buffer, size_t buffer_size, unsigned __int64 xuid);
extern size_t online_file_identifier_list_initialise(char * buffer, size_t buffer_size, size_t list_size);
extern size_t online_file_identifier_list_add_all_friends(char * buffer, size_t buffer_size, unsigned __int64 xuid);
extern size_t online_file_identifier_list_add_friend(char * buffer, size_t buffer_size, unsigned __int64 xuid, long friend_index);
extern bool online_file_identifier_list_friends_available(unsigned __int64 xuid);
extern long online_file_identifier_list_get_friends_count(unsigned __int64 xuid);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_IDENTIFIER_LIST_H__

