/* ---------- headers */

#include "networkinglib\online_file_identifier_list.h"

#include "omaha\networking\logic\network_friends.h"
#include "omaha\networking\online\online_friend_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\tools\network_blf.h"

#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

size_t write_to_buffer(void * buffer, size_t buffer_size, void * data, size_t data_size)
{
    size_t bytes_written = 0;
    if (data_size <= buffer_size)
    {
        if (buffer != NULL && data != NULL)
        {
            memcpy(buffer, data, data_size);
        }
        bytes_written = data_size;
    }
    return bytes_written;
}

size_t online_file_identifier_list_build(char * buffer, size_t buffer_size, unsigned __int64 xuid)
{
    size_t total_size = 0;
    size_t space_remaining = buffer_size;
    memset(buffer, 0, buffer_size);
    size_t friends_size = online_file_identifier_list_add_all_friends(NULL, space_remaining, xuid);
    size_t written = online_file_identifier_list_initialise(buffer, space_remaining, friends_size);
    if (written > 0)
    {
        buffer += written;
        total_size += written;
        space_remaining -= written;
        written = online_file_identifier_list_add_all_friends(buffer, space_remaining, xuid);
        if (written > 0)
        {
            total_size += written;
            space_remaining -= written;
        }
    }
    return total_size;
}

size_t online_file_identifier_list_initialise(char * buffer, size_t buffer_size, size_t list_size)
{
    s_blf_header header;
    header.setup('idls', sizeof(header) + list_size, 1, 1);
    size_t written = write_to_buffer(buffer, buffer_size, &header, sizeof(header));
    return written;
}

size_t online_file_identifier_list_add_all_friends(char * buffer, size_t buffer_size, unsigned __int64 xuid)
{
    size_t total_size = 0;
    long friend_count = online_file_identifier_list_get_friends_count(xuid);
    size_t written = write_to_buffer(buffer, buffer_size, &friend_count, sizeof(friend_count));
    if (buffer != NULL)
    {
        buffer += written;
    }
    total_size += written;
    buffer_size -= written;
    for (long friend_index = 0; friend_index < friend_count; friend_index++)
    {
        written = online_file_identifier_list_add_friend(buffer, buffer_size, xuid, friend_index);
        if (written > 0)
        {
            if (buffer != NULL)
            {
                buffer += written;
            }
            total_size += written;
            buffer_size -= written;
        }
    }
    return total_size;
}

size_t online_file_identifier_list_add_friend(char * buffer, size_t buffer_size, unsigned __int64 xuid, long friend_index)
{
    size_t result = 0;
    s_online_friend online_friend;
    if (network_friends_get_friend(xuid, friend_index, &online_friend))
    {
        result = write_to_buffer(buffer, buffer_size, &online_friend.xuid, sizeof(online_friend.xuid));
    }
    return result;
}

bool online_file_identifier_list_friends_available(unsigned __int64 xuid)
{
    return online_file_identifier_list_get_friends_count(xuid) > 0;
}

long online_file_identifier_list_get_friends_count(unsigned __int64 xuid)
{
    long friend_count = 0;
    network_friends_get_friend_count(xuid, &friend_count);
    return friend_count;
}

/* ---------- private code */
