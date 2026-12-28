#ifndef __FIREFIGHT_GAME_VARIANT_DATA_COMPONENT_H__
#define __FIREFIGHT_GAME_VARIANT_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_firefight_game_variant_data_component :
    public c_content_item_data_component_base
{
public:
    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_firefight_game_variant_data_component * data) :
            m_data(data)
        {
            assert_decomp(data, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/firefight_game_variant_data_component.h", 28);
        }

        bool operator()(s_content_enumeration_result const * enumeration_result);

        c_firefight_game_variant_data_component * m_data;
    };

    class c_content_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_content_change_listener(void);
        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        void set_data(c_firefight_game_variant_data_component * data);

    private:
        c_firefight_game_variant_data_component * m_data;
    };

    struct s_built_in_metadata
    {
        static unsigned int const k_max_name_length = 128;
        static unsigned int const k_max_description_length = 128;

        s_built_in_metadata(long definition_index, wchar_t const * name, wchar_t const * description);

        long m_definition_index;
        c_static_wchar_string<k_max_name_length> m_name;
        c_static_wchar_string<k_max_description_length> m_description;
    };

    struct s_item
    {
        enum e_type
        {
            _type_built_in = 0,
            _type_content_item = 1,
        };

        s_item(s_built_in_metadata const * built_in_metadata);
        s_item(s_content_enumeration_result const & enumeration_result);

        e_type m_type;
        union
        {
            s_built_in_metadata const * m_built_in_metadata;
            __declspec(align(8)) c_opaque_data<s_content_enumeration_result, 360, 8> m_enumeration_result;
        };
    };

    c_firefight_game_variant_data_component(void);
    virtual c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_controller_index(void) const;
    virtual bool is_busy(void) const;
    virtual long get_item_count(void) const;
    virtual bool get_default_game_variant(long item_index, c_game_variant * out_game_variant) const;
    virtual bool get_content_enumeration_result(long item_index, s_content_enumeration_result * out_enumeration_result) const;

    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index);
    c_enum<e_content_controller_state, char, 0, k_content_controller_state_count, s_default_enum_string_resolver> get_controller_content_state(void) const;
    bool is_item_built_in(long item_index) const;
    char const * get_item_modification_author_gamertag(long item_index) const;
    wchar_t const * get_item_name(long item_index) const;
    wchar_t const * get_item_description(long item_index) const;

protected:
    virtual void do_update(c_cui_update_context * context);

private:
    enum e_state
    {
        _state_enumerate_defaults = 0,
        _state_enumerate_content_items = 1,
    };

    static unsigned int const k_max_built_in_count = 32;
    static unsigned int const k_max_content_item_count = 100;
    static unsigned int const k_max_item_count = k_max_built_in_count + k_max_content_item_count;

    static long compare_items(s_item const * left, s_item const * right);
    static bool compare_items_sort(void const * left, void const * right, void const * user_data);
    static void sort_items(s_item * begin, s_item * end);

    void add_default_items(void);
    void update_enumerate_defaults(void);
    void update_enumerate_content_items(void);
    void restart_content_item_enumeration(void);
    bool on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    e_controller_index m_controller_index;
    e_state m_state;
    e_controller_index m_enumerated_controller_index;
    e_content_controller_state m_controller_content_state;
    c_cui_static_vector<s_built_in_metadata, k_max_built_in_count> m_built_in_metadatas;
    __declspec(align(8)) c_cui_static_vector<s_item, k_max_item_count> m_items;
    unsigned long m_items_alignment_tail;
    long m_default_item_count;
    c_ui_content_enumerator m_content_enumerator;
    c_content_change_listener m_content_change_listener;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __FIREFIGHT_GAME_VARIANT_DATA_COMPONENT_H__

