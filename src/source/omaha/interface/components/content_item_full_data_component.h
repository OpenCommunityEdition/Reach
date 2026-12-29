#ifndef __CONTENT_ITEM_FULL_DATA_COMPONENT_H__
#define __CONTENT_ITEM_FULL_DATA_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "baselib\synchronized_value_windows.h"
#include "foundation\threadlib\async\async.h"
#include "omaha\game\game_options.h"
#include "omaha\interface\content\user_interface_content.h"
#include "omaha\interface\content\user_interface_transfer_enumerator.h"
#include "omaha\interface\cui\cui_vector.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\saved_games\saved_game_file_tasks.h"
#include "omaha\interface\components\content_item_data_component_base.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\saved_games\content\content.h"
#include "omaha\saved_games\content\content_item_metadata.h"

/* ---------- constants */

/* ---------- definitions */

class c_content_item_data_component_base;

class c_content_item_full_data_component :
    public c_cui_object_component
{
public:
    struct s_item
    {
        unsigned long flags;
        bool metadata_valid;
        bool corrupt;
        unsigned char m_reserved[2];
        s_content_item_platform_handle platform_handle;
        c_content_item_metadata metadata;
        s_online_file_transfer_types::e_type transfer_type;
        s_online_file_transfer_types::e_status transfer_status;
        long transfer_progress;

        s_item(void);
        s_item(unsigned long timestamp, s_content_item_platform_handle const & handle);
    };

    long get_item_count(void) const
    {
        return m_content_item_data != NULL ? m_content_item_data->get_item_count() : 0;
    }

    s_item const * get_item(long item_index) const;

    c_content_item_full_data_component(void);
    virtual ~c_content_item_full_data_component(void);

    c_content_item_data_component_base * get_content_item_data(void) const
    {
        return m_content_item_data;
    }
    void set_content_item_data(c_content_item_data_component_base * content_item_data)
    {
        m_content_item_data = content_item_data;
    }

    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const
    {
        return m_transfer_enumerator.get_controller_index();
    }
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_transfer_enumerator.set_controller_index(controller_index);
    }

    bool is_busy(void) const
    {
        return m_content_item_data != NULL && m_content_item_data->is_busy();
    }

    bool is_item_metadata_valid(long item_index, bool * out_metadata_valid) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(184, out_metadata_valid);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_item const * item = get_item(item_index);
        return (item != NULL) ? (*out_metadata_valid = item->metadata_valid, 1) : 0;
    }

    bool is_item_corrupt(long item_index, bool * out_corrupt) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(193, out_corrupt);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_item const * item = get_item(item_index);
        return (item != NULL) ? (*out_corrupt = item->corrupt, 1) : 0;
    }

    bool get_item_file_size(long item_index, unsigned long * out_file_size) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(202, out_file_size);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL) ? (*out_file_size = metadata->general.file_size, 1) : 0;
    }

    bool get_item_creation_timestamp(long item_index, unsigned __int64 * out_creation_timestamp) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(211, out_creation_timestamp);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL) ? (*out_creation_timestamp = metadata->creation_history.timestamp, 1) : 0;
    }

    bool get_item_creation_author_xuid(long item_index, unsigned __int64 * out_creation_author_xuid) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(220, out_creation_author_xuid);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL) ? (*out_creation_author_xuid = metadata->creation_history.author_xuid, 1) : 0;
    }

    char const * get_item_creation_author_gamertag(long item_index) const
    {
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return metadata != NULL ? metadata->creation_history.author_name : NULL;
    }

    bool get_item_creation_author_signed_into_live(long item_index, bool * out_creation_author_signed_into_live) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(236, out_creation_author_signed_into_live);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL) ? (*out_creation_author_signed_into_live = metadata->creation_history.author_flags.test(_content_item_author_signed_in_to_live_bit), 1) : 0;
    }

    bool get_item_modification_timestamp(long item_index, unsigned __int64 * out_modification_timestamp) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(246, out_modification_timestamp);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL) ? (*out_modification_timestamp = metadata->modification_history.timestamp, 1) : 0;
    }

    bool get_item_modification_author_xuid(long item_index, unsigned __int64 * out_author_xuid) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(255, out_author_xuid);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL) ? (*out_author_xuid = metadata->modification_history.author_xuid, 1) : 0;
    }

    bool get_item_modification_author_signed_into_live(long item_index, bool * out_modification_author_signed_into_live) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(264, out_modification_author_signed_into_live);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL) ? (*out_modification_author_signed_into_live = metadata->modification_history.author_flags.test(_content_item_author_signed_in_to_live_bit), 1) : 0;
    }

    wchar_t const * get_item_description(long item_index) const
    {
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return metadata != NULL ? metadata->display.description : NULL;
    }

    bool get_item_film_seconds(long item_index, unsigned long * out_seconds) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(281, out_seconds);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL && content_item_metadata_get_category(metadata) == _content_item_category_film) ? (*out_seconds = metadata->film.length_seconds, 1) : 0;
    }

    bool get_item_campaign_id(long item_index, long * out_campaign_id) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(292, out_campaign_id);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL && metadata->general.game_mode == _game_mode_campaign) ? (*out_campaign_id = metadata->campaign.campaign_id, 1) : 0;
    }

    bool get_item_campaign_metagame_scoring(long item_index, c_enum<e_campaign_metagame_scoring, char, 0, 3> * out_metagame_scoring) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(303, out_metagame_scoring);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL && metadata->general.game_mode == _game_mode_campaign) ? (*out_metagame_scoring = c_enum<e_campaign_metagame_scoring, char, 0, 3>(metadata->campaign.metagame_scoring), 1) : 0;
    }

    bool get_item_campaign_insertion_point(long item_index, short * out_insertion_point) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(314, out_insertion_point);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        return (metadata != NULL && metadata->general.game_mode == _game_mode_campaign) ? (*out_insertion_point = metadata->campaign.insertion_point, 1) : 0;
    }

    bool get_item_difficulty_level(long item_index, c_enum<e_campaign_difficulty_level, char, -1, 4> * out_difficulty_level) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(325, out_difficulty_level);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_content_item_metadata const * metadata = get_item_metadata(item_index);
        bool result = false;
        if (metadata != NULL)
        {
            switch (static_cast<e_game_mode>(metadata->general.game_mode))
            {
            case _game_mode_campaign:
                *out_difficulty_level = c_enum<e_campaign_difficulty_level, char, -1, 4>(metadata->campaign.difficulty);
                result = true;
                break;
            case _game_mode_survival:
                *out_difficulty_level = c_enum<e_campaign_difficulty_level, char, -1, 4>(metadata->firefight.difficulty);
                result = true;
                break;
            default:
                break;
            }
        }
        return result;
    }

    bool get_item_transfer_type(long item_index, c_enum<s_online_file_transfer_types::e_type, char, -1, 2> * out_transfer_type) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(351, out_transfer_type);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_item const * item = get_item(item_index);
        return (item != NULL) ? (*out_transfer_type = item->transfer_type, 1) : 0;
    }

    bool get_item_transfer_status(long item_index, c_enum<s_online_file_transfer_types::e_status, char, -1, 7> * out_transfer_status) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(362, out_transfer_status);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_item const * item = get_item(item_index);
        return (item != NULL) ? (*out_transfer_status = item->transfer_status, 1) : 0;
    }

    bool get_item_transfer_progress(long item_index, long * out_transfer_progress) const
    {
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
        assert_tag_debug_untracked_jul_11_2011(373, out_transfer_progress);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
        s_item const * item = get_item(item_index);
        return (item != NULL) ? (*out_transfer_progress = item->transfer_progress, 1) : 0;
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    class c_change_listener :
        public c_ui_content_change_listener
    {
    public:
        c_change_listener(void);
        virtual void handle_metadata_change(
            e_controller_index controller_index,
            s_content_item_platform_handle const & platform_handle,
            s_content_item_metadata const & metadata);
        void set_data(c_content_item_full_data_component * data);

    private:
        c_content_item_full_data_component * m_data;
    };

    typedef c_content_open_close_item_async<c_saved_game_file_load_metadata_from_content_item_async> t_load_metadata_async;
    typedef c_cui_static_vector<s_item, 32> t_items;

    s_content_item_metadata const * get_item_metadata(long item_index) const
    {
        s_item const * item = get_item(item_index);
        return (item != NULL && item->metadata_valid) ? &item->metadata : NULL;
    }

    void update_new_range(void);
    void update_items(c_cui_update_context * update_context);
    void commit_new_range(void);
    void update_metadata(void);
    void update_transfers(void);
    void handle_metadata_change(
        e_controller_index controller_index,
        s_content_item_platform_handle const & platform_handle,
        s_content_item_metadata const & metadata);


protected:
    c_content_item_data_component_base * m_content_item_data;

    t_items m_items;
    long m_low_item_index;
    long m_high_item_index;
    mutable long m_new_low_item_index;
    mutable long m_new_high_item_index;
    s_content_item_platform_handle m_loading_item_handle;
    s_content_item_metadata m_loading_metadata;
    c_typed_opaque_data<t_load_metadata_async, 3600, 4> m_load_metadata_async;
    c_synchronized_int32 m_cancel;
    c_async_task<e_async_pending_bool> m_load_metadata_task;
    c_ui_transfer_enumerator m_transfer_enumerator;
    c_change_listener m_change_listener;
};

/* ---------- prototypes */

extern void cui_property_value_set(s_cui_property_value * property_value, c_content_item_full_data_component * value);
extern bool cui_property_value_get(s_cui_property_value const * property_value, c_content_item_full_data_component ** out_value);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_content_item_full_data_component ** out_content_item_full_data)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
    assert_tag_debug_untracked_jul_11_2011(394, property_value);
    assert_tag_debug_untracked_jul_11_2011(395, property_value->type == _cui_property_type_component_ptr);
    assert_tag_debug_untracked_jul_11_2011(396, out_content_item_full_data);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    *out_content_item_full_data = cui_dynamic_cast<c_content_item_full_data_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_content_item_full_data_component * content_item_full_data)
{
#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/content_item_full_data_component.h"
    assert_tag_debug_untracked_jul_11_2011(406, property_value);
#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = content_item_full_data;
}

#endif // __CONTENT_ITEM_FULL_DATA_COMPONENT_H__

