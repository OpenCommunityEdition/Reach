#ifndef __FILE_MANAGER_LISTING_READER_COMPONENT_H__
#define __FILE_MANAGER_LISTING_READER_COMPONENT_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "interfacelib\list_item_selectable_list_data_base.h"
#include "omaha\interface\components\file_manager_listing_component.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\interface\cui\cui_property_editor.h"
#include "omaha\interface\cui\properties\cui_string_id_property.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_file_manager_listing_reader_component :
    public c_list_item_selectable_list_data_base
{
public:
    c_file_manager_listing_reader_component(void);
    c_file_manager_listing_reader_component(c_file_manager_listing_reader_component const & other);

    virtual long get_element_selectable(long element_index) const;

    c_cui_component * get_file_manager_component(void) const;
    void set_file_manager_component(c_cui_component * component);

    wchar_t const * get_caption(void) const;
    c_cui_string_id get_category_name(void) const;
    c_file_manager_listing_component::t_enumeration_state_enum get_enumeration_state(void) const;
    bool is_busy(void) const;
    bool is_failed(void) const;
    bool is_my_file_share(void) const;

    void page_forward(void);
    void page_back(void);
    bool can_page_forward(void) const;
    bool can_page_back(void) const;

    long get_item_index_offset(void) const;
    long get_display_page_index(void) const;
    long get_page_count(void) const;
    long get_item_count(void) const;

    bool is_item_new(long item_index) const;
    bool is_item_busy(long item_index) const;
    bool is_item_forward(long item_index) const;
    bool is_item_back(long item_index) const;
    bool is_item_listing(long item_index) const;

    c_file_manager_listing_component::t_transfer_state_enum get_item_slot_type(long item_index) const;
    c_file_manager_listing_component::t_content_item_category_enum get_item_file_category(long item_index) const;
    c_file_manager_listing_component::t_content_item_type_enum get_item_file_type(long item_index) const;
    c_cui_string_id get_item_action(long item_index) const;
    wchar_t const * get_item_name(long item_index) const;
    wchar_t const * get_item_description(long item_index) const;
    bool is_item_description_blank(long item_index) const;
    char const * get_item_authored_by(long item_index) const;
    char const * get_item_modified_by(long item_index) const;
    char const * get_item_recommended_by(long item_index) const;
    long get_item_size(long item_index) const;
    long get_item_date(long item_index) const;
    long get_item_length(long item_index) const;
    long get_item_map_id(long item_index) const;
    char get_item_game_engine_icon_index(long item_index) const;
    long get_item_bungie_rating(long item_index) const;
    long get_item_downloads(long item_index) const;

    bool is_item_transferring(long item_index) const;
    bool is_item_transfer_type_upload(long item_index) const;
    c_file_manager_listing_component::t_transfer_type_enum get_item_transfer_type(long item_index) const;
    c_file_manager_listing_component::t_transfer_status_enum get_item_transfer_status(long item_index) const;
    long get_item_transfer_progress(long item_index) const;

private:
    c_file_manager_listing_component * m_file_manager_component;
    c_static_wchar_string<256> m_status_message;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

inline bool cui_property_value_get(
    s_cui_property_value const * property_value,
    c_file_manager_listing_reader_component ** out_file_manager_listing_reader)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 91);
    assert_decomp(property_value->type == _cui_property_type_component_ptr, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 92);
    assert_decomp(out_file_manager_listing_reader, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 93);
    *out_file_manager_listing_reader = cui_dynamic_cast<c_file_manager_listing_reader_component *>(property_value->component_ptr_value);
    return true;
}

inline void cui_property_value_set(
    s_cui_property_value * property_value,
    c_file_manager_listing_reader_component * value)
{
    assert_decomp(property_value, "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface/components/file_manager_listing_reader_component.h", 103);
    property_value->type = _cui_property_type_component_ptr;
    property_value->component_ptr_value = value;
}

#endif // __FILE_MANAGER_LISTING_READER_COMPONENT_H__


