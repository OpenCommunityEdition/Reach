#ifndef __AUTOSAVE_QUEUE_DATA_COMPONENT_H__
#define __AUTOSAVE_QUEUE_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "baselib\synchronized_value_windows.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\async\async_helpers.h"
#include "omaha\interface\content\user_interface_transfer_enumerator.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\saved_games\autosave_queue.h"
#include "omaha\saved_games\autosave_queue_tasks.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/autosave_queue_data_component.h"

/* ---------- constants */

/* ---------- definitions */

struct s_autosave_queue_item;

class c_autosave_queue_data_component :
    public c_cui_object_component
{
public:
    struct s_item_transfer_info
    {
        c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> type;
        c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> status;
        long progress;
    };

    c_autosave_queue_data_component(void);
    virtual ~c_autosave_queue_data_component(void);

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const;
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index);

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_filter_content_item_category(void) const;
    void set_filter_content_item_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category);

    c_enum<e_game_mode, char, 0, 6> get_filter_game_mode(void) const;
    void set_filter_game_mode(c_enum<e_game_mode, char, 0, 6> game_mode);

    c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> get_filter_game_engine_type(void) const;
    void set_filter_game_engine_type(c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> game_engine_type);

    long get_filter_map_id(void) const;
    void set_filter_map_id(long map_id);

    char get_filter_megalo_category_index(void) const;
    void set_filter_megalo_category_index(char megalo_category_index);

    bool is_busy(void) const;
    long get_item_count(void) const;
    s_autosave_queue_item const * get_item(long item_index) const
    {
        assert_tag_debug_untracked_jul_11_2011(92, VALID_INDEX(item_index, m_item_count));
        return &m_items[item_index];
    }

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_item_category(long item_index) const;
    unsigned long get_item_file_size(long item_index) const;
    c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> get_item_game_engine_type(long item_index) const;
    long get_item_map_id(long item_index) const;
    unsigned __int64 get_item_creation_timestamp(long item_index) const;
    unsigned __int64 get_item_creation_author_xuid(long item_index) const;
    char const * get_item_creation_author_gamertag(long item_index) const;
    bool get_item_creation_author_signed_into_live(long item_index) const;
    unsigned __int64 get_item_modification_timestamp(long item_index) const;
    unsigned __int64 get_item_modification_author_xuid(long item_index) const;
    char const * get_item_modification_author_gamertag(long item_index) const;
    bool get_item_modification_author_signed_into_live(long item_index) const;
    wchar_t const * get_item_name(long item_index) const;
    wchar_t const * get_item_description(long item_index) const;
    bool get_item_film_seconds(long item_index, unsigned long * out_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(173, out_seconds);
        s_autosave_queue_item const * item = get_item(item_index);
        return content_item_metadata_get_category(item->metadata.general.type) == _content_item_category_film
            ? (*out_seconds = item->metadata.film.length_seconds, 1)
            : 0;
    }
    bool get_item_game_engine_icon_index(long item_index, char * out_game_engine_icon_index) const
    {
        assert_tag_debug_untracked_jul_11_2011(185, out_game_engine_icon_index);
        s_autosave_queue_item const * item = get_item(item_index);
        return item->metadata.general.type == _content_item_type_game_variant
            ? (*out_game_engine_icon_index = static_cast<char>(content_item_metadata_get_game_engine_icon_index(&item->metadata)), 1)
            : 0;
    }
    bool get_item_campaign_id(long item_index, long * out_campaign_id) const
    {
        assert_tag_debug_untracked_jul_11_2011(197, out_campaign_id);
        s_autosave_queue_item const * item = get_item(item_index);
        return item->metadata.general.game_mode == static_cast<e_game_mode>(1)
            ? (*out_campaign_id = item->metadata.campaign.campaign_id, 1)
            : 0;
    }
    bool get_item_campaign_metagame_scoring(long item_index, c_enum<e_campaign_metagame_scoring, char, 0, 3> * out_metagame_scoring) const
    {
        assert_tag_debug_untracked_jul_11_2011(232, out_metagame_scoring);
        s_autosave_queue_item const * item = get_item(item_index);
        return item->metadata.general.game_mode == static_cast<e_game_mode>(1)
            ? (*out_metagame_scoring = c_enum<e_campaign_metagame_scoring, char, 0, 3>(static_cast<e_campaign_metagame_scoring>(item->metadata.campaign.metagame_scoring)), 1)
            : 0;
    }
    bool get_item_campaign_insertion_point(long item_index, short * out_insertion_point) const
    {
        assert_tag_debug_untracked_jul_11_2011(245, out_insertion_point);
        s_autosave_queue_item const * item = get_item(item_index);
        return item->metadata.general.game_mode == static_cast<e_game_mode>(1)
            ? (*out_insertion_point = item->metadata.campaign.insertion_point, 1)
            : 0;
    }
    bool get_item_difficulty_level(long item_index, c_enum<e_campaign_difficulty_level, char, -1, 4> * out_difficulty_level) const
    {
        assert_tag_debug_untracked_jul_11_2011(209, out_difficulty_level);
        s_autosave_queue_item const * item = get_item(item_index);
        bool result = false;
        if (item->metadata.general.game_mode == static_cast<e_game_mode>(1))
        {
            *out_difficulty_level = c_enum<e_campaign_difficulty_level, char, -1, 4>(static_cast<e_campaign_difficulty_level>(item->metadata.campaign.difficulty));
            result = true;
        }
        else if (item->metadata.general.game_mode == static_cast<e_game_mode>(2))
        {
            *out_difficulty_level = c_enum<e_campaign_difficulty_level, char, -1, 4>(static_cast<e_campaign_difficulty_level>(item->metadata.firefight.difficulty));
            result = true;
        }
        return result;
    }
    c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> get_item_transfer_type(long item_index) const;
    c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> get_item_transfer_status(long item_index) const;
    long get_item_transfer_progress(long item_index) const;

protected:
    virtual void do_initialize(c_cui_update_context * update_context);
    virtual void do_update(c_cui_update_context * update_context);

private:
    bool filter_excludes(s_autosave_queue_item const * item) const;
    void filter_items(void);

    e_content_item_category m_filter_content_item_category; // 0x38
    e_game_mode m_filter_game_mode; // 0x3C
    e_game_engine_type m_filter_game_engine_type; // 0x40
    e_map_id m_filter_map_id; // 0x44
    char m_filter_megalo_category_index; // 0x48
    s_autosave_queue_item m_items[k_maximum_autosave_queue_items_per_type]; // 0x4C
    unsigned int m_enumerated_item_count; // 0x5F38
    c_synchronized_int32 m_cancel; // 0x5F3C
    c_typed_opaque_data<c_autosave_queue_enumerate_async, 2420, 4> m_enumerate; // 0x5F40
    c_async_task<e_async_completion> m_enumerate_task; // 0x68B8
    unsigned int m_item_count; // 0x68C8
    c_ui_transfer_enumerator m_transfer_enumerator; // 0x68D0
    c_cui_static_vector<s_item_transfer_info, k_maximum_autosave_queue_items_per_type> m_item_transfer_infos; // 0xEAD8
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_autosave_queue_data_component ** out_autosave_queue_data)
{
    assert_tag_debug_untracked_jul_11_2011(259, property_value);
    assert_tag_debug_untracked_jul_11_2011(260, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(261, out_autosave_queue_data);
    *out_autosave_queue_data = cui_dynamic_cast<c_autosave_queue_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_autosave_queue_data_component * value)
{
    assert_tag_debug_untracked_jul_11_2011(271, property_value);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __AUTOSAVE_QUEUE_DATA_COMPONENT_H__
