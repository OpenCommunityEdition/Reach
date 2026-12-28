#ifndef __CONTENT_MAP_BUCKET_DATA_COMPONENT_H__
#define __CONTENT_MAP_BUCKET_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\content_item_filter_component.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_map_bucket_data_component :
    public c_content_item_filter_component
{
public:
    c_content_map_bucket_data_component(void);

    virtual c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_controller_index(void) const;
    virtual bool is_busy(void) const;

    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index);
    c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver> get_controller_content_state(void) const;
    long get_bucket_count(void) const;
    long get_bucket_map_id(long bucket_index) const;
    wchar_t const * get_bucket_name(long bucket_index) const;
    wchar_t const * get_bucket_description(long bucket_index) const;
    unsigned long get_bucket_item_count(long bucket_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    struct s_bucket
    {
        s_bucket(e_map_id map_id_, wchar_t const * name_, wchar_t const * description_);

        e_map_id map_id;
        wchar_t name[32];
        wchar_t description[128];
        unsigned long count;
    };

    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_content_map_bucket_data_component * data) :
            data(data)
        {
            assert_decomp(data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_map_bucket_data_component.h", 27);
        }

        bool operator()(s_content_enumeration_result const * enumeration_result);

        c_content_map_bucket_data_component * data;
    };

    class c_content_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_content_change_listener(void);
        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        void set_data(c_content_map_bucket_data_component * data);

    private:
        c_content_map_bucket_data_component * m_data;
    };

    static bool compare_bucket_sort_by_map_id(void const * left, void const * right, void const * data);
    static long compare_bucket_search_by_map_id(void const * key, void const * element, void const * data);
    static void sort_buckets_by_map_id(s_bucket * begin, s_bucket * end);
    static s_bucket * find_bucket_by_map_id(s_bucket * begin, s_bucket * end, e_map_id map_id);
    static bool compare_bucket_sort_by_name(void const * left, void const * right, void const * data);
    static void sort_buckets_by_name(s_bucket * begin, s_bucket * end);

    void initialize_buckets(void);
    void on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    static unsigned int const k_max_bucket_count = 178;

    e_controller_index m_controller_index;
    e_controller_index m_enumerating_controller_index;
    e_content_controller_state m_controller_content_state;
    c_cui_static_vector<s_bucket, k_max_bucket_count> m_buckets;
    c_ui_content_enumerator m_enumerator;
    c_content_change_listener m_content_change_listener;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_MAP_BUCKET_DATA_COMPONENT_H__

