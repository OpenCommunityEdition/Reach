#ifndef __NETWORK_STORAGE_FILES_H__
#define __NETWORK_STORAGE_FILES_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cache\security_functions.h"
#include "omaha\interface\user_interface_matchmaking.h"
#include "omaha\networking\logic\storage\network_storage_cache.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\logic\\storage\\network_storage_files.h"

/* ---------- constants */

enum e_network_storage_file_state
{
    _network_storage_file_state_none = 0,
    _network_storage_file_state_ready_with_data = 1,
    _network_storage_file_state_2 = 2,
    _network_storage_file_state_failed = 3,
};

/* ---------- definitions */

struct s_network_configuration;

struct s_online_file_manifest_entry
{
    s_network_storage_cache_key cache_key; // 0x00
    s_network_http_request_hash hash; // 0x54
};

struct s_online_file_manifest_runtime
{
    long entry_count; // 0x00
    s_online_file_manifest_entry entries[128]; // 0x04
};

class c_network_storage_file_base
{
public:
    bool failed(void) const
    {
        return m_state == _network_storage_file_state_failed;
    }

    bool ready_with_data(void) const
    {
        return m_state == _network_storage_file_state_ready_with_data;
    }

protected:
    unsigned char m_pad_00[0x34];
    long m_state; // 0x34
};

template<typename t_type>
class c_blf_simple_network_storage_file :
    public c_network_storage_file_base
{
public:
    t_type const * get(void) const
    {
        assert_tag_debug_untracked_jul_11_2011(259, ready_with_data());
        return reinterpret_cast<t_type const *>(reinterpret_cast<unsigned char const *>(this) + 12752);
    }
};

class c_network_storage_file_online_file_manifest :
    public c_network_storage_file_base
{
public:
    s_online_file_manifest_runtime const * get(void) const;
};

template<long k_buffer_size>
class c_stored_buffer_network_storage_file :
    public c_network_storage_file_base
{
public:
    unsigned char const * get(long * out_buffer_length) const
    {
        assert_tag_debug_untracked_jul_11_2011(418, ready_with_data());
        *out_buffer_length = m_buffer_length;
        return m_buffer;
    }

protected:
    unsigned char m_pad_38[0x14]; // 0x38
    unsigned char m_buffer[k_buffer_size]; // 0x4C
    long m_buffer_length;
};

template<long k_buffer_size>
class c_network_storage_file_user :
    public c_stored_buffer_network_storage_file<k_buffer_size>
{
};

struct s_network_storage_user_files
{
    c_network_storage_file_user<11029> user_file; // 0x0
    unsigned char m_pad_2B68[0x31A8]; // 0x2B68
    // recent players file at 0x5D10
};

#pragma pack(push, 2)
struct s_online_population_statistic
{
    unsigned char type;
    unsigned char m_pad_01;
    short identifier;
    long population;
};

struct s_online_population_statistics_blf_chunk
{
    long total_population;
    unsigned char m_pad_04[8];
    short statistic_count;
    s_static_array<s_online_population_statistic, 256> statistics;
};
#pragma pack(pop)

template<>
inline s_online_population_statistics_blf_chunk const * c_blf_simple_network_storage_file<s_online_population_statistics_blf_chunk>::get(void) const
{
    assert_tag_debug_untracked_jul_11_2011(259, ready_with_data());
    return reinterpret_cast<s_online_population_statistics_blf_chunk const *>(reinterpret_cast<unsigned char const *>(this) + 6024);
}

struct s_network_storage_title_files
{
    unsigned char m_pad_00[0x10F84];
    c_blf_simple_network_storage_file<s_network_configuration> network_configuration; // 0x10F84
    unsigned char m_pad_10FBC[0x53EC];
    c_network_storage_file_online_file_manifest online_file_manifest; // 0x163A8
    unsigned char m_pad_163E0[0x5E3CC - 0x163E0];
    c_blf_simple_network_storage_file<s_online_population_statistics_blf_chunk> online_population_statistics; // 0x5E3CC
};

/* ---------- prototypes */

extern s_network_storage_title_files * network_storage_files_get_title_files(void);
extern s_network_storage_user_files * network_storage_files_get_user_files(unsigned __int64 user_xuid);
extern bool create_configuration_file(char const * filename, void const * buffer, long size);

extern void network_storage_files_initialize(void);
extern void network_storage_files_dispose(void);
extern void network_storage_files_update(void);

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __NETWORK_STORAGE_FILES_H__
