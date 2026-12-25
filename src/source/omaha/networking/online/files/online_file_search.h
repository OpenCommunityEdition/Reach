#pragma once
#ifndef __ONLINE_FILE_SEARCH_H__
#define __ONLINE_FILE_SEARCH_H__

/* ---------- headers */

#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\files\online_file_tag.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

struct s_online_file_search_query
{
    enum e_age
    {
        _age_day = 0,
        _age_week,
        _age_month,
        _age_all,
        k_age_count
    };

    enum e_sort_criteria
    {
        _sort_criteria_0 = 0,
        _sort_criteria_1,
        _sort_criteria_2,
        _sort_criteria_3,
        _sort_criteria_default,
        k_sort_criteria_count
    };

    void make_valid(void);
    bool operator==(s_online_file_search_query const & other) const;

    c_content_item_type file_type; // 0x00
    c_content_item_game_engine_type game_engine_type; // 0x01
    c_enum_no_init<e_age, char, _age_day, k_age_count> age; // 0x02
    c_enum_no_init<e_sort_criteria, char, _sort_criteria_0, k_sort_criteria_count> sort_criteria; // 0x03
    long map_id; // 0x04
    bool filter_by_author; // 0x08
    char megalo_category_index; // 0x09
    char gamertag[k_content_item_author_name_length]; // 0x0A
    s_online_file_tag_set tag_set; // 0x1A
}; // 0x34

class c_online_file_search_query :
    public s_online_file_search_query
{
public:
    c_online_file_search_query(void);

    c_online_file_search_query & operator=(s_online_file_search_query const & query);
};

/* ---------- prototypes */

extern void online_file_search_query_set_defaults(s_online_file_search_query * query);

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_FILE_SEARCH_H__

