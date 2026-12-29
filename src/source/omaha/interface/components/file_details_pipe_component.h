#ifndef __FILE_DETAILS_PIPE_COMPONENT_H__
#define __FILE_DETAILS_PIPE_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\game\game_engine_list.h"
#include "omaha\game\game_options.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\components\input_event_component.h"
#include "omaha\interface\components\screen_pipe_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_input_event.h"
#include "omaha\saved_games\content\content_item_metadata.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_details_pipe_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_browser_pipe_component;

class c_file_details_pipe :
    public c_cui_screen_pipe
{
public:
    c_file_details_pipe(void);
    c_file_details_pipe(s_content_item_metadata const & metadata);

    void set_metadata(s_content_item_metadata const * metadata)
    {
        assert_tag_debug_untracked_jul_11_2011(52, metadata);
        m_metadata = *metadata;
    }

    c_cui_input_event * get_input_event(void)
    {
        return &m_input_event;
    }

    void set_input_event(c_cui_input_event const * input_event)
    {
        assert_tag_debug_untracked_jul_11_2011(56, input_event);
        m_input_event = *input_event;
    }

    c_cui_input_event * get_auxiliary_input_event(void)
    {
        return &m_auxiliary_input_event;
    }

    void set_auxiliary_input_event(c_cui_input_event const * auxiliary_input_event)
    {
        assert_tag_debug_untracked_jul_11_2011(64, auxiliary_input_event);
        m_auxiliary_input_event = *auxiliary_input_event;
    }

    long get_event_name(void) const
    {
        return m_event_name;
    }

    void set_event_name(long event_name)
    {
        m_event_name = event_name;
    }

    long get_auxiliary_event_name(void) const
    {
        return m_auxiliary_event_name;
    }

    void set_auxiliary_event_name(long auxiliary_event_name)
    {
        m_auxiliary_event_name = auxiliary_event_name;
    }

    long get_file_count(void) const
    {
        return m_file_count;
    }

    void set_file_count(long file_count)
    {
        m_file_count = file_count;
    }

    long get_file_index(void) const
    {
        return m_file_index;
    }

    void set_file_index(long file_index)
    {
        m_file_index = file_index;
    }

    bool is_busy(void) const
    {
        return m_busy;
    }

    void set_busy(bool busy)
    {
        m_busy = busy;
    }

    void set_corrupt(bool corrupt)
    {
        m_corrupt = corrupt;
    }

    bool is_corrupt(void) const
    {
        return m_corrupt;
    }

    unsigned long get_share_quota_slot_count(void) const
    {
        return m_share_quota_slot_count;
    }

    void set_share_quota_slot_count(unsigned long count)
    {
        m_share_quota_slot_count = count;
    }

    unsigned long get_share_file_count(void) const
    {
        return m_share_file_count;
    }

    void set_share_file_count(unsigned long count)
    {
        m_share_file_count = count;
    }

    unsigned long get_share_quota_byte_count(void) const
    {
        return m_share_quota_byte_count;
    }

    void set_share_quota_byte_count(unsigned long count)
    {
        m_share_quota_byte_count = count;
    }

    unsigned long get_share_byte_count(void) const
    {
        return m_share_byte_count;
    }

    void set_share_byte_count(unsigned long count)
    {
        m_share_byte_count = count;
    }

    bool is_built_in(void) const
    {
        return m_built_in;
    }

    void set_built_in(bool built_in)
    {
        m_built_in = built_in;
    }

    e_content_item_type get_type(void) const
    {
        return m_metadata.general.type;
    }

    e_content_item_category get_category(void) const
    {
        return content_item_metadata_get_category(&m_metadata);
    }

    unsigned long get_file_size(void) const
    {
        return m_metadata.general.file_size;
    }

    e_gui_game_mode get_activity(void) const
    {
        return m_metadata.general.gui_game_mode;
    }

    e_game_mode get_game_mode(void) const
    {
        return m_metadata.general.game_mode;
    }

    e_game_engine_type get_game_engine_type(void) const
    {
        return m_metadata.general.game_engine_type;
    }

    e_map_id get_map_id(void) const
    {
        return static_cast<e_map_id>(m_metadata.general.map_id);
    }

    unsigned __int64 get_creation_timestamp(void) const
    {
        return m_metadata.creation_history.timestamp;
    }

    unsigned __int64 get_creation_author_xuid(void) const
    {
        return m_metadata.creation_history.author_xuid;
    }

    char const * get_creation_author_gamertag(void) const
    {
        return m_metadata.creation_history.author_name;
    }

    bool get_creation_author_signed_into_live(void) const
    {
        return m_metadata.creation_history.author_flags.test(_content_item_author_signed_in_to_live_bit);
    }

    unsigned __int64 get_modification_timestamp(void) const
    {
        return m_metadata.modification_history.timestamp;
    }

    unsigned __int64 get_modification_author_xuid(void) const
    {
        return m_metadata.modification_history.author_xuid;
    }

    char const * get_modification_author_gamertag(void) const
    {
        return m_metadata.modification_history.author_name;
    }

    bool get_modification_author_signed_into_live(void) const
    {
        return m_metadata.modification_history.author_flags.test(_content_item_author_signed_in_to_live_bit);
    }

    wchar_t const * get_display_name(void) const
    {
        return m_metadata.display.name;
    }

    wchar_t const * get_display_description(void) const
    {
        return m_metadata.display.description;
    }

    bool get_film_seconds(unsigned long * out_film_seconds) const
    {
        assert_tag_debug_untracked_jul_11_2011(136, out_film_seconds);
        return get_category() == _content_item_category_film && (*out_film_seconds = m_metadata.film.length_seconds, true);
    }

    bool get_game_engine_icon_index(char * out_game_engine_icon_index) const
    {
        assert_tag_debug_untracked_jul_11_2011(145, out_game_engine_icon_index);
        return m_metadata.general.type == _content_item_type_game_variant && (*out_game_engine_icon_index = static_cast<char>(content_item_metadata_get_game_engine_icon_index(&m_metadata)), true);
    }

    bool get_campaign_id(e_campaign_id * out_campaign_id) const
    {
        assert_tag_debug_untracked_jul_11_2011(154, out_campaign_id);
        return m_metadata.general.game_mode == _game_mode_campaign && (*out_campaign_id = static_cast<e_campaign_id>(m_metadata.campaign.campaign_id), true);
    }

    bool get_campaign_metagame_scoring(e_campaign_metagame_scoring * out_campaign_metagame_scoring) const
    {
        assert_tag_debug_untracked_jul_11_2011(163, out_campaign_metagame_scoring);
        return m_metadata.general.game_mode == _game_mode_campaign && (*out_campaign_metagame_scoring = m_metadata.campaign.metagame_scoring, true);
    }

    bool get_campaign_insertion_point(short * out_campaign_insertion_point) const
    {
        assert_tag_debug_untracked_jul_11_2011(172, out_campaign_insertion_point);
        return m_metadata.general.game_mode == _game_mode_campaign && (*out_campaign_insertion_point = m_metadata.campaign.insertion_point, true);
    }

    bool get_difficulty_level(e_campaign_difficulty_level * out_difficulty_level) const;

private:
    c_content_item_metadata m_metadata;
    c_cui_input_event m_input_event;
    long m_event_name;
    c_cui_input_event m_auxiliary_input_event;
    long m_auxiliary_event_name;
    long m_file_count;
    long m_file_index;
    bool m_busy;
    bool m_corrupt;
    bool m_built_in;
    unsigned long m_share_quota_slot_count;
    unsigned long m_share_quota_file_count;
    unsigned long m_share_file_count;
    unsigned long m_share_quota_byte_count;
    unsigned long m_share_byte_count;
};

class c_file_details_pipe_component :
    public c_screen_pipe_component
{
public:
    c_file_details_pipe_component(void);
    c_file_details_pipe * get_pipe(void) const
    {
        return static_cast<c_file_details_pipe *>(c_screen_pipe_component::get_pipe());
    }

protected:
    c_file_details_pipe_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

private:
    virtual c_cui_screen_pipe * do_create_pipe(void);
};

class c_file_details_pipe_client_component :
    public c_screen_pipe_client_component
{
public:
    c_file_details_pipe * get_pipe(void) const
    {
        c_file_details_pipe_component * pipe_component = cui_dynamic_cast<c_file_details_pipe_component *>(get_pipe_component());
        return pipe_component != NULL ? pipe_component->get_pipe() : NULL;
    }

    bool get_file_count(long * out_file_count) const
    {
        assert_tag_debug_untracked_jul_11_2011(389, out_file_count);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_file_count = pipe->get_file_count(), true);
    }

    bool set_file_count(long file_count)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_file_count(file_count), true);
    }

    bool get_file_index(long * out_file_index) const
    {
        assert_tag_debug_untracked_jul_11_2011(405, out_file_index);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_file_index = pipe->get_file_index(), true);
    }

    bool set_file_index(long file_index)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_file_index(file_index), true);
    }

    bool is_busy(bool * out_busy) const
    {
        assert_tag_debug_untracked_jul_11_2011(421, out_busy);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_busy = pipe->is_busy(), true);
    }

    bool set_busy(bool busy)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_busy(busy), true);
    }

    bool is_corrupt(bool * out_corrupt) const
    {
        assert_tag_debug_untracked_jul_11_2011(437, out_corrupt);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_corrupt = pipe->is_corrupt(), true);
    }

    bool set_corrupt(bool corrupt)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_corrupt(corrupt), true);
    }

    bool is_built_in(bool * out_built_in) const
    {
        assert_tag_debug_untracked_jul_11_2011(453, out_built_in);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_built_in = pipe->is_built_in(), true);
    }

    bool set_built_in(bool built_in)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_built_in(built_in), true);
    }

    bool get_type(c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> * out_type) const
    {
        assert_tag_debug_untracked_jul_11_2011(469, out_type);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_type = pipe->get_type(), true);
    }

    bool get_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> * out_category) const
    {
        assert_tag_debug_untracked_jul_11_2011(478, out_category);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_category = pipe->get_category(), true);
    }

    bool get_file_size(unsigned long * out_file_size) const
    {
        assert_tag_debug_untracked_jul_11_2011(487, out_file_size);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_file_size = pipe->get_file_size(), true);
    }

    bool get_activity(c_enum<e_gui_game_mode, char, -1, 7> * out_activity) const
    {
        assert_tag_debug_untracked_jul_11_2011(496, out_activity);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_activity = pipe->get_activity(), true);
    }

    bool get_game_mode(c_enum<e_game_mode, char, 0, 6> * out_game_mode) const
    {
        assert_tag_debug_untracked_jul_11_2011(505, out_game_mode);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_game_mode = pipe->get_game_mode(), true);
    }

    bool get_game_engine_type(c_enum<e_game_engine_type, unsigned char, 0, 5, s_game_engine_type_string_resolver> * out_game_engine_type) const
    {
        assert_tag_debug_untracked_jul_11_2011(514, out_game_engine_type);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_game_engine_type = pipe->get_game_engine_type(), true);
    }

    bool get_map_id(long * out_map_id) const
    {
        assert_tag_debug_untracked_jul_11_2011(523, out_map_id);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_map_id = pipe->get_map_id(), true);
    }

    bool get_creation_timestamp(unsigned __int64 * out_creation_timestamp) const
    {
        assert_tag_debug_untracked_jul_11_2011(532, out_creation_timestamp);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_creation_timestamp = pipe->get_creation_timestamp(), true);
    }

    bool get_creation_author_xuid(unsigned __int64 * out_creation_author_xuid) const
    {
        assert_tag_debug_untracked_jul_11_2011(541, out_creation_author_xuid);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_creation_author_xuid = pipe->get_creation_author_xuid(), true);
    }

    char const * get_creation_author_gamertag(void) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL ? pipe->get_creation_author_gamertag() : NULL;
    }

    bool get_creation_author_signed_into_live(bool * out_creation_author_signed_into_live) const
    {
        assert_tag_debug_untracked_jul_11_2011(556, out_creation_author_signed_into_live);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_creation_author_signed_into_live = pipe->get_creation_author_signed_into_live(), true);
    }

    bool get_modification_timestamp(unsigned __int64 * out_modification_timestamp) const
    {
        assert_tag_debug_untracked_jul_11_2011(565, out_modification_timestamp);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_modification_timestamp = pipe->get_modification_timestamp(), true);
    }

    bool get_modification_author_xuid(unsigned __int64 * out_modification_author_xuid) const
    {
        assert_tag_debug_untracked_jul_11_2011(574, out_modification_author_xuid);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_modification_author_xuid = pipe->get_modification_author_xuid(), true);
    }

    char const * get_modification_author_gamertag(void) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL ? pipe->get_modification_author_gamertag() : NULL;
    }

    bool get_modification_author_signed_into_live(bool * out_modification_author_signed_into_live) const
    {
        assert_tag_debug_untracked_jul_11_2011(589, out_modification_author_signed_into_live);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_modification_author_signed_into_live = pipe->get_modification_author_signed_into_live(), true);
    }

    wchar_t const * get_display_name(void) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL ? pipe->get_display_name() : NULL;
    }

    wchar_t const * get_display_description(void) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL ? pipe->get_display_description() : NULL;
    }

    bool get_film_seconds(unsigned long * out_film_seconds) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && pipe->get_film_seconds(out_film_seconds);
    }

    bool get_game_engine_icon_index(char * out_game_engine_icon_index) const
    {
        assert_tag_debug_untracked_jul_11_2011(617, out_game_engine_icon_index);
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && pipe->get_game_engine_icon_index(out_game_engine_icon_index);
    }

    bool get_campaign_id(long * out_campaign_id) const
    {
        c_file_details_pipe * pipe = get_pipe();
        e_campaign_id campaign_id = _campaign_id_default;
        return pipe != NULL && pipe->get_campaign_id(&campaign_id) && (*out_campaign_id = campaign_id, true);
    }

    bool get_campaign_metagame_scoring(c_enum<e_campaign_metagame_scoring, char, 0, 3> * out_campaign_metagame_scoring) const
    {
        c_file_details_pipe * pipe = get_pipe();
        e_campaign_metagame_scoring metagame_scoring = _campaign_metagame_scoring_none;
        return pipe != NULL && pipe->get_campaign_metagame_scoring(&metagame_scoring) && (*out_campaign_metagame_scoring = metagame_scoring, true);
    }

    bool get_campaign_insertion_point(short * out_campaign_insertion_point) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && pipe->get_campaign_insertion_point(out_campaign_insertion_point);
    }

    bool get_difficulty_level(c_enum<e_campaign_difficulty_level, char, -1, 4> * out_difficulty_level) const
    {
        c_file_details_pipe * pipe = get_pipe();
        e_campaign_difficulty_level difficulty = static_cast<e_campaign_difficulty_level>(1);
        return pipe != NULL && pipe->get_difficulty_level(&difficulty) && (*out_difficulty_level = difficulty, true);
    }

    bool get_share_quota_slot_count(unsigned long * out_count) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_count = pipe->get_share_quota_slot_count(), true);
    }

    bool set_share_quota_slot_count(unsigned long count)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_share_quota_slot_count(count), true);
    }

    bool get_share_file_count(unsigned long * out_count) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_count = pipe->get_share_file_count(), true);
    }

    bool set_share_file_count(unsigned long count)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_share_file_count(count), true);
    }

    bool get_share_quota_byte_count(unsigned long * out_count) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_count = pipe->get_share_quota_byte_count(), true);
    }

    bool set_share_quota_byte_count(unsigned long count)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_share_quota_byte_count(count), true);
    }

    bool get_share_byte_count(unsigned long * out_count) const
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (*out_count = pipe->get_share_byte_count(), true);
    }

    bool set_share_byte_count(unsigned long count)
    {
        c_file_details_pipe * pipe = get_pipe();
        return pipe != NULL && (pipe->set_share_byte_count(count), true);
    }

protected:
    c_file_details_pipe_client_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);
};

class c_file_details_pipe_writer_component :
    public c_file_details_pipe_client_component
{
public:
    c_file_details_pipe_writer_component(void);

    c_input_event_component * get_input_event_component(void) const
    {
        return NULL;
    }

    bool set_input_event_component(c_input_event_component * input_event_component);

    c_input_event_component * get_auxiliary_input_event_component(void) const
    {
        return NULL;
    }

    bool set_auxiliary_input_event_component(c_input_event_component * auxiliary_input_event_component);

    c_enum<e_controller_index, short, -1, 255> get_controller_index(void) const
    {
        return m_controller_index;
    }

    void set_controller_index(c_enum<e_controller_index, short, -1, 255> controller_index)
    {
        m_controller_index = controller_index;
    }

    c_file_browser_pipe_component * get_file_browser_pipe_component(void) const
    {
        return m_file_browser_pipe_component;
    }

    void set_file_browser_pipe_component(c_file_browser_pipe_component * file_browser_pipe_component)
    {
        m_file_browser_pipe_component = file_browser_pipe_component;
    }

protected:
    c_file_details_pipe_writer_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    virtual void do_update(c_cui_update_context * update_context);

    e_controller_index m_controller_index;
    c_file_browser_pipe_component * m_file_browser_pipe_component;
};

class c_file_details_pipe_reader_component :
    public c_file_details_pipe_client_component
{
public:
    c_file_details_pipe_reader_component(void);

    c_input_event_component * get_input_event_component(void) const
    {
        return m_input_event_component.get_event_type() != _event_type_none ? const_cast<c_input_event_component *>(&m_input_event_component) : NULL;
    }

    c_input_event_component * get_auxiliary_input_event_component(void) const
    {
        return m_auxiliary_input_event_component.get_event_type() != _event_type_none ? const_cast<c_input_event_component *>(&m_auxiliary_input_event_component) : NULL;
    }

protected:
    c_file_details_pipe_reader_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    virtual void do_update(c_cui_update_context * update_context);

    c_input_event_component m_input_event_component;
    c_input_event_component m_auxiliary_input_event_component;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __FILE_DETAILS_PIPE_COMPONENT_H__
