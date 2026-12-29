#ifndef __MEGALO_GAME_VARIANT_CATEGORY_BUCKET_DATA_COMPONENT_H__
#define __MEGALO_GAME_VARIANT_CATEGORY_BUCKET_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#ifndef __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#define __WRAPPED_ARRAYS_H_USE_FORWARD_SLASH__
#endif

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_variant.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\megalo_game_variant_tasks.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\tag_files\files.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_megalo_game_variant_category_bucket_data_component :
    public c_cui_object_component
{
public:
    c_megalo_game_variant_category_bucket_data_component(void);
    virtual ~c_megalo_game_variant_category_bucket_data_component(void);

    bool get_show_built_ins(void) const;
    void set_show_built_ins(bool show_built_ins);
    c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index);
    c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver> get_controller_content_state(void) const;
    bool is_busy(void) const;
    long get_bucket_count(void) const;
    char get_bucket_category_index(long bucket_index) const;
    char get_bucket_icon_index(long bucket_index) const;
    wchar_t const * get_bucket_name(long bucket_index) const;
    unsigned long get_bucket_item_count(long bucket_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum e_state
    {
        _state_enumerate_tag_mglos = 0,
        _state_enumerate_mglo_files = 1,
        _state_enumerate_content_items = 2,
    };

    class c_bucket
    {
    public:
        static c_bucket make_built_in(char category_index, char icon_index, wchar_t const * name);
        static c_bucket make_content(char category_index, char icon_index, wchar_t const * name, s_content_item_platform_handle const & content_item_platform_handle);

        char get_category_index(void) const;
        char get_icon_index(void) const;
        wchar_t const * get_name(void) const;
        void set_name(wchar_t const * name)
        {
            assert_decomp(name, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/megalo_game_variant_category_bucket_data_component.h", 46);
            m_name.set(name);
        }
        bool is_name_valid(void) const;
        void set_name_valid(bool name_valid);
        s_content_item_platform_handle const & get_content_item_platform_handle(void) const;
        unsigned long get_total_count(void) const;
        void increment_built_in_count(void);
        void increment_content_item_count(void);
        void decrement_content_item_count(void);
        void clear_content_item_count(void);

    private:
        c_bucket(
            char category_index,
            char icon_index,
            wchar_t const * name,
            bool name_valid,
            s_content_item_platform_handle const & content_item_platform_handle,
            unsigned long built_in_count,
            unsigned long content_item_count);

        char m_category_index;
        char m_icon_index;
        c_static_wchar_string<32> m_name;
        bool m_name_valid;
        s_content_item_platform_handle m_content_item_platform_handle;
        unsigned long m_built_in_count;
        unsigned long m_content_item_count;
    };

    class c_enumerate_mglo_file_async
    {
    public:
        static long const k_async_priority = 6;
        static long const k_async_category = 4;

        c_enumerate_mglo_file_async(c_cui_static_vector<c_bucket, 32> * buckets);
        c_enumerate_mglo_file_async(c_enumerate_mglo_file_async const & other) :
            m_buckets(other.m_buckets),
            m_load_task()
        {
        }
        ~c_enumerate_mglo_file_async(void);
        e_async_pending_bool update(s_file_reference * file_reference, c_synchronized_int32 * cancel);

    private:
        c_cui_static_vector<c_bucket, 32> * m_buckets;
        c_load_game_variant_from_mglo_async m_load_task;
    };

    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_megalo_game_variant_category_bucket_data_component * data) :
            m_bucket_data(data)
        {
            assert_decomp(data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/megalo_game_variant_category_bucket_data_component.h", 103);
        }

        bool operator()(s_content_enumeration_result const * enumeration_result);

        c_megalo_game_variant_category_bucket_data_component * m_bucket_data;
    };

    class c_content_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_content_change_listener(void);
        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        void set_bucket_data(c_megalo_game_variant_category_bucket_data_component * bucket_data);

    private:
        c_megalo_game_variant_category_bucket_data_component * m_bucket_data;
    };

    static bool compare_bucket_sort_by_name(void const * left, void const * right, void const * data);
    static void sort_buckets_by_name(c_bucket * begin, c_bucket * end);
    static c_bucket * find_bucket_by_category_index(c_bucket * begin, c_bucket * end, char category_index);

    void add_sandbox_bucket(void);
    void update_enumerate_tag_mglos(void);
    void update_enumerate_mglo_files(void);
    void update_enumerate_content_items(void);
    void on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    static unsigned int const k_max_bucket_count = 32;

    bool m_show_built_ins;
    e_state m_state;
    e_controller_index m_controller_index;
    e_controller_index m_enumerating_controller_index;
    e_content_controller_state m_controller_content_state;
    c_cui_static_vector<c_bucket, k_max_bucket_count> m_buckets;
    c_static_wchar_string<32> m_default_name;
    struct
    {
        __declspec(align(8)) c_typed_opaque_data<c_find_files_async<c_enumerate_mglo_file_async>, 151088, 8> task;
        __declspec(align(8)) s_file_reference directory_reference;
        c_synchronized_int32 cancel;
        c_async_task<e_async_completion> async_task;
    } m_mglo_file_enumeration;
    long m_built_in_bucket_count;
    c_ui_content_enumerator m_enumerator;
    c_content_change_listener m_content_change_listener;
    struct
    {
        c_typed_opaque_data<c_content_open_close_item_async<c_saved_game_file_load_buffer_from_content_item_async>, 3612, 4> task;
        s_content_item_platform_handle platform_handle;
        s_blffile_game_variant blf_file;
        c_synchronized_int32 cancel;
        c_async_task<e_async_pending_bool> async_task;
    } m_mglo_loading;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MEGALO_GAME_VARIANT_CATEGORY_BUCKET_DATA_COMPONENT_H__

