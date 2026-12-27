#pragma once
#ifndef __ACTIVE_TRANSFER_DATA_COMPONENT_H__
#define __ACTIVE_TRANSFER_DATA_COMPONENT_H__

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\content\user_interface_transfer_enumerator.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\static_arrays.h"

/* ---------- constants */

/* ---------- definitions */

class c_active_transfer_data_component :
    public c_cui_object_component
{
public:
    typedef c_enum<e_controller_index, short, -1, 255> t_controller_index_enum;
    typedef c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> t_content_item_type_enum;
    typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_content_item_category_enum;
    typedef c_enum<e_game_engine_type, unsigned char, 0, k_game_engine_type_count, s_game_engine_type_string_resolver> t_game_engine_type_enum;
    typedef c_enum<e_campaign_metagame_scoring, char, _campaign_metagame_scoring_none, k_metagame_scoring_count> t_campaign_metagame_scoring_enum;
    typedef c_enum<e_campaign_difficulty_level, char, -1, k_campaign_difficulty_levels_count> t_campaign_difficulty_level_enum;
    typedef c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> t_transfer_type_enum;
    typedef c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> t_transfer_status_enum;

    c_active_transfer_data_component(void);
    c_active_transfer_data_component(c_active_transfer_data_component const & other);

    t_controller_index_enum get_controller_index(void) const
    {
        return t_controller_index_enum(m_transfer_enumerator.get_controller_index());
    }
    void set_controller_index(t_controller_index_enum controller_index)
    {
        m_transfer_enumerator.set_controller_index(controller_index);
    }
    bool is_busy(void) const
    {
        return m_transfer_enumerator.is_busy();
    }
    long get_item_count(void) const
    {
        return m_transfer_enumerator.get_transfers().size();
    }
    c_online_file_transfer const & get_item(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index];
    }
    t_content_item_type_enum get_item_type(long item_index) const
    {
        return t_content_item_type_enum(m_transfer_enumerator.get_transfers()[item_index].get_metadata_type());
    }
    t_content_item_category_enum get_item_category(long item_index) const
    {
        return t_content_item_category_enum(content_item_metadata_get_category(m_transfer_enumerator.get_transfers()[item_index].get_metadata_type()));
    }
    unsigned long get_item_file_size(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_metadata_file_size();
    }
    t_game_engine_type_enum get_item_game_engine_type(long item_index) const
    {
        return t_game_engine_type_enum(m_transfer_enumerator.get_transfers()[item_index].get_metadata_game_engine_type());
    }
    long get_item_map_id(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_metadata_map_id();
    }
    bool get_item_game_engine_icon_index(long item_index, char * out_game_engine_icon_index) const
    {
        assert_decomp(out_game_engine_icon_index, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 212);
        c_online_file_transfer const & transfer = m_transfer_enumerator.get_transfers()[item_index];
        c_content_item_metadata metadata;
        transfer.get_metadata(&metadata);
        return (metadata.general.type == _content_item_type_game_variant)
            ? (*out_game_engine_icon_index = static_cast<char>(content_item_metadata_get_game_engine_icon_index(&metadata)), 1)
            : 0;
    }
    unsigned __int64 get_item_creation_timestamp(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_creation_history_metadata()->timestamp;
    }
    unsigned __int64 get_item_creation_author_xuid(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_creation_history_metadata()->author_xuid;
    }
    char const * get_item_creation_author_gamertag(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_creation_history_metadata()->author_name;
    }
    bool get_item_creation_author_signed_into_live(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_creation_history_metadata()->author_flags.test(_content_item_author_signed_in_to_live_bit);
    }
    unsigned __int64 get_item_modification_timestamp(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_modification_history_metadata()->timestamp;
    }
    unsigned __int64 get_item_modification_author_xuid(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_modification_history_metadata()->author_xuid;
    }
    char const * get_item_modification_author_gamertag(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_modification_history_metadata()->author_name;
    }
    bool get_item_modification_author_signed_into_live(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_modification_history_metadata()->author_flags.test(_content_item_author_signed_in_to_live_bit);
    }
    wchar_t const * get_item_name(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_display_metadata()->name;
    }
    wchar_t const * get_item_description(long item_index) const
    {
        return m_transfer_enumerator.get_transfers()[item_index].get_display_metadata()->description;
    }
    bool get_item_film_seconds(long item_index, unsigned long * out_seconds) const
    {
        assert_decomp(out_seconds, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 116);
        c_online_file_transfer const & transfer = m_transfer_enumerator.get_transfers()[item_index];
        bool result = false;
        if (content_item_metadata_get_category(transfer.get_metadata_type()) == _content_item_category_film)
        {
            *out_seconds = transfer.get_film_metadata()->length_seconds;
            result = true;
        }
        return result;
    }
    bool get_item_campaign_id(long item_index, long * out_campaign_id) const
    {
        assert_decomp(out_campaign_id, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 134);
        c_online_file_transfer const & transfer = m_transfer_enumerator.get_transfers()[item_index];
        bool result = false;
        if (transfer.get_metadata_game_mode() == _game_mode_campaign)
        {
            *out_campaign_id = transfer.get_campaign_metadata()->campaign_id;
            result = true;
        }
        return result;
    }
    bool get_item_campaign_metagame_scoring(long item_index, t_campaign_metagame_scoring_enum * out_metagame_scoring) const
    {
        assert_decomp(out_metagame_scoring, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 152);
        c_online_file_transfer const & transfer = m_transfer_enumerator.get_transfers()[item_index];
        bool result = false;
        if (transfer.get_metadata_game_mode() == _game_mode_campaign)
        {
            *out_metagame_scoring = t_campaign_metagame_scoring_enum(transfer.get_campaign_metadata()->metagame_scoring);
            result = true;
        }
        return result;
    }
    bool get_item_campaign_insertion_point(long item_index, short * out_insertion_point) const
    {
        assert_decomp(out_insertion_point, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 170);
        c_online_file_transfer const & transfer = m_transfer_enumerator.get_transfers()[item_index];
        bool result = false;
        if (transfer.get_metadata_game_mode() == _game_mode_campaign)
        {
            *out_insertion_point = transfer.get_campaign_metadata()->insertion_point;
            result = true;
        }
        return result;
    }
    bool get_item_difficulty_level(long item_index, t_campaign_difficulty_level_enum * out_difficulty_level) const
    {
        assert_decomp(out_difficulty_level, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 188);
        c_online_file_transfer const & transfer = m_transfer_enumerator.get_transfers()[item_index];
        e_game_mode game_mode = transfer.get_metadata_game_mode();
        bool result = false;
        if (game_mode == _game_mode_campaign)
        {
            *out_difficulty_level = t_campaign_difficulty_level_enum(transfer.get_campaign_metadata()->difficulty);
            result = true;
        }
        else if (game_mode == _game_mode_survival)
        {
            *out_difficulty_level = t_campaign_difficulty_level_enum(transfer.get_firefight_metadata()->difficulty);
            result = true;
        }
        return result;
    }
    t_transfer_type_enum get_item_transfer_type(long item_index) const
    {
        return t_transfer_type_enum(m_transfer_enumerator.get_transfers()[item_index].get_type());
    }
    t_transfer_status_enum get_item_transfer_status(long item_index) const
    {
        return t_transfer_status_enum(m_transfer_enumerator.get_transfers()[item_index].get_status());
    }
    long get_item_transfer_progress(long item_index) const
    {
        return static_cast<long>(
            m_transfer_enumerator.get_transfers()[item_index].get_progress() * 100.0f +
            real_sgn(m_transfer_enumerator.get_transfers()[item_index].get_progress() * 100.0f) * 0.5f);
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    c_ui_transfer_enumerator m_transfer_enumerator; // 0x38
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_active_transfer_data_component ** out_active_transfer_data_component)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 229);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 230);
    assert_decomp(out_active_transfer_data_component, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 231);
    *out_active_transfer_data_component = cui_dynamic_cast<c_active_transfer_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_active_transfer_data_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/active_transfer_data_component.h", 242);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __ACTIVE_TRANSFER_DATA_COMPONENT_H__

