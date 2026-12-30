#ifndef __SERVICE_RECORD_COMPONENTS_H__
#define __SERVICE_RECORD_COMPONENTS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\player_configuration.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_service_record.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\logic\storage\network_http_buffer_downloader.h"


/* ---------- constants */

enum e_service_record_campaign_difficulty
{
    _service_record_campaign_difficulty_normal = 0,
    _service_record_campaign_difficulty_heroic = 1,
    _service_record_campaign_difficulty_legendary = 2,
    k_service_record_campaign_difficulty_count = 3
};

enum e_service_record_firefight_difficulty
{
    _service_record_firefight_difficulty_normal = 0,
    _service_record_firefight_difficulty_heroic = 1,
    _service_record_firefight_difficulty_legendary = 2,
    k_service_record_firefight_difficulty_count = 3
};

enum e_service_record_matchmaking_category
{
    _service_record_matchmaking_category_arena = 0,
    _service_record_matchmaking_category_social = 1,
    _service_record_matchmaking_category_invasion = 2,
    _service_record_matchmaking_category_firefight = 3,
    _service_record_matchmaking_category_campaign = 4,
    k_service_record_matchmaking_category_count = 5
};

enum
{
    k_cui_service_record_data_component_id = 0x100132,
    k_cui_service_record_matchmaking_arena_season_data_component_id = 0x100134,
    k_cui_service_record_pipe_writer_component_id = 0x100135,
    k_service_record_max_commendations_per_mode = 16,
    k_service_record_max_total_commendations = 48
};


/* ---------- definitions */

#pragma pack(push, 1)
template<typename t_member>
struct s_packed_service_record_member
{
    t_member value;
};

struct s_service_record_commendation_stat
{
    long commendation_index; // 0x00
    long progress; // 0x04
}; // 0x08

struct s_service_record_campaign_summary_stats
{
    unsigned long last_played_time; // 0x00
    long campaign_progress; // 0x04
    long missions_completed; // 0x08
    long total_missions; // 0x0C
    unsigned long time_played_seconds; // 0x10
}; // 0x14

struct s_service_record_campaign_difficulty_stats
{
    long kills; // 0x00
    long deaths; // 0x04
    long missions_completed; // 0x08
    long missions_in_progress; // 0x0C
    long best_time; // 0x10
    long highest_score; // 0x14
}; // 0x18

struct s_service_record_campaign_stats
{
    bool valid; // 0x00
    s_service_record_campaign_summary_stats summary; // 0x01
    s_static_array<s_service_record_campaign_difficulty_stats, k_service_record_campaign_difficulty_count> difficulty_stats; // 0x15
    long commendation_count; // 0x5D
    s_static_array<s_service_record_commendation_stat, k_service_record_max_commendations_per_mode> commendations; // 0x61
}; // 0xE1

struct s_service_record_firefight_summary_stats
{
    long kills; // 0x00
    long deaths; // 0x04
    long assists; // 0x08
    long games_played; // 0x0C
    long waves_completed; // 0x10
    long sets_completed; // 0x14
    long highest_score; // 0x18
}; // 0x1C

struct s_service_record_firefight_difficulty_stats
{
    long kills; // 0x00
    long deaths; // 0x04
    long assists; // 0x08
    long games_played; // 0x0C
    long waves_completed; // 0x10
    long sets_completed; // 0x14
    long highest_score; // 0x18
}; // 0x1C

struct s_service_record_firefight_stats
{
    bool valid; // 0x00
    s_service_record_firefight_summary_stats summary; // 0x01
    s_static_array<s_service_record_firefight_difficulty_stats, k_service_record_firefight_difficulty_count> difficulty_stats; // 0x1D
    long commendation_count; // 0x71
    s_static_array<s_service_record_commendation_stat, k_service_record_max_commendations_per_mode> commendations; // 0x75
}; // 0xF5

struct s_service_record_matchmaking_summary_stats
{
    long kills; // 0x00
    long deaths; // 0x04
    long assists; // 0x08
    long games_played; // 0x0C
}; // 0x10

struct s_service_record_matchmaking_category_stats
{
    long kills; // 0x00
    long deaths; // 0x04
    long assists; // 0x08
    long games_played; // 0x0C
    long wins; // 0x10
}; // 0x14

struct s_service_record_custom_games_stats
{
    bool valid; // 0x00
    long kills; // 0x01
    long deaths; // 0x05
    long assists; // 0x09
    long games_played; // 0x0D
}; // 0x11

struct s_service_record_legacy_summary_stats
{
    unsigned long games_played; // 0x00
    unsigned long kills; // 0x04
    unsigned long time_played; // 0x08
}; // 0x0C

struct s_service_record_legacy_halo2_stats
{
    long campaign_progress; // 0x00
    long kills; // 0x04
    long games_played; // 0x08
}; // 0x0C

struct s_service_record_legacy_halo3_stats
{
    long campaign_progress; // 0x00
    long kills; // 0x04
    long games_played; // 0x08
}; // 0x0C

struct s_service_record_legacy_halo3odst_stats
{
    long campaign_progress; // 0x00
    long kills; // 0x04
}; // 0x08

struct s_service_record_legacy_stats
{
    bool valid; // 0x00
    s_service_record_legacy_summary_stats summary; // 0x01
    s_service_record_legacy_halo2_stats halo2; // 0x0D
    s_service_record_legacy_halo3_stats halo3; // 0x19
    s_service_record_legacy_halo3odst_stats halo3odst; // 0x25
}; // 0x2D
#pragma pack(pop)

class c_service_record_pipe_component :
    public c_screen_pipe_component
{
public:
    c_service_record_pipe_component(void);

    c_cui_service_record_pipe * get_pipe(void) const;

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

class c_service_record_pipe_client_component :
    public c_screen_pipe_client_component
{
public:
    c_cui_service_record_pipe * get_pipe(void) const;

protected:
    c_service_record_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

class c_service_record_pipe_writer_component :
    public c_service_record_pipe_client_component
{
public:
    c_service_record_pipe_writer_component(void);

    bool get_xuid(unsigned __int64 * out_xuid) const;
    bool set_xuid(unsigned __int64 xuid);
};

class c_service_record_data_component :
    public c_service_record_pipe_client_component
{
public:
    c_service_record_data_component(void);

    bool get_download_status(c_enum<e_download_status, char, 0, 5, s_default_enum_string_resolver> * out_download_status) const;
    bool get_service_record_data_valid(void) const;
    s_service_record_data const * get_service_record_data(void) const;
    wchar_t const * get_player_name(void) const;
    bool get_player_configuration(s_player_configuration const ** out_player_configuration) const;

    bool get_campaign_stats_valid(void) const;
    s_service_record_campaign_stats const * get_campaign_stats(void) const;
    s_service_record_campaign_summary_stats const * get_campaign_summary_stats(void) const;
    bool get_campaign_summary_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const;
    long get_campaign_difficulty_stats_count(void) const;
    c_enum<e_service_record_campaign_difficulty, char, 0, 3, s_default_enum_string_resolver> get_campaign_difficulty_difficulty(long index) const;
    s_service_record_campaign_difficulty_stats const * get_campaign_difficulty_stats(long index) const;
    long get_campaign_commendation_count(void) const;
    s_service_record_commendation_stat const * get_campaign_commendation(long index) const;

    bool get_firefight_stats_valid(void) const;
    s_service_record_firefight_stats const * get_firefight_stats(void) const;
    s_service_record_firefight_summary_stats const * get_firefight_summary_stats(void) const;
    long get_firefight_difficulty_stats_count(void) const;
    c_enum<e_service_record_firefight_difficulty, char, 0, 3, s_default_enum_string_resolver> get_firefight_difficulty_difficulty(long index) const;
    s_service_record_firefight_difficulty_stats const * get_firefight_difficulty_stats(long index) const;
    long get_firefight_commendation_count(void) const;
    s_service_record_commendation_stat const * get_firefight_commendation(long index) const;

    bool get_matchmaking_stats_valid(void) const;
    s_service_record_matchmaking_stats const * get_matchmaking_stats(void) const;
    s_service_record_matchmaking_summary_stats const * get_matchmaking_summary_stats(void) const;
    long get_matchmaking_category_count(void) const;
    s_service_record_matchmaking_category_stats const * get_matchmaking_category_stats(long index) const;
    s_service_record_matchmaking_category_stats const * get_matchmaking_arena_stats(void) const;
    s_service_record_matchmaking_category_stats const * get_matchmaking_social_stats(void) const;
    s_service_record_matchmaking_category_stats const * get_matchmaking_invasion_stats(void) const;
    s_service_record_matchmaking_category_stats const * get_matchmaking_firefight_stats(void) const;
    s_service_record_matchmaking_category_stats const * get_matchmaking_campaign_stats(void) const;
    long get_matchmaking_arena_season_count(void) const;
    bool get_matchmaking_arena_season_index(long index, long * out_arena_season_index) const;
    long get_matchmaking_commendation_count(void) const;
    s_service_record_commendation_stat const * get_matchmaking_commendation(long index) const;

    bool get_custom_games_stats_valid(void) const;
    s_service_record_custom_games_stats const * get_custom_games_stats(void) const;

    bool get_legacy_stats_valid(void) const;
    s_service_record_legacy_stats const * get_legacy_stats(void) const;
    s_service_record_legacy_summary_stats const * get_legacy_summary_stats(void) const;
    bool get_legacy_halo2_campaign_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const;
    s_service_record_legacy_halo2_stats const * get_legacy_halo2_stats(void) const;
    bool get_legacy_halo3_campaign_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const;
    s_service_record_legacy_halo3_stats const * get_legacy_halo3_stats(void) const;
    bool get_legacy_halo3_odst_campaign_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const;
    s_service_record_legacy_halo3odst_stats const * get_legacy_halo3_odst_stats(void) const;

    bool get_top_commendations_valid(void) const;
    long get_top_commendation_count(void) const;
    s_service_record_commendation_stat const * get_top_commendation(long index) const;

    template<typename t_struct, t_struct const * (c_service_record_data_component::*t_get_struct)(void) const, typename t_member, long k_offset>
    bool try_get_structure_member(t_member * out_value) const;

    template<typename t_struct, t_struct const * (c_service_record_data_component::*t_get_struct)(long) const, typename t_member, long k_offset>
    bool try_get_array_structure_member(long index, t_member * out_value) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static unsigned int const k_max_top_commendation_stats_count = k_service_record_max_commendations_per_mode;

    static void build_test_service_record(s_service_record * service_record);
    void update_top_commendations(void);

    s_service_record m_service_record; // 0x003C
    s_player_configuration m_player_configuration; // 0x0D78
    c_cui_static_vector<s_service_record_commendation_stat, k_service_record_max_commendations_per_mode> m_top_commendations; // 0x0E60
    bool m_service_record_valid; // 0x0EE4
    bool m_player_configuration_valid; // 0x0EE5
    bool m_top_commendations_valid; // 0x0EE6
}; // 0x0EE8

class c_service_record_matchmaking_arena_season_data_component :
    public c_cui_object_component
{
public:
    c_service_record_matchmaking_arena_season_data_component(void);

    c_service_record_data_component * get_service_record_data_component(void) const;
    void set_service_record_data_component(c_service_record_data_component * component);
    long get_season_index(void) const;
    void set_season_index(long season_index);
    long get_hopper_count(void) const;
    char const * get_hopper_name(long index) const;
    s_service_record_matchmaking_hopper_arena_stats const * get_hopper_stats(long index) const;

    template<typename t_struct, t_struct const * (c_service_record_matchmaking_arena_season_data_component::*t_get_struct)(long) const, typename t_member, long k_offset>
    bool try_get_array_structure_member(long index, t_member * out_value) const;

private:
    s_service_record_matchmaking_arena_season_stats const * get_season_stats(void) const;

    c_service_record_data_component * m_service_record_data_component; // 0x38
    long m_season_index; // 0x3C
}; // 0x40


/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool c_service_record_pipe_writer_component::get_xuid(unsigned __int64 * out_xuid) const
{
    return false;
}

inline bool c_service_record_pipe_writer_component::set_xuid(unsigned __int64 xuid)
{
    c_cui_service_record_pipe * pipe = get_pipe();
    return pipe != 0 ? (pipe->set_xuid(xuid), 1) : 0;
}

inline bool c_service_record_data_component::get_service_record_data_valid(void) const
{
    return get_service_record_data() != 0;
}

inline s_service_record_data const * c_service_record_data_component::get_service_record_data(void) const
{
    return (m_service_record_valid && m_service_record.header_data[0x4C] != 0) ? &m_service_record.data : 0;
}

inline wchar_t const * c_service_record_data_component::get_player_name(void) const
{
    return m_service_record_valid ? reinterpret_cast<wchar_t const *>(&m_service_record) : 0;
}

inline bool c_service_record_data_component::get_player_configuration(s_player_configuration const ** out_player_configuration) const
{
    return m_player_configuration_valid ? (*out_player_configuration = &m_player_configuration, 1) : 0;
}

inline bool c_service_record_data_component::get_campaign_stats_valid(void) const
{
    return get_campaign_stats() != 0;
}

inline s_service_record_campaign_stats const * c_service_record_data_component::get_campaign_stats(void) const
{
    s_service_record_data const * data = get_service_record_data();
    return (data != 0 && data->summary_data[5] != 0) ? reinterpret_cast<s_service_record_campaign_stats const *>(data->summary_data + 5) : 0;
}

inline s_service_record_campaign_summary_stats const * c_service_record_data_component::get_campaign_summary_stats(void) const
{
    s_service_record_campaign_stats const * campaign_stats = get_campaign_stats();
    return campaign_stats != 0 ? &campaign_stats->summary : 0;
}

inline bool c_service_record_data_component::get_campaign_summary_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const
{
    assert_decomp(out_campaign_progress, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 264);
    s_service_record_campaign_summary_stats const * summary = get_campaign_summary_stats();
    return summary != 0 ? (*out_campaign_progress = static_cast<e_campaign_progress>(summary->campaign_progress), 1) : 0;
}

inline long c_service_record_data_component::get_campaign_difficulty_stats_count(void) const
{
    s_service_record_campaign_stats const * campaign_stats = get_campaign_stats();
    return campaign_stats != 0 ? k_service_record_campaign_difficulty_count : 0;
}

inline c_enum<e_service_record_campaign_difficulty, char, 0, 3, s_default_enum_string_resolver> c_service_record_data_component::get_campaign_difficulty_difficulty(long index) const
{
    return c_enum<e_service_record_campaign_difficulty, char, 0, 3, s_default_enum_string_resolver>(static_cast<e_service_record_campaign_difficulty>(index));
}

inline s_service_record_campaign_difficulty_stats const * c_service_record_data_component::get_campaign_difficulty_stats(long index) const
{
    s_service_record_campaign_stats const * campaign_stats = get_campaign_stats();
    return campaign_stats != 0 ? &campaign_stats->difficulty_stats[index] : 0;
}

inline long c_service_record_data_component::get_campaign_commendation_count(void) const
{
    s_service_record_campaign_stats const * campaign_stats = get_campaign_stats();
    return campaign_stats != 0 ? campaign_stats->commendation_count : 0;
}

inline s_service_record_commendation_stat const * c_service_record_data_component::get_campaign_commendation(long index) const
{
    s_service_record_campaign_stats const * campaign_stats = get_campaign_stats();
    return campaign_stats != 0 ? &campaign_stats->commendations[index] : 0;
}

inline bool c_service_record_data_component::get_firefight_stats_valid(void) const
{
    return get_firefight_stats() != 0;
}

inline s_service_record_firefight_stats const * c_service_record_data_component::get_firefight_stats(void) const
{
    s_service_record_data const * data = get_service_record_data();
    return (data != 0 && data->summary_data[230] != 0) ? reinterpret_cast<s_service_record_firefight_stats const *>(data->summary_data + 230) : 0;
}

inline s_service_record_firefight_summary_stats const * c_service_record_data_component::get_firefight_summary_stats(void) const
{
    s_service_record_firefight_stats const * firefight_stats = get_firefight_stats();
    return firefight_stats != 0 ? &firefight_stats->summary : 0;
}

inline long c_service_record_data_component::get_firefight_difficulty_stats_count(void) const
{
    s_service_record_firefight_stats const * firefight_stats = get_firefight_stats();
    return firefight_stats != 0 ? k_service_record_firefight_difficulty_count : 0;
}

inline c_enum<e_service_record_firefight_difficulty, char, 0, 3, s_default_enum_string_resolver> c_service_record_data_component::get_firefight_difficulty_difficulty(long index) const
{
    return c_enum<e_service_record_firefight_difficulty, char, 0, 3, s_default_enum_string_resolver>(static_cast<e_service_record_firefight_difficulty>(index));
}

inline s_service_record_firefight_difficulty_stats const * c_service_record_data_component::get_firefight_difficulty_stats(long index) const
{
    s_service_record_firefight_stats const * firefight_stats = get_firefight_stats();
    return firefight_stats != 0 ? &firefight_stats->difficulty_stats[index] : 0;
}

inline long c_service_record_data_component::get_firefight_commendation_count(void) const
{
    s_service_record_firefight_stats const * firefight_stats = get_firefight_stats();
    return firefight_stats != 0 ? firefight_stats->commendation_count : 0;
}

inline s_service_record_commendation_stat const * c_service_record_data_component::get_firefight_commendation(long index) const
{
    s_service_record_firefight_stats const * firefight_stats = get_firefight_stats();
    return firefight_stats != 0 ? &firefight_stats->commendations[index] : 0;
}

inline bool c_service_record_data_component::get_matchmaking_stats_valid(void) const
{
    return get_matchmaking_stats() != 0;
}

inline s_service_record_matchmaking_stats const * c_service_record_data_component::get_matchmaking_stats(void) const
{
    s_service_record_data const * data = get_service_record_data();
    return (data != 0 && data->matchmaking_stats.matchmaking_header[0] != 0) ? &data->matchmaking_stats : 0;
}

inline s_service_record_matchmaking_summary_stats const * c_service_record_data_component::get_matchmaking_summary_stats(void) const
{
    s_service_record_matchmaking_stats const * matchmaking_stats = get_matchmaking_stats();
    return matchmaking_stats != 0 ? reinterpret_cast<s_service_record_matchmaking_summary_stats const *>(matchmaking_stats->matchmaking_header + 1) : 0;
}

inline long c_service_record_data_component::get_matchmaking_category_count(void) const
{
    return k_service_record_matchmaking_category_count;
}

inline s_service_record_matchmaking_category_stats const * c_service_record_data_component::get_matchmaking_category_stats(long index) const
{
    s_service_record_matchmaking_stats const * matchmaking_stats = get_matchmaking_stats();
    return matchmaking_stats != 0 ? &(*reinterpret_cast<s_static_array<s_service_record_matchmaking_category_stats, k_service_record_matchmaking_category_count> const *>(matchmaking_stats->matchmaking_header + 17))[index] : 0;
}

inline s_service_record_matchmaking_category_stats const * c_service_record_data_component::get_matchmaking_arena_stats(void) const
{
    return get_matchmaking_category_stats(_service_record_matchmaking_category_arena);
}

inline s_service_record_matchmaking_category_stats const * c_service_record_data_component::get_matchmaking_social_stats(void) const
{
    return get_matchmaking_category_stats(_service_record_matchmaking_category_social);
}

inline s_service_record_matchmaking_category_stats const * c_service_record_data_component::get_matchmaking_invasion_stats(void) const
{
    return get_matchmaking_category_stats(_service_record_matchmaking_category_invasion);
}

inline s_service_record_matchmaking_category_stats const * c_service_record_data_component::get_matchmaking_firefight_stats(void) const
{
    return get_matchmaking_category_stats(_service_record_matchmaking_category_firefight);
}

inline s_service_record_matchmaking_category_stats const * c_service_record_data_component::get_matchmaking_campaign_stats(void) const
{
    return get_matchmaking_category_stats(_service_record_matchmaking_category_campaign);
}

inline long c_service_record_data_component::get_matchmaking_arena_season_count(void) const
{
    s_service_record_matchmaking_stats const * matchmaking_stats = get_matchmaking_stats();
    return matchmaking_stats != 0 ? *reinterpret_cast<long const *>(matchmaking_stats->matchmaking_header + 117) : 0;
}

inline bool c_service_record_data_component::get_matchmaking_arena_season_index(long index, long * out_arena_season_index) const
{
    assert_decomp(out_arena_season_index, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 390);
    s_service_record_matchmaking_stats const * matchmaking_stats = get_matchmaking_stats();
    return (matchmaking_stats != 0 && index >= 0 && index < *reinterpret_cast<long const *>(matchmaking_stats->matchmaking_header + 117)) ?
        (*out_arena_season_index = *reinterpret_cast<long const *>(&matchmaking_stats->arena_season_stats[index]), 1) : 0;
}

inline long c_service_record_data_component::get_matchmaking_commendation_count(void) const
{
    s_service_record_matchmaking_stats const * matchmaking_stats = get_matchmaking_stats();
    return matchmaking_stats != 0 ? *reinterpret_cast<long const *>(reinterpret_cast<char const *>(matchmaking_stats) + 2641) : 0;
}

inline s_service_record_commendation_stat const * c_service_record_data_component::get_matchmaking_commendation(long index) const
{
    s_service_record_matchmaking_stats const * matchmaking_stats = get_matchmaking_stats();
    return matchmaking_stats != 0 ? &(*reinterpret_cast<s_static_array<s_service_record_commendation_stat, k_service_record_max_commendations_per_mode> const *>(reinterpret_cast<char const *>(matchmaking_stats) + 2645))[index] : 0;
}

inline bool c_service_record_data_component::get_custom_games_stats_valid(void) const
{
    return get_custom_games_stats() != 0;
}

inline s_service_record_custom_games_stats const * c_service_record_data_component::get_custom_games_stats(void) const
{
    s_service_record_data const * data = get_service_record_data();
    return (data != 0 && *reinterpret_cast<bool const *>(reinterpret_cast<char const *>(data) + 3248)) ? reinterpret_cast<s_service_record_custom_games_stats const *>(reinterpret_cast<char const *>(data) + 3248) : 0;
}

inline bool c_service_record_data_component::get_legacy_stats_valid(void) const
{
    return get_legacy_stats() != 0;
}

inline s_service_record_legacy_stats const * c_service_record_data_component::get_legacy_stats(void) const
{
    s_service_record_data const * data = get_service_record_data();
    return (data != 0 && *reinterpret_cast<bool const *>(reinterpret_cast<char const *>(data) + 3265)) ? reinterpret_cast<s_service_record_legacy_stats const *>(reinterpret_cast<char const *>(data) + 3265) : 0;
}

inline s_service_record_legacy_summary_stats const * c_service_record_data_component::get_legacy_summary_stats(void) const
{
    s_service_record_legacy_stats const * legacy_stats = get_legacy_stats();
    return legacy_stats != 0 ? &legacy_stats->summary : 0;
}

inline bool c_service_record_data_component::get_legacy_halo2_campaign_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const
{
    assert_decomp(out_campaign_progress, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 437);
    s_service_record_legacy_halo2_stats const * stats = get_legacy_halo2_stats();
    return stats != 0 ? (*out_campaign_progress = static_cast<e_campaign_progress>(stats->campaign_progress), 1) : 0;
}

inline s_service_record_legacy_halo2_stats const * c_service_record_data_component::get_legacy_halo2_stats(void) const
{
    s_service_record_legacy_stats const * legacy_stats = get_legacy_stats();
    return legacy_stats != 0 ? &legacy_stats->halo2 : 0;
}

inline bool c_service_record_data_component::get_legacy_halo3_campaign_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const
{
    assert_decomp(out_campaign_progress, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 452);
    s_service_record_legacy_halo3_stats const * stats = get_legacy_halo3_stats();
    return stats != 0 ? (*out_campaign_progress = static_cast<e_campaign_progress>(stats->campaign_progress), 1) : 0;
}

inline s_service_record_legacy_halo3_stats const * c_service_record_data_component::get_legacy_halo3_stats(void) const
{
    s_service_record_legacy_stats const * legacy_stats = get_legacy_stats();
    return legacy_stats != 0 ? &legacy_stats->halo3 : 0;
}

inline bool c_service_record_data_component::get_legacy_halo3_odst_campaign_progress(c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver> * out_campaign_progress) const
{
    assert_decomp(out_campaign_progress, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 467);
    s_service_record_legacy_halo3odst_stats const * stats = get_legacy_halo3_odst_stats();
    return stats != 0 ? (*out_campaign_progress = static_cast<e_campaign_progress>(stats->campaign_progress), 1) : 0;
}

inline s_service_record_legacy_halo3odst_stats const * c_service_record_data_component::get_legacy_halo3_odst_stats(void) const
{
    s_service_record_legacy_stats const * legacy_stats = get_legacy_stats();
    return legacy_stats != 0 ? &legacy_stats->halo3odst : 0;
}

inline bool c_service_record_data_component::get_top_commendations_valid(void) const
{
    return m_top_commendations_valid;
}

inline long c_service_record_data_component::get_top_commendation_count(void) const
{
    return static_cast<long>(m_top_commendations.size());
}

inline s_service_record_commendation_stat const * c_service_record_data_component::get_top_commendation(long index) const
{
    return &m_top_commendations[static_cast<unsigned int>(index)];
}

template<typename t_struct, t_struct const * (c_service_record_data_component::*t_get_struct)(void) const, typename t_member, long k_offset>
bool c_service_record_data_component::try_get_structure_member(t_member * out_value) const
{
    assert_decomp(out_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 479);
    t_struct const * structure = (this->*t_get_struct)();
    bool result = false;
    if (structure != 0)
    {
        *out_value = *reinterpret_cast<t_member const *>(reinterpret_cast<char const *>(structure) + k_offset);
        result = true;
    }
    return result;
}

template<typename t_struct, t_struct const * (c_service_record_data_component::*t_get_struct)(long) const, typename t_member, long k_offset>
bool c_service_record_data_component::try_get_array_structure_member(long index, t_member * out_value) const
{
    assert_decomp(out_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 500);
    t_struct const * structure = (this->*t_get_struct)(index);
    bool result = false;
    if (structure != 0)
    {
        *out_value = *reinterpret_cast<t_member const *>(reinterpret_cast<char const *>(structure) + k_offset);
        result = true;
    }
    return result;
}

inline c_service_record_data_component * c_service_record_matchmaking_arena_season_data_component::get_service_record_data_component(void) const
{
    return m_service_record_data_component;
}

inline void c_service_record_matchmaking_arena_season_data_component::set_service_record_data_component(c_service_record_data_component * component)
{
    m_service_record_data_component = component;
}

inline long c_service_record_matchmaking_arena_season_data_component::get_season_index(void) const
{
    return m_season_index;
}

inline void c_service_record_matchmaking_arena_season_data_component::set_season_index(long season_index)
{
    m_season_index = season_index;
}

inline s_service_record_matchmaking_arena_season_stats const * c_service_record_matchmaking_arena_season_data_component::get_season_stats(void) const
{
    s_service_record_matchmaking_stats const * matchmaking_stats = m_service_record_data_component != 0 ?
        m_service_record_data_component->get_matchmaking_stats() : 0;
    return (matchmaking_stats != 0 && m_season_index >= 0 && m_season_index < *reinterpret_cast<long const *>(matchmaking_stats->matchmaking_header + 117)) ?
        &matchmaking_stats->arena_season_stats[m_season_index] : 0;
}

inline long c_service_record_matchmaking_arena_season_data_component::get_hopper_count(void) const
{
    s_service_record_matchmaking_arena_season_stats const * season_stats = get_season_stats();
    return season_stats != 0 ? *reinterpret_cast<long const *>(season_stats->season_header + 4) : 0;
}

inline char const * c_service_record_matchmaking_arena_season_data_component::get_hopper_name(long index) const
{
    s_service_record_matchmaking_hopper_arena_stats const * hopper_stats = get_hopper_stats(index);
    return hopper_stats != 0 ? hopper_stats->hopper_name.get_string() : 0;
}

inline s_service_record_matchmaking_hopper_arena_stats const * c_service_record_matchmaking_arena_season_data_component::get_hopper_stats(long index) const
{
    s_service_record_matchmaking_arena_season_stats const * season_stats = get_season_stats();
    return (season_stats != 0 && index >= 0 && index < *reinterpret_cast<long const *>(season_stats->season_header + 4)) ?
        &season_stats->hopper_stats[index] : 0;
}

template<typename t_struct, t_struct const * (c_service_record_matchmaking_arena_season_data_component::*t_get_struct)(long) const, typename t_member, long k_offset>
bool c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member(long index, t_member * out_value) const
{
    assert_decomp(out_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 594);
    t_struct const * structure = (this->*t_get_struct)(index);
    bool result = false;
    if (structure != 0)
    {
        *out_value = reinterpret_cast<s_packed_service_record_member<t_member> const *>(reinterpret_cast<char const *>(structure) + k_offset)->value;
        result = true;
    }
    return result;
}

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_service_record_data_component ** out_service_record_data_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 614);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 615);
    assert_decomp(out_service_record_data_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 616);
    *out_service_record_data_component = cui_dynamic_cast<c_service_record_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_service_record_data_component * service_record_data_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/service_record_components.h", 627);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = service_record_data_component;
}


#endif // __SERVICE_RECORD_COMPONENTS_H__

