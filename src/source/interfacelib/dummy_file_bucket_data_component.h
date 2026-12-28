#pragma once
#ifndef __DUMMY_FILE_BUCKET_DATA_COMPONENT_H__
#define __DUMMY_FILE_BUCKET_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\game\game_engine_list.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_dummy_file_bucket_data_component :
    public c_cui_object_component
{
public:
    c_dummy_file_bucket_data_component(void);

    bool is_busy(void) const
    {
        return false;
    }

    long get_bucket_count(void) const
    {
        return 0;
    }

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver> get_bucket_category(long bucket_index) const
    {
        (void)bucket_index;
        return k_content_item_category_none;
    }

    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> get_bucket_game_engine_type(long bucket_index) const
    {
        (void)bucket_index;
        return _game_engine_type_none;
    }

    long get_bucket_map_id(long bucket_index) const
    {
        (void)bucket_index;
        return -1;
    }

    bool is_bucket_dlc(long bucket_index) const
    {
        (void)bucket_index;
        return false;
    }

    char get_bucket_category_index(long bucket_index) const
    {
        (void)bucket_index;
        return -1;
    }

    char get_bucket_icon_index(long bucket_index) const
    {
        (void)bucket_index;
        return -1;
    }

    wchar_t const * get_bucket_name(long bucket_index) const
    {
        (void)bucket_index;
        return NULL;
    }

    wchar_t const * get_bucket_description(long bucket_index) const
    {
        (void)bucket_index;
        return NULL;
    }

    unsigned long get_bucket_item_count(long bucket_index) const
    {
        (void)bucket_index;
        return 0;
    }

    unsigned long get_screenshot_count(void) const
    {
        return 0;
    }

    unsigned long get_film_count(void) const
    {
        return 0;
    }

    unsigned long get_map_variant_count(void) const
    {
        return 0;
    }

    unsigned long get_game_variant_count(void) const
    {
        return 0;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __DUMMY_FILE_BUCKET_DATA_COMPONENT_H__

