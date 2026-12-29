#ifndef __MULTIPLAYER_MAP_VARIANT_DATA_COMPONENT_H__
#define __MULTIPLAYER_MAP_VARIANT_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\components\content_item_data_component_base.h"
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
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/multiplayer_map_variant_data_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_map_variant;

class c_multiplayer_map_variant_data_component :
    public c_content_item_data_component_base
{
public:
    c_multiplayer_map_variant_data_component(void);
    virtual ~c_multiplayer_map_variant_data_component(void);

    virtual c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_controller_index(void) const;
    virtual bool is_busy(void) const;
    virtual long get_item_count(void) const;
    virtual bool get_default_map_variant(long item_index, c_map_variant * out_map_variant) const;
    virtual bool get_content_enumeration_result(long item_index, s_content_enumeration_result * out_enumeration_result) const;
    virtual bool get_mvar_file_reference(long item_index, s_file_reference * out_file_reference) const;
    virtual bool get_marketplace_offer_id(long item_index, unsigned __int64 * out_marketplace_offer_id) const;

    long get_filter_map_id(void) const;
    void set_filter_map_id(long filter_map_id);
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index);
    c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver> get_controller_content_state(void) const;

    bool is_item_built_in(long item_index) const;
    bool is_item_dlc(long item_index) const;
    long get_item_map_id(long item_index) const;
    char const * get_item_modification_author_gamertag(long item_index) const;
    wchar_t const * get_item_name(long item_index) const;
    wchar_t const * get_item_description(long item_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum e_state
    {
        _state_enumerate_defaults = 0,
        _state_enumerate_tag_mvars = 1,
        _state_enumerate_mvar_files = 2,
        _state_enumerate_content_items = 3,
        k_state_count = 4,
    };

    class c_item
    {
    public:
        enum e_type
        {
            _type_default = 0,
            _type_tag_mvar = 1,
            _type_mvar_file = 2,
            _type_dlc = 3,
            _type_content_item = 4,
            k_type_count = 5,
        };

        struct s_default
        {
            e_map_id map_id;
            s_static_wchar_string<32> name;
            s_static_wchar_string<128> description;
        };

        struct s_tag_mvar
        {
            long definition_index;
            e_map_id map_id;
            s_static_wchar_string<32> name;
            s_static_wchar_string<128> description;
        };

        struct s_mvar_file
        {
            static unsigned int const k_max_filename_length = 36;

            s_static_string<k_max_filename_length> filename;
            e_map_id map_id;
            s_static_wchar_string<32> name;
            s_static_wchar_string<128> description;
        };

        struct s_dlc
        {
            unsigned __int64 marketplace_offer_id;
            e_map_id map_id;
            s_static_wchar_string<32> name;
            s_static_wchar_string<128> description;
        };

        c_item(e_map_id map_id, wchar_t const * name, wchar_t const * description);
        c_item(long definition_index, e_map_id map_id, wchar_t const * name, wchar_t const * description);
        c_item(char const * filename, e_map_id map_id, wchar_t const * name, wchar_t const * description);
        c_item(unsigned __int64 marketplace_offer_id, e_map_id map_id, wchar_t const * name, wchar_t const * description);
        c_item(s_content_enumeration_result const & enumeration_result);

        e_type get_type(void) const;
        bool is_default(void) const;
        bool is_tag_mvar(void) const;
        bool is_mvar_file(void) const;
        bool is_dlc(void) const;
        bool is_content_item(void) const;
        bool is_built_in(void) const;

        long get_definition_index(void) const;
        unsigned __int64 get_marketplace_offer_id(void) const;
        s_content_enumeration_result const & get_content_enumeration_result(void) const;

        e_map_id get_map_id(void) const;
        wchar_t const * get_name(void) const;
        wchar_t const * get_description(void) const;
        void get_file_reference(s_file_reference * out_file_reference) const;

    private:
        e_type m_type;
        __declspec(align(8)) union
        {
            s_default m_default;
            s_tag_mvar m_tag_mvar;
            s_mvar_file m_mvar_file;
            s_dlc m_dlc;
            c_opaque_data<s_content_enumeration_result, 360, 8> m_enumeration_result;
        };
    };

    class c_enumerate_mvar_file_async
    {
    public:
        static long const k_async_priority = 6;
        static long const k_async_category = 4;

        c_enumerate_mvar_file_async(c_multiplayer_map_variant_data_component * data);
        c_enumerate_mvar_file_async(c_enumerate_mvar_file_async const & other);
        ~c_enumerate_mvar_file_async(void);

        e_async_pending_bool update(s_file_reference * file_reference, c_synchronized_int32 * cancel);

    private:
        c_multiplayer_map_variant_data_component * m_data;
        c_load_map_variant_from_mvar_async m_load_task;
    };

    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_multiplayer_map_variant_data_component * data);

        bool operator()(s_content_enumeration_result const * enumeration_result);

        c_multiplayer_map_variant_data_component * data;
    };

    class c_content_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_content_change_listener(void);

        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

        void set_data(c_multiplayer_map_variant_data_component * data);

    private:
        c_multiplayer_map_variant_data_component * m_data;
    };

    static unsigned int const k_max_built_in_count = 50;
    static unsigned int const k_max_content_item_count = 100;
    static unsigned int const k_max_item_count = k_max_built_in_count + k_max_content_item_count;

    static long compare_items(c_item const & left, c_item const & right);
    static bool compare_items_sort(void const * left, void const * right, void const * data);
    static void sort_items(c_item * begin, c_item * end);

    void add_default_items(void);
    void update_enumerate_defaults(void);
    void update_enumerate_tag_mvars(void);
    void update_enumerate_mvar_files(void);
    void update_enumerate_content_items(void);
    void restart_content_item_enumeration(void);
    bool on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    long m_filter_map_id; // 0x38
    e_controller_index m_controller_index; // 0x3C
    e_state m_state; // 0x40
    e_controller_index m_enumerating_controller_index; // 0x44
    e_content_controller_state m_controller_content_state; // 0x48
    __declspec(align(8)) c_cui_static_vector<c_item, k_max_item_count> m_items; // 0x50
    __declspec(align(8)) unsigned int m_built_in_item_count; // 0xD7F8
    __declspec(align(8)) struct
    {
        s_file_reference directory;
        c_typed_opaque_data<c_find_files_async<c_enumerate_mvar_file_async>, 114520, 8> task_data;
        __declspec(align(8)) c_synchronized_int32 cancel;
        c_async_task<e_async_completion> task;
    } m_mvar_file_enumeration; // 0xD800
    c_ui_content_enumerator m_enumerator; // 0x29888
    c_content_change_listener m_content_change_listener; // 0x2989C
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline c_multiplayer_map_variant_data_component::c_item::e_type c_multiplayer_map_variant_data_component::c_item::get_type(void) const
{
    return m_type;
}

inline bool c_multiplayer_map_variant_data_component::c_item::is_default(void) const
{
    return m_type == _type_default;
}

inline bool c_multiplayer_map_variant_data_component::c_item::is_tag_mvar(void) const
{
    return m_type == _type_tag_mvar;
}

inline bool c_multiplayer_map_variant_data_component::c_item::is_mvar_file(void) const
{
    return m_type == _type_mvar_file;
}

inline bool c_multiplayer_map_variant_data_component::c_item::is_dlc(void) const
{
    return m_type == _type_dlc;
}

inline bool c_multiplayer_map_variant_data_component::c_item::is_content_item(void) const
{
    return m_type == _type_content_item;
}

inline bool c_multiplayer_map_variant_data_component::c_item::is_built_in(void) const
{
    return is_default() || is_tag_mvar() || is_mvar_file();
}

inline long c_multiplayer_map_variant_data_component::c_item::get_definition_index(void) const
{
    assert_tag_debug_untracked_jul_11_2011(118, is_tag_mvar());
    return m_tag_mvar.definition_index;
}

inline unsigned __int64 c_multiplayer_map_variant_data_component::c_item::get_marketplace_offer_id(void) const
{
    assert_tag_debug_untracked_jul_11_2011(122, is_dlc());
    return m_dlc.marketplace_offer_id;
}

inline s_content_enumeration_result const & c_multiplayer_map_variant_data_component::c_item::get_content_enumeration_result(void) const
{
    assert_tag_debug_untracked_jul_11_2011(124, is_content_item());
    return *m_enumeration_result.get_const();
}

inline c_multiplayer_map_variant_data_component::c_enumerate_mvar_file_async::c_enumerate_mvar_file_async(
    c_multiplayer_map_variant_data_component * data) :
    m_data(data),
    m_load_task()
{
    assert_tag_debug_untracked_jul_11_2011(150, data);
}

inline c_multiplayer_map_variant_data_component::c_enumerate_mvar_file_async::c_enumerate_mvar_file_async(
    c_enumerate_mvar_file_async const & other) :
    m_data(other.m_data),
    m_load_task()
{
}

inline c_multiplayer_map_variant_data_component::c_enumerate_mvar_file_async::~c_enumerate_mvar_file_async(void)
{
}

inline c_multiplayer_map_variant_data_component::s_on_enumerate_content::s_on_enumerate_content(
    c_multiplayer_map_variant_data_component * data) :
    data(data)
{
    assert_tag_debug_untracked_jul_11_2011(169, data);
}

inline c_multiplayer_map_variant_data_component::c_content_change_listener::c_content_change_listener(void) :
    c_ui_content_change_listener(),
    m_data(NULL)
{
}

inline void c_multiplayer_map_variant_data_component::c_content_change_listener::set_data(
    c_multiplayer_map_variant_data_component * data)
{
    m_data = data;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __MULTIPLAYER_MAP_VARIANT_DATA_COMPONENT_H__

