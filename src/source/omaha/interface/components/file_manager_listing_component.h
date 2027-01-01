#ifndef __FILE_MANAGER_LISTING_COMPONENT_H__
#define __FILE_MANAGER_LISTING_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\online\files\online_file_transfer.h"
#include "omaha\saved_games\content\content_item_metadata.h"
#include "omaha\text\static_wchar_string.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

enum e_content_item_category;
enum e_content_item_type;
struct s_online_file_metadata;
struct s_online_file_tag;

class c_file_manager_listing_component :
    public c_cui_object_component
{
public:
    virtual unsigned __int64 get_owner_id(void) const = 0;
    virtual unsigned __int64 get_share_id(void) const = 0;
    virtual bool file_share_is_owned_by_current_user(void) const = 0;
    virtual long get_page_item_count(void) const = 0;
    virtual long get_page_count(void) const;
    enum e_enumeration_state
    {
        _enumeration_state_none = 0,
        _enumeration_state_in_progress,
        _enumeration_state_succeeded,
        _enumeration_state_failed,
        k_enumeration_state_count,
    };
    virtual c_enum<e_enumeration_state, unsigned char, 0, k_enumeration_state_count> get_enumeration_state(void) const = 0;
    virtual long get_item_count(void) const = 0;
    virtual bool get_item_is_new(long item_index) const = 0;
    virtual s_online_file_metadata const * get_item_metadata(long item_index) const = 0;

    long get_page_item_index(void) const
    {
        return m_item_count * get_page_item_count(); // offset +0x23C
    }

    long relative_index_to_absolute_index(long relative_index) const
    {
        long absolute_index = relative_index + get_page_item_index() + (get_page_index() > 0 ? -1 : 0);
        absolute_index = PIN(absolute_index, get_page_item_index(), get_page_item_index() + get_item_count() - 1);
        return absolute_index;
    }

    bool is_valid_absolute_index(long absolute_index) const
    {
        return absolute_index >= get_page_item_index() && absolute_index <= get_page_item_index() + get_item_count();
    }

    enum e_transfer_state
    {
        _transfer_state_empty = 0,
        _transfer_state_occupied,
        _transfer_state_busy,
        k_transfer_state_count,
    };
    struct s_file_share_transfer_status
    {
        s_online_file_transfer_types::e_type transfer_type;
        s_online_file_transfer_types::e_status transfer_status;
        float transfer_progress;
    };

    typedef c_enum<e_enumeration_state, unsigned char, 0, k_enumeration_state_count> t_enumeration_state_enum;
    typedef c_enum<e_transfer_state, unsigned char, 0, k_transfer_state_count> t_transfer_state_enum;
    typedef c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> t_content_item_category_enum;
    typedef c_enum<e_content_item_type, char, k_content_item_type_none, k_content_item_type_count> t_content_item_type_enum;
    typedef c_enum<s_online_file_transfer_types::e_type, char, s_online_file_transfer_types::_type_none, s_online_file_transfer_types::k_type_count> t_transfer_type_enum;
    typedef c_enum<s_online_file_transfer_types::e_status, char, s_online_file_transfer_types::_status_none, s_online_file_transfer_types::k_status_count> t_transfer_status_enum;

    virtual c_enum<e_transfer_state, unsigned char, 0, k_transfer_state_count> get_item_slot_type(long item_index) const = 0;
    virtual e_content_item_type get_item_type(long item_index) const = 0;
    virtual e_content_item_category get_item_file_category(long item_index) const = 0;
    virtual wchar_t const * get_item_name(long item_index) const = 0;
    virtual wchar_t const * get_item_description(long item_index) const = 0;
    virtual char const * get_item_authored_by(long item_index) const = 0;
    virtual char const * get_item_modified_by(long item_index) const = 0;
    virtual char const * get_item_recommended_by(long item_index) const = 0;
    virtual long get_item_bungie_rating(long item_index) const = 0;
    virtual long get_item_downloads(long item_index) const = 0;
    virtual long get_item_size(long item_index) const = 0;
    virtual long get_item_date(long item_index) const = 0;
    virtual long get_item_length(long item_index) const = 0;
    virtual long get_item_map_id(long item_index) const = 0;
    virtual bool is_item_tag_busy(long item_index) const = 0;
    virtual long get_item_tag_count(long item_index) const = 0;
    virtual s_online_file_tag const * get_item_tag(long item_index, long tag_index) const = 0;
    virtual t_transfer_type_enum get_item_transfer_type(long item_index) const = 0;
    virtual t_transfer_status_enum get_item_transfer_status(long item_index) const = 0;
    virtual float get_item_transfer_progress(long item_index) const = 0;

    wchar_t const * get_caption(void) const
    {
        return m_status_message.get_string();
    }

    c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> get_category(void) const
    {
        return c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count>(static_cast<e_content_item_category>(m_page_index)); // +0x238 is m_category in retail
    }

    void set_category(c_enum<e_content_item_category, char, k_content_item_category_none, k_content_item_category_count> category)
    {
        m_page_index = category;
    }

    long get_page_index(void) const
    {
        return m_item_count; // +0x23C is m_page_index in retail
    }

    void set_page_index(long page_index)
    {
        m_item_count = page_index; // +0x23C is m_page_index in retail
    }

protected:
    c_file_manager_listing_component(s_cui_component_description const * description, c_cui_object_property_table * property_table);

    c_static_wchar_string<256> m_status_message;
    long m_page_index;
    long m_item_count;
};

/* ---------- prototypes */

extern bool file_manager_listing_get_xuid_and_share_id(
    c_file_manager_listing_component const * listing,
    unsigned __int64 * out_xuid,
    unsigned __int64 * out_share_id);

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(s_cui_property_value const * property_value, c_file_manager_listing_component ** out_file_manager_listing)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_component.h", 152);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_component.h", 153);
    assert_decomp(out_file_manager_listing, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_component.h", 154);
    *out_file_manager_listing = cui_dynamic_cast<c_file_manager_listing_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(s_cui_property_value * property_value, c_file_manager_listing_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_component.h", 164);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __FILE_MANAGER_LISTING_COMPONENT_H__

