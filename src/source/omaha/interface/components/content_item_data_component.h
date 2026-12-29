#pragma once
#ifndef __CONTENT_ITEM_DATA_COMPONENT_H__
#define __CONTENT_ITEM_DATA_COMPONENT_H__

/* ---------- headers */

#include "omaha\input\controllers.h"
#include "omaha\interface\components\content_item_filter_component.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_mini_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_item_data_component :
    public c_content_item_filter_component
{
public:
    c_content_item_data_component(void);

    virtual c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index);
    c_enum<e_content_controller_state, char, _content_controller_state_invalid, k_content_controller_state_count, s_default_enum_string_resolver> get_controller_content_state(void) const;
    virtual bool is_busy(void) const;
    virtual long get_item_count(void) const;
    virtual bool get_content_enumeration_result(long item_index, s_content_enumeration_result * out_enumeration_result) const;

    c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count, s_default_enum_string_resolver> get_item_type(long item_index) const;
    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count, s_default_enum_string_resolver> get_item_category(long item_index) const;
    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> get_item_game_engine_type(long item_index) const;
    long get_item_map_id(long item_index) const;
    char get_item_game_engine_icon_index(long item_index) const;
    char const * get_item_modification_author_gamertag(long item_index) const;
    wchar_t const * get_item_name(long item_index) const;

    s_content_enumeration_result const * get_item(long item_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    enum
    {
        k_max_content_item_count = 100,
    };

    struct s_enumerate_function
    {
        s_enumerate_function(c_content_item_data_component * data);
        bool operator()(s_content_enumeration_result const * enumeration_result);

        c_content_item_data_component * m_data;
    };

    class c_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_change_listener(void);
        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

        void set_data(c_content_item_data_component * data);

    private:
        c_content_item_data_component * m_data;
    };

    typedef c_cui_static_vector<s_content_enumeration_result, 100> t_items;

    static bool compare_items_sort(void const * item_a, void const * item_b, void const * user_data);
    static void sort_items(s_content_enumeration_result * begin, s_content_enumeration_result * end);

    void restart_enumeration(void);
    bool on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    e_controller_index m_controller_index;                      // 0x4C
    e_controller_index m_enumerated_controller_index;           // 0x50
    e_content_controller_state m_controller_content_state;      // 0x54
    t_items m_items;                                            // 0x58
    __declspec(align(8)) c_ui_content_enumerator m_enumerator;  // 0x8D00
    c_change_listener m_change_listener;                        // 0x8D14
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_ITEM_DATA_COMPONENT_H__

