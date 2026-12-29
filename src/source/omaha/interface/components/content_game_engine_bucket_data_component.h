#ifndef __CONTENT_GAME_ENGINE_BUCKET_DATA_COMPONENT_H__
#define __CONTENT_GAME_ENGINE_BUCKET_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\content_item_filter_component.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_content_enumerator.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\saved_games\content\content.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_game_engine_bucket_data_component :
    public c_content_item_filter_component
{
public:
    struct s_on_enumerate_content
    {
        s_on_enumerate_content(c_content_game_engine_bucket_data_component * data) :
            m_data(data)
        {
            assert_decomp(
                data,
                "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_game_engine_bucket_data_component.h",
                26);
        }

        bool operator()(s_content_enumeration_result const * enumeration_result);

    private:
        c_content_game_engine_bucket_data_component * m_data;
    };

    struct s_bucket
    {
        s_bucket(e_game_engine_type game_engine_type);

        e_game_engine_type m_game_engine_type;
        unsigned long m_item_count;
    };

    class c_content_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_content_change_listener(void);
        virtual void handle_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
        virtual void handle_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

        void set_bucket_data(c_content_game_engine_bucket_data_component * bucket_data);

    private:
        c_content_game_engine_bucket_data_component * m_bucket_data;
    };

    c_content_game_engine_bucket_data_component(void);

    virtual c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> get_controller_index(void) const;
    virtual bool is_busy(void) const;

    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller, s_default_enum_string_resolver> controller_index);
    bool get_show_megalo(void) const;
    void set_show_megalo(bool show_megalo);
    bool get_show_forge(void) const;
    void set_show_forge(bool show_forge);
    bool get_show_firefight(void) const;
    void set_show_firefight(bool show_firefight);
    bool get_show_campaign(void) const;
    void set_show_campaign(bool show_campaign);
    c_enum<e_content_controller_state, char, _content_controller_state_none, k_content_controller_state_count, s_default_enum_string_resolver> get_controller_content_state(void) const;
    long get_bucket_count(void) const;
    c_enum<e_game_engine_type, unsigned char, _game_engine_type_none, k_game_engine_type_count, s_game_engine_type_string_resolver> get_bucket_game_engine_type(long bucket_index) const;
    unsigned long get_bucket_item_count(long bucket_index) const;

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    static unsigned int const k_max_bucket_count = 4;

    void initialize_buckets(void);
    s_bucket * find_bucket(e_game_engine_type game_engine_type);
    void on_enumerate_content(s_content_enumeration_result const & enumeration_result);
    void handle_content_addition(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);
    void handle_content_deletion(e_controller_index controller_index, s_content_enumeration_result const & enumeration_result);

    bool m_show_megalo;
    bool m_show_forge;
    bool m_show_firefight;
    bool m_show_campaign;
    e_controller_index m_controller_index;
    e_controller_index m_previous_controller_index;
    e_content_controller_state m_controller_content_state;
    c_cui_static_vector<s_bucket, k_max_bucket_count> m_buckets;
    c_ui_content_enumerator m_enumerator;
    c_content_change_listener m_content_change_listener;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __CONTENT_GAME_ENGINE_BUCKET_DATA_COMPONENT_H__

