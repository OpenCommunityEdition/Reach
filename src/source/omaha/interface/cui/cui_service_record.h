#ifndef __CUI_SERVICE_RECORD_H__
#define __CUI_SERVICE_RECORD_H__
#pragma once

/* ---------- headers */

#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\interface\cui\cui_screen_pipe.h"
#include "omaha\interface\cui\cui_screen_reference.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"
#include "omaha\networking\tools\network_blf.h"

/* ---------- constants */

enum
{
    k_cui_service_record_pipe_component_id = 0x100133,
    k_service_record_arena_season_count = 3,
    k_service_record_arena_hopper_count = 8
};

/* ---------- definitions */

#pragma pack(push, 1)
struct s_service_record_matchmaking_hopper_arena_stats
{
    c_static_string<32> hopper_name; // 0x00
    unsigned char stats_data[0x48]; // 0x20
}; // 0x68

struct s_service_record_matchmaking_arena_season_stats
{
    unsigned char season_header[0x8]; // 0x00
    s_static_array<s_service_record_matchmaking_hopper_arena_stats, k_service_record_arena_hopper_count> hopper_stats; // 0x08
}; // 0x348

struct s_service_record_matchmaking_stats
{
    unsigned char matchmaking_header[0x79]; // 0x00
    s_static_array<s_service_record_matchmaking_arena_season_stats, k_service_record_arena_season_count> arena_season_stats; // 0x79
}; // 0xA51

struct s_service_record_data
{
    unsigned char summary_data[0x1DB]; // 0x000
    s_service_record_matchmaking_stats matchmaking_stats; // 0x1DB
}; // 0xC2C

struct s_service_record
{
    unsigned char header_data[0x4D]; // 0x00
    s_service_record_data data; // 0x4D
    unsigned char trailing_data[0xC3]; // 0xC79
}; // 0xD3C

struct s_service_record_blf_chunk
{
    enum
    {
        k_chunk_type = 'srid',
        k_version_major = 7,
        k_version_minor = 1
    };

    s_blf_header header; // 0x00
    s_service_record service_record; // 0x0C

    s_service_record_blf_chunk(void)
    {
        header.setup(k_chunk_type, sizeof(s_service_record_blf_chunk), k_version_major, k_version_minor);
    }
}; // 0xD48
#pragma pack(pop)

struct s_cui_service_record_parameters
{
    unsigned __int64 xuid; // 0x00

    s_cui_service_record_parameters(void);
}; // 0x08

class c_cui_service_record_pipe :
    public c_cui_screen_pipe
{
public:
    c_cui_service_record_pipe(void);
    c_cui_service_record_pipe(s_cui_service_record_parameters const & parameters);
    void set_xuid(unsigned __int64 xuid);

private:
    void update_downloader(void);

    s_cui_service_record_parameters m_parameters; // 0x0008
    s_service_record_blf_chunk m_service_record_chunk; // 0x0010
    c_http_buffer_downloader m_downloader; // 0x0D58
}; // 0x13E8

class c_cui_service_record_reference :
    public c_cui_screen_reference
{
public:
    bool create_by_tag_index(
        c_cui_screen_manager * screen_manager,
        long tag_index,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_service_record_parameters const * service_record_parameters);
    bool create_by_name(
        c_cui_screen_manager * screen_manager,
        long name,
        s_cui_screen_parameters const * screen_parameters,
        s_cui_service_record_parameters const * service_record_parameters);

protected:
    c_cui_service_record_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void const * data);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CUI_SERVICE_RECORD_H__
