#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\content_item_data_component_base.cpp"

/* ---------- headers */

#include <xtl.h>

#include "omaha\interface\components\content_item_data_component_base.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\text\unicode.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

c_content_item_data_component_base::c_content_item_data_component_base(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_cui_object_component(description, property_table)
{
}

c_enum<e_controller_index, short, k_no_controller, k_any_controller> c_content_item_data_component_base::get_controller_index(void) const
{
    return k_no_controller;
}

bool c_content_item_data_component_base::is_busy(void) const
{
    return false;
}

long c_content_item_data_component_base::get_item_count(void) const
{
    return 0;
}

bool c_content_item_data_component_base::get_default_game_variant(long item_index, c_game_variant * out_game_variant) const
{
    return false;
}

bool c_content_item_data_component_base::get_default_map_variant(long item_index, c_map_variant * out_map_variant) const
{
    return false;
}

bool c_content_item_data_component_base::get_content_enumeration_result(long item_index, s_content_enumeration_result * out_result) const
{
    return false;
}

bool c_content_item_data_component_base::get_mvar_file_reference(long item_index, s_file_reference * out_file_reference) const
{
    return false;
}

bool c_content_item_data_component_base::get_mglo_file_reference(long item_index, s_file_reference * out_file_reference) const
{
    return false;
}

bool c_content_item_data_component_base::get_marketplace_offer_id(long item_index, unsigned __int64 * out_offer_id) const
{
    return false;
}

long content_item_platform_handle_compare(
    s_content_item_platform_handle const * left,
    s_content_item_platform_handle const * right)
{
    assert_tag_debug_untracked_jul_11_2011(98, left);
    assert_tag_debug_untracked_jul_11_2011(99, right);

    long result = 0;

    result = ustrncmp(
        left->content_data.get_const()->szDisplayName,
        right->content_data.get_const()->szDisplayName,
        128);

    return result;
}

long content_enumeration_result_compare(
    s_content_enumeration_result const * left,
    s_content_enumeration_result const * right)
{
    assert_tag_debug_untracked_jul_11_2011(117, left);
    assert_tag_debug_untracked_jul_11_2011(118, right);

    long result = content_item_platform_handle_compare(
        &left->platform_handle,
        &right->platform_handle);

    if (result == 0)
    {
        result = static_cast<long>(right->mini_metadata.timestamp - left->mini_metadata.timestamp);
    }

    return result;
}

/* ---------- private code */
