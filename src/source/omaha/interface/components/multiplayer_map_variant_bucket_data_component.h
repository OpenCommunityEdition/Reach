#ifndef __MULTIPLAYER_MAP_VARIANT_BUCKET_DATA_COMPONENT_H__
#define __MULTIPLAYER_MAP_VARIANT_BUCKET_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\shipping_map_variant_tasks.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\static_wchar_string.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/multiplayer_map_variant_bucket_data_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_multiplayer_map_variant_bucket_data_component :
    public c_cui_object_component
{
public:
    c_multiplayer_map_variant_bucket_data_component(void);
    virtual ~c_multiplayer_map_variant_bucket_data_component(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);
    c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count> get_controller_content_state(void) const;
    bool is_busy(void) const;
    long get_bucket_count(void) const;
    long get_bucket_map_id(long bucket_index) const;
    bool is_bucket_dlc(long bucket_index) const;
    wchar_t const * get_bucket_name(long bucket_index) const;
    wchar_t const * get_bucket_description(long bucket_index) const;
    unsigned long get_bucket_item_count(long bucket_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum e_state
    {
        _state_enumerate_tag_mvars = 0,
        _state_enumerate_mvar_files = 1,
        _state_enumerate_content_items = 2,
        k_state_count = 3,
    };

    struct s_bucket
    {
        s_bucket(e_map_id map_id_, wchar_t const * name_, wchar_t const * description_);
        s_bucket(e_map_id map_id_, wchar_t const * name_, wchar_t const * description_, bool is_dlc_);

        unsigned long get_total_count(void) const
        {
            return built_in_count + content_item_count;
        }

        e_map_id map_id;
        c_static_wchar_string<32> name;
        c_static_wchar_string<128> description;
        unsigned long built_in_count;
        unsigned long content_item_count;
        bool is_dlc;
    };

    static unsigned int const k_max_bucket_count = 50;

    class c_enumerate_mvar_file_async
    {
    public:
        static long const k_async_priority = 6;
        static long const k_async_category = 4;

        c_enumerate_mvar_file_async(c_cui_static_vector<s_bucket, k_max_bucket_count> * buckets);
        c_enumerate_mvar_file_async(c_enumerate_mvar_file_async const & other);
        ~c_enumerate_mvar_file_async(void);

        e_async_pending_bool update(s_file_reference * file_reference, c_synchronized_int32 * cancel);

    private:
        c_cui_static_vector<s_bucket, k_max_bucket_count> * m_buckets;
        c_load_map_variant_from_mvar_async m_load_task;
    };

    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_multiplayer_map_variant_bucket_data_component * data) :
            data(data)
        {
            assert_tag_debug_untracked_jul_11_2011(76, data);
        }

        bool operator()(s_content_enumeration_result const * enumeration_result);

        c_multiplayer_map_variant_bucket_data_component * data;
    };

    class c_content_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_content_change_listener(void);

        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

        void set_bucket_data(c_multiplayer_map_variant_bucket_data_component * bucket_data);

    private:
        c_multiplayer_map_variant_bucket_data_component * m_bucket_data;
    };

    static s_bucket * find_bucket_by_map_id(s_bucket * begin, s_bucket * end, e_map_id map_id);
    static bool compare_bucket_sort_by_name(void const * left, void const * right, void const * data);
    static void sort_buckets_by_name(s_bucket * begin, s_bucket * end);

    void add_default_buckets(void);
    void update_enumerate_tag_mvars(void);
    void update_enumerate_mvar_files(void);
    void update_enumerate_content_items(void);
    void on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    e_state m_state; // 0x38
    e_controller_index m_controller_index; // 0x3C
    e_controller_index m_enumerating_controller_index; // 0x40
    e_content_controller_state m_controller_content_state; // 0x44
    c_cui_static_vector<s_bucket, k_max_bucket_count> m_buckets; // 0x48
    struct
    {
        s_file_reference directory;
        c_typed_opaque_data<c_find_files_async<c_enumerate_mvar_file_async>, 114520, 8> task_data;
        __declspec(align(8)) c_synchronized_int32 cancel;
        c_async_task<e_async_completion> task;
    } m_mvar_file_enumeration; // 0x41F0
    c_ui_content_enumerator m_enumerator; // 0x20278
    c_content_change_listener m_content_change_listener; // 0x2028C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MULTIPLAYER_MAP_VARIANT_BUCKET_DATA_COMPONENT_H__
