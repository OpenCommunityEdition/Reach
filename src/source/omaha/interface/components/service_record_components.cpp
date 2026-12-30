/* ---------- headers */

#include "omaha\interface\components\service_record_components.h"

#include <string.h>
#include <time.h>

#include "blamlib\player_grades.h"
#include "foundation\baselib\algorithms\qsort.h"
#include "interfacelib\cui_global_enum_tables.h"
#include "omaha\game\player_rewards\player_commendation_definitions.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\interface\cui\cui_component_description.h"
#include "omaha\interface\cui\cui_service_record.h"
#include "omaha\interface\cui\properties\cui_bool_property.h"
#include "omaha\interface\cui\properties\cui_const_char_ptr_property.h"
#include "omaha\interface\cui\properties\cui_const_wchar_ptr_property.h"
#include "omaha\interface\cui\properties\cui_long_property.h"
#include "omaha\interface\cui\properties\cui_player_configuration_ptr_property.h"
#include "omaha\interface\cui\properties\cui_qword_property.h"
#include "omaha\interface\cui\properties\cui_real_property.h"
#include "omaha\interface\user_interface_memory.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\networking\session\network_session_parameter_types.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\interface\\components\\service_record_components.cpp"

/* ---------- constants */

enum
{
    k_cui_service_record_component_category = 9,
    k_string_id_difficulty_normal = 0x0008005C,
    k_string_id_difficulty_heroic = 0x0008005D,
    k_string_id_difficulty_legendary = 0x0008005E
};

/* ---------- definitions */

template<>
s_player_appearance const * c_opaque_data<s_player_appearance, 40, 4>::get_const(void) const
{
    s_player_appearance const * result = reinterpret_cast<s_player_appearance const *>((reinterpret_cast<unsigned long>(m_storage) + (__alignof(s_player_appearance) - 1)) & ~(__alignof(s_player_appearance) - 1));
    return result;
}

/* ---------- prototypes */

static bool compare_commendation_stats_sort(void const * a, void const * b, void const * context);
#define ROUND_REAL_TO_LONG(value) static_cast<long>((value) + real_sgn(value) * 0.5f)
static s_commendation_definition const * try_get_commendation_definition(s_commendation_globals_definition const * globals, long index);

/* ---------- globals */

s_cui_component_description const c_cui_class_component_description<c_service_record_pipe_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_component>::get()),
    k_cui_service_record_pipe_component_id,
    k_cui_service_record_component_category,
    cui_component_create<c_service_record_pipe_component>,
    cui_component_clone<c_service_record_pipe_component>,
    cui_component_destroy
};

c_cui_object_property_table c_cui_class_property_table<c_service_record_pipe_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_component>::get_instance(),
    0,
    0);

s_cui_component_description const c_cui_class_component_description<c_service_record_pipe_writer_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_cui_service_record_pipe_writer_component_id,
    k_cui_service_record_component_category,
    cui_component_create<c_service_record_pipe_writer_component>,
    cui_component_clone<c_service_record_pipe_writer_component>,
    cui_component_destroy
};

static s_cui_object_property_table_entry g_service_record_pipe_writer_component_properties[] =
{
    {
        { 0x000E06BC, _cui_property_type_qword, 3, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_pipe_writer_component, unsigned __int64, &c_service_record_pipe_writer_component::get_xuid>,
        cui_try_set_scalar_property_by_value<c_service_record_pipe_writer_component, unsigned __int64, &c_service_record_pipe_writer_component::set_xuid>,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_service_record_pipe_writer_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_service_record_pipe_writer_component_properties,
    NUMBEROF(g_service_record_pipe_writer_component_properties));

s_cui_component_description const c_cui_class_component_description<c_service_record_data_component>::g_instance =
{
    const_cast<s_cui_component_description *>(c_cui_class_component_description<c_screen_pipe_client_component>::get()),
    k_cui_service_record_data_component_id,
    k_cui_service_record_component_category,
    cui_component_create<c_service_record_data_component>,
    cui_component_clone<c_service_record_data_component>,
    cui_component_destroy
};

static c_cui_long_property_enum_table::s_entry const g_download_status_enum_entries[] =
{
    { _http_download_status_none, -1 },
    { _http_download_status_pending, -1 },
    { _http_download_status_succeeded, -1 },
    { _http_download_status_failed, -1 },
    { _http_download_status_failed_file_not_found, -1 }
};

c_cui_long_property_enum_table g_download_status_enum_table(
    g_download_status_enum_entries,
    NUMBEROF(g_download_status_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_service_record_campaign_difficulty_enum_entries[] =
{
    { _service_record_campaign_difficulty_normal, k_string_id_difficulty_normal },
    { _service_record_campaign_difficulty_heroic, k_string_id_difficulty_heroic },
    { _service_record_campaign_difficulty_legendary, k_string_id_difficulty_legendary }
};

c_cui_long_property_enum_table g_service_record_campaign_difficulty_enum_table(
    g_service_record_campaign_difficulty_enum_entries,
    NUMBEROF(g_service_record_campaign_difficulty_enum_entries));

static c_cui_long_property_enum_table::s_entry const g_service_record_firefight_difficulty_enum_entries[] =
{
    { _service_record_firefight_difficulty_normal, k_string_id_difficulty_normal },
    { _service_record_firefight_difficulty_heroic, k_string_id_difficulty_heroic },
    { _service_record_firefight_difficulty_legendary, k_string_id_difficulty_legendary }
};

c_cui_long_property_enum_table g_service_record_firefight_difficulty_enum_table(
    g_service_record_firefight_difficulty_enum_entries,
    NUMBEROF(g_service_record_firefight_difficulty_enum_entries));

static s_cui_object_property_table_entry g_service_record_data_component_properties[] =
{
    {
        { 0x000E01EF, _cui_property_type_long, 2, &g_download_status_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, c_enum<e_download_status, char, 0, 5, s_default_enum_string_resolver>, &c_service_record_data_component::get_download_status>,
        0,
    },
    {
        { 0x000E0675, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, bool, &c_service_record_data_component::get_service_record_data_valid>,
        0,
    },
    {
        { 0x000E04CF, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, wchar_t const *, &c_service_record_data_component::get_player_name>,
        0,
    },
    {
        { 0x000E04CF, _cui_property_type_const_wchar_ptr, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, wchar_t const *, &c_service_record_data_component::get_player_name>,
        0,
    },
    {
        { 0x000E049D, _cui_property_type_player_configuration_ptr, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, s_player_configuration const *, &c_service_record_data_component::get_player_configuration>,
        0,
    },
    {
        { 0x000E0097, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, bool, &c_service_record_data_component::get_campaign_stats_valid>,
        0,
    },
    {
        { 0x000E0099, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, unsigned long, &c_service_record_data_component::try_get_structure_member<s_service_record_campaign_summary_stats, &c_service_record_data_component::get_campaign_summary_stats, unsigned long, 0>>,
        0,
    },
    {
        { 0x000E009A, _cui_property_type_long, 2, &g_campaign_progress_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver>, &c_service_record_data_component::get_campaign_summary_progress>,
        0,
    },
    {
        { 0x000E009C, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_campaign_summary_stats, &c_service_record_data_component::get_campaign_summary_stats, long, 8>>,
        0,
    },
    {
        { 0x000E009D, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_campaign_summary_stats, &c_service_record_data_component::get_campaign_summary_stats, long, 12>>,
        0,
    },
    {
        { 0x000E009B, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, unsigned long, &c_service_record_data_component::try_get_structure_member<s_service_record_campaign_summary_stats, &c_service_record_data_component::get_campaign_summary_stats, unsigned long, 16>>,
        0,
    },
    {
        { 0x000E006F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_difficulty_stats_count>,
        0,
    },
    {
        { 0x000E0071, _cui_property_type_long, 2, &g_service_record_campaign_difficulty_enum_table },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_difficulty_stats_count>,
        cui_get_array_property_element_by_return_value<c_service_record_data_component, c_enum<e_service_record_campaign_difficulty, char, 0, 3, s_default_enum_string_resolver>, &c_service_record_data_component::get_campaign_difficulty_stats_count, &c_service_record_data_component::get_campaign_difficulty_difficulty>,
        0,
    },
    {
        { 0x000E006E, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_campaign_difficulty_stats, &c_service_record_data_component::get_campaign_difficulty_stats, long, 0>>,
        0,
    },
    {
        { 0x000E0075, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_campaign_difficulty_stats, &c_service_record_data_component::get_campaign_difficulty_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0074, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_campaign_difficulty_stats, &c_service_record_data_component::get_campaign_difficulty_stats, long, 8>>,
        0,
    },
    {
        { 0x000E0070, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_campaign_difficulty_stats, &c_service_record_data_component::get_campaign_difficulty_stats, long, 12>>,
        0,
    },
    {
        { 0x000E0073, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_campaign_difficulty_stats, &c_service_record_data_component::get_campaign_difficulty_stats, long, 16>>,
        0,
    },
    {
        { 0x000E006A, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_commendation_count>,
        0,
    },
    {
        { 0x000E006B, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_campaign_commendation, long, 0>>,
        0,
    },
    {
        { 0x000E006C, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_campaign_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_campaign_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_campaign_commendation, long, 4>>,
        0,
    },
    {
        { 0x000E023D, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, bool, &c_service_record_data_component::get_firefight_stats_valid>,
        0,
    },
    {
        { 0x000E023E, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_firefight_summary_stats, &c_service_record_data_component::get_firefight_summary_stats, long, 0>>,
        0,
    },
    {
        { 0x000E0243, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_firefight_summary_stats, &c_service_record_data_component::get_firefight_summary_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0241, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_firefight_summary_stats, &c_service_record_data_component::get_firefight_summary_stats, long, 8>>,
        0,
    },
    {
        { 0x000E0242, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_firefight_summary_stats, &c_service_record_data_component::get_firefight_summary_stats, long, 12>>,
        0,
    },
    {
        { 0x000E0244, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_firefight_summary_stats, &c_service_record_data_component::get_firefight_summary_stats, long, 16>>,
        0,
    },
    {
        { 0x000E0240, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_firefight_summary_stats, &c_service_record_data_component::get_firefight_summary_stats, long, 20>>,
        0,
    },
    {
        { 0x000E023F, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_firefight_summary_stats, &c_service_record_data_component::get_firefight_summary_stats, long, 24>>,
        0,
    },
    {
        { 0x000E022F, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        0,
    },
    {
        { 0x000E0232, _cui_property_type_long, 2, &g_service_record_firefight_difficulty_enum_table },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_get_array_property_element_by_return_value<c_service_record_data_component, c_enum<e_service_record_firefight_difficulty, char, 0, 3, s_default_enum_string_resolver>, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::get_firefight_difficulty_difficulty>,
        0,
    },
    {
        { 0x000E022E, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_firefight_difficulty_stats, &c_service_record_data_component::get_firefight_difficulty_stats, long, 0>>,
        0,
    },
    {
        { 0x000E0235, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_firefight_difficulty_stats, &c_service_record_data_component::get_firefight_difficulty_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0231, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_firefight_difficulty_stats, &c_service_record_data_component::get_firefight_difficulty_stats, long, 8>>,
        0,
    },
    {
        { 0x000E022D, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_firefight_difficulty_stats, &c_service_record_data_component::get_firefight_difficulty_stats, long, 12>>,
        0,
    },
    {
        { 0x000E022C, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_firefight_difficulty_stats, &c_service_record_data_component::get_firefight_difficulty_stats, long, 16>>,
        0,
    },
    {
        { 0x000E0234, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_firefight_difficulty_stats, &c_service_record_data_component::get_firefight_difficulty_stats, long, 20>>,
        0,
    },
    {
        { 0x000E0230, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_difficulty_stats_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_difficulty_stats_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_firefight_difficulty_stats, &c_service_record_data_component::get_firefight_difficulty_stats, long, 24>>,
        0,
    },
    {
        { 0x000E0229, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_commendation_count>,
        0,
    },
    {
        { 0x000E022A, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_firefight_commendation, long, 0>>,
        0,
    },
    {
        { 0x000E022B, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_firefight_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_firefight_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_firefight_commendation, long, 4>>,
        0,
    },
    {
        { 0x000E0414, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, bool, &c_service_record_data_component::get_matchmaking_stats_valid>,
        0,
    },
    {
        { 0x000E0417, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_summary_stats, &c_service_record_data_component::get_matchmaking_summary_stats, long, 0>>,
        0,
    },
    {
        { 0x000E0418, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_summary_stats, &c_service_record_data_component::get_matchmaking_summary_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0416, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_summary_stats, &c_service_record_data_component::get_matchmaking_summary_stats, long, 8>>,
        0,
    },
    {
        { 0x000E0415, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_summary_stats, &c_service_record_data_component::get_matchmaking_summary_stats, long, 12>>,
        0,
    },
    {
        { 0x000E03FC, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_category_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_category_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_category_stats, long, 0>>,
        0,
    },
    {
        { 0x000E03FD, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_category_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_category_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_category_stats, long, 4>>,
        0,
    },
    {
        { 0x000E03FB, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_category_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_category_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_category_stats, long, 8>>,
        0,
    },
    {
        { 0x000E03FA, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_category_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_category_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_category_stats, long, 12>>,
        0,
    },
    {
        { 0x000E03FE, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_category_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_category_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_category_stats, long, 16>>,
        0,
    },
    {
        { 0x000E03DC, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_arena_stats, long, 0>>,
        0,
    },
    {
        { 0x000E03F1, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_arena_stats, long, 4>>,
        0,
    },
    {
        { 0x000E03DB, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_arena_stats, long, 8>>,
        0,
    },
    {
        { 0x000E03DA, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_arena_stats, long, 12>>,
        0,
    },
    {
        { 0x000E03F2, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_arena_stats, long, 16>>,
        0,
    },
    {
        { 0x000E0411, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_social_stats, long, 0>>,
        0,
    },
    {
        { 0x000E0412, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_social_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0410, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_social_stats, long, 8>>,
        0,
    },
    {
        { 0x000E040F, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_social_stats, long, 12>>,
        0,
    },
    {
        { 0x000E0413, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_social_stats, long, 16>>,
        0,
    },
    {
        { 0x000E0409, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_invasion_stats, long, 0>>,
        0,
    },
    {
        { 0x000E040A, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_invasion_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0408, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_invasion_stats, long, 8>>,
        0,
    },
    {
        { 0x000E0407, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_invasion_stats, long, 12>>,
        0,
    },
    {
        { 0x000E040B, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_invasion_stats, long, 16>>,
        0,
    },
    {
        { 0x000E0404, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_firefight_stats, long, 0>>,
        0,
    },
    {
        { 0x000E0405, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_firefight_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0403, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_firefight_stats, long, 8>>,
        0,
    },
    {
        { 0x000E0402, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_firefight_stats, long, 12>>,
        0,
    },
    {
        { 0x000E0406, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_firefight_stats, long, 16>>,
        0,
    },
    {
        { 0x000E03F7, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_campaign_stats, long, 0>>,
        0,
    },
    {
        { 0x000E03F8, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_campaign_stats, long, 4>>,
        0,
    },
    {
        { 0x000E03F6, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_campaign_stats, long, 8>>,
        0,
    },
    {
        { 0x000E03F5, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_campaign_stats, long, 12>>,
        0,
    },
    {
        { 0x000E03F9, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_matchmaking_category_stats, &c_service_record_data_component::get_matchmaking_campaign_stats, long, 16>>,
        0,
    },
    {
        { 0x000E03F3, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_arena_season_count>,
        0,
    },
    {
        { 0x000E03F4, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_arena_season_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_arena_season_count, &c_service_record_data_component::get_matchmaking_arena_season_index>,
        0,
    },
    {
        { 0x000E03FF, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_commendation_count>,
        0,
    },
    {
        { 0x000E0400, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_matchmaking_commendation, long, 0>>,
        0,
    },
    {
        { 0x000E0401, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_matchmaking_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_matchmaking_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_matchmaking_commendation, long, 4>>,
        0,
    },
    {
        { 0x000E01BF, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, bool, &c_service_record_data_component::get_custom_games_stats_valid>,
        0,
    },
    {
        { 0x000E01C2, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_custom_games_stats, &c_service_record_data_component::get_custom_games_stats, long, 1>>,
        0,
    },
    {
        { 0x000E01C3, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_custom_games_stats, &c_service_record_data_component::get_custom_games_stats, long, 5>>,
        0,
    },
    {
        { 0x000E01C0, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_custom_games_stats, &c_service_record_data_component::get_custom_games_stats, long, 9>>,
        0,
    },
    {
        { 0x000E01C1, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_custom_games_stats, &c_service_record_data_component::get_custom_games_stats, long, 13>>,
        0,
    },
    {
        { 0x000E03B4, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, bool, &c_service_record_data_component::get_legacy_stats_valid>,
        0,
    },
    {
        { 0x000E03B6, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, unsigned long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_summary_stats, &c_service_record_data_component::get_legacy_summary_stats, unsigned long, 0>>,
        0,
    },
    {
        { 0x000E03B7, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, unsigned long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_summary_stats, &c_service_record_data_component::get_legacy_summary_stats, unsigned long, 4>>,
        0,
    },
    {
        { 0x000E03B5, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, unsigned long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_summary_stats, &c_service_record_data_component::get_legacy_summary_stats, unsigned long, 8>>,
        0,
    },
    {
        { 0x000E03AC, _cui_property_type_long, 2, &g_campaign_progress_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver>, &c_service_record_data_component::get_legacy_halo2_campaign_progress>,
        0,
    },
    {
        { 0x000E03AD, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_halo2_stats, &c_service_record_data_component::get_legacy_halo2_stats, long, 4>>,
        0,
    },
    {
        { 0x000E03AE, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_halo2_stats, &c_service_record_data_component::get_legacy_halo2_stats, long, 8>>,
        0,
    },
    {
        { 0x000E03AF, _cui_property_type_long, 2, &g_campaign_progress_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver>, &c_service_record_data_component::get_legacy_halo3_campaign_progress>,
        0,
    },
    {
        { 0x000E03B0, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_halo3_stats, &c_service_record_data_component::get_legacy_halo3_stats, long, 4>>,
        0,
    },
    {
        { 0x000E03B1, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_halo3_stats, &c_service_record_data_component::get_legacy_halo3_stats, long, 8>>,
        0,
    },
    {
        { 0x000E03B2, _cui_property_type_long, 2, &g_campaign_progress_enum_table },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, c_enum<e_campaign_progress, char, 0, 9, s_default_enum_string_resolver>, &c_service_record_data_component::get_legacy_halo3_odst_campaign_progress>,
        0,
    },
    {
        { 0x000E03B3, _cui_property_type_long, 2, 0 },
        0,
        cui_try_get_scalar_property_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::try_get_structure_member<s_service_record_legacy_halo3odst_stats, &c_service_record_data_component::get_legacy_halo3_odst_stats, long, 4>>,
        0,
    },
    {
        { 0x000E0648, _cui_property_type_bool, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, bool, &c_service_record_data_component::get_top_commendations_valid>,
        0,
    },
    {
        { 0x000E0645, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_data_component, long, &c_service_record_data_component::get_top_commendation_count>,
        0,
    },
    {
        { 0x000E0646, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_top_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_top_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_top_commendation, long, 0>>,
        0,
    },
    {
        { 0x000E0647, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_data_component, &c_service_record_data_component::get_top_commendation_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_data_component, long, &c_service_record_data_component::get_top_commendation_count, &c_service_record_data_component::try_get_array_structure_member<s_service_record_commendation_stat, &c_service_record_data_component::get_top_commendation, long, 4>>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_service_record_data_component>::g_instance(
    c_cui_class_property_table<c_screen_pipe_client_component>::get_instance(),
    g_service_record_data_component_properties,
    NUMBEROF(g_service_record_data_component_properties));

s_cui_component_description const c_cui_class_component_description<c_service_record_matchmaking_arena_season_data_component>::g_instance =
{
    0,
    k_cui_service_record_matchmaking_arena_season_data_component_id,
    k_cui_service_record_component_category,
    cui_component_create<c_service_record_matchmaking_arena_season_data_component>,
    cui_component_clone<c_service_record_matchmaking_arena_season_data_component>,
    cui_component_destroy
};

static s_cui_object_property_table_entry g_service_record_matchmaking_arena_season_data_component_properties[] =
{
    {
        { 0x00100132, _cui_property_type_component_ptr, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_matchmaking_arena_season_data_component, c_service_record_data_component *, &c_service_record_matchmaking_arena_season_data_component::get_service_record_data_component>,
        cui_set_scalar_property_by_value<c_service_record_matchmaking_arena_season_data_component, c_service_record_data_component *, &c_service_record_matchmaking_arena_season_data_component::set_service_record_data_component>,
    },
    {
        { 0x000E0581, _cui_property_type_long, 3, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_season_index>,
        cui_set_scalar_property_by_value<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::set_season_index>,
    },
    {
        { 0x000E03DE, _cui_property_type_long, 2, 0 },
        0,
        cui_get_scalar_property_by_return_value<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        0,
    },
    {
        { 0x000E03EA, _cui_property_type_const_char_ptr, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_get_array_property_element_by_return_value<c_service_record_matchmaking_arena_season_data_component, char const *, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::get_hopper_name>,
        0,
    },
    {
        { 0x000E03E3, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 32>>,
        0,
    },
    {
        { 0x000E03DF, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 36>>,
        0,
    },
    {
        { 0x000E03EC, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 40>>,
        0,
    },
    {
        { 0x000E03E0, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 44>>,
        0,
    },
    {
        { 0x000E03F0, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 48>>,
        0,
    },
    {
        { 0x000E03EF, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 52>>,
        0,
    },
    {
        { 0x000E03EB, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 56>>,
        0,
    },
    {
        { 0x000E03EE, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 60>>,
        0,
    },
    {
        { 0x000E03ED, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 64>>,
        0,
    },
    {
        { 0x000E03E5, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 68>>,
        0,
    },
    {
        { 0x000E03E6, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 72>>,
        0,
    },
    {
        { 0x000E03E2, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 76>>,
        0,
    },
    {
        { 0x000E03E4, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 80>>,
        0,
    },
    {
        { 0x000E03E8, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 84>>,
        0,
    },
    {
        { 0x000E03DD, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 88>>,
        0,
    },
    {
        { 0x000E03E1, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, long, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, long, 92>>,
        0,
    },
    {
        { 0x000E03E7, _cui_property_type_real, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, float, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, float, 96>>,
        0,
    },
    {
        { 0x000E03E9, _cui_property_type_long, 2, 0 },
        cui_object_component_get_property_element_count<c_service_record_matchmaking_arena_season_data_component, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count>,
        cui_try_get_array_property_element_by_out_pointer<c_service_record_matchmaking_arena_season_data_component, float, &c_service_record_matchmaking_arena_season_data_component::get_hopper_count, &c_service_record_matchmaking_arena_season_data_component::try_get_array_structure_member<s_service_record_matchmaking_hopper_arena_stats, &c_service_record_matchmaking_arena_season_data_component::get_hopper_stats, float, 100>>,
        0,
    },
};

c_cui_object_property_table c_cui_class_property_table<c_service_record_matchmaking_arena_season_data_component>::g_instance(
    g_service_record_matchmaking_arena_season_data_component_properties,
    NUMBEROF(g_service_record_matchmaking_arena_season_data_component_properties));

/* ---------- public code */

c_service_record_pipe_component::c_service_record_pipe_component(void) :
    c_screen_pipe_component(
        c_cui_class_component_description<c_service_record_pipe_component>::get(),
        c_cui_class_property_table<c_service_record_pipe_component>::get_instance())
{
}

c_cui_service_record_pipe * c_service_record_pipe_component::get_pipe(void) const
{
    return static_cast<c_cui_service_record_pipe *>(c_screen_pipe_component::get_pipe());
}

c_cui_screen_pipe * c_service_record_pipe_component::do_create_pipe(void)
{
    return new(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1760, _ui_allocation_marker) c_cui_service_record_pipe();
}

c_service_record_pipe_client_component::c_service_record_pipe_client_component(
    s_cui_component_description const * description,
    c_cui_object_property_table * property_table) :
    c_screen_pipe_client_component(description, property_table)
{
}

c_cui_service_record_pipe * c_service_record_pipe_client_component::get_pipe(void) const
{
    c_service_record_pipe_component * pipe_component = cui_dynamic_cast<c_service_record_pipe_component *>(get_pipe_component());
    return pipe_component != 0 ? pipe_component->get_pipe() : 0;
}

c_service_record_pipe_writer_component::c_service_record_pipe_writer_component(void) :
    c_service_record_pipe_client_component(
        c_cui_class_component_description<c_service_record_pipe_writer_component>::get(),
        c_cui_class_property_table<c_service_record_pipe_writer_component>::get_instance())
{
}

c_service_record_data_component::c_service_record_data_component(void) :
    c_service_record_pipe_client_component(
        c_cui_class_component_description<c_service_record_data_component>::get(),
        c_cui_class_property_table<c_service_record_data_component>::get_instance()),
    m_top_commendations(),
    m_service_record_valid(false),
    m_player_configuration_valid(false),
    m_top_commendations_valid(false)
{
    memset(&m_service_record, 0, sizeof(m_service_record));
    memset(&m_player_configuration, 0, sizeof(m_player_configuration));
}

bool c_service_record_data_component::get_download_status(
    c_enum<e_download_status, char, 0, 5, s_default_enum_string_resolver> * out_download_status) const
{
    assert_tag_debug_untracked_jul_11_2011(1789, out_download_status);
    c_cui_service_record_pipe * pipe = get_pipe();
    bool result = false;
    if (m_service_record_valid)
    {
        c_enum<e_download_status, char, 0, 5, s_default_enum_string_resolver> status(_http_download_status_succeeded);
        *out_download_status = status;
        result = true;
    }
    else if (pipe != 0)
    {
        c_enum<e_download_status, char, 0, 5, s_default_enum_string_resolver> status(pipe->get_download_status());
        *out_download_status = status;
        result = true;
    }
    return result;
}

void c_service_record_data_component::do_update(c_cui_update_context * update_context)
{
    c_cui_component::do_update(update_context);
    c_cui_service_record_pipe * pipe = get_pipe();
    if (pipe != 0)
    {
        pipe->update();
        e_download_status status = pipe->get_download_status();
        bool record_ready = m_player_configuration_valid = static_cast<bool const &>(static_cast<int>((status == _http_download_status_succeeded)));
        record_ready |= g_cui_service_record_test_enabled;
        if (record_ready && !m_service_record_valid)
        {
            if (g_cui_service_record_test_enabled)
            {
                build_test_service_record(&m_service_record);
            }
            else
            {
                m_service_record = pipe->get_service_record();
            }
            record_ready = record_ready & *reinterpret_cast<bool const *>(m_service_record.header_data + 0x4C);
            m_player_configuration_valid = *reinterpret_cast<bool const *>(m_service_record.header_data + 0x20);
            m_top_commendations_valid = record_ready;
            if (m_player_configuration_valid)
            {
                m_player_configuration.client.player_xuid = pipe->get_xuid();
                ustrnzcpy(m_player_configuration.client.desired_name, reinterpret_cast<wchar_t const *>(&m_service_record), 16);
                ustrnzcpy(m_player_configuration.host.name, reinterpret_cast<wchar_t const *>(&m_service_record), 16);
                m_player_configuration.client.appearance = *reinterpret_cast<c_opaque_data<s_player_appearance, 40, 4> const *>(m_service_record.header_data + 0x24)->get_const();
                if (*reinterpret_cast<bool const *>(m_service_record.data.summary_data))
                {
                    c_enum<e_player_grade, char, -1, 21> player_grade(
                        player_rewards_get_grade(*reinterpret_cast<long const *>(m_service_record.data.summary_data + 1)));
                    m_player_configuration.client.player_grade = player_grade;
                    {
                        c_enum<e_player_sub_grade, char, -1, 5> sub_grade(
                            player_rewards_get_sub_grade(*reinterpret_cast<long const *>(m_service_record.data.summary_data + 1)));
                        m_player_configuration.client.player_sub_grade = sub_grade;
                    }
                }
            }
            m_top_commendations.clear();
            if (m_top_commendations_valid)
            {
                update_top_commendations();
            }
        }
        m_service_record_valid = record_ready;
    }
}

c_service_record_matchmaking_arena_season_data_component::c_service_record_matchmaking_arena_season_data_component(void) :
    c_cui_object_component(
        c_cui_class_component_description<c_service_record_matchmaking_arena_season_data_component>::get(),
        c_cui_class_property_table<c_service_record_matchmaking_arena_season_data_component>::get_instance()),
    m_service_record_data_component(0),
    m_season_index(-1)
{
}

/* ---------- private code */

void c_service_record_data_component::build_test_service_record(s_service_record * service_record)
{
    ustrnzcpy(reinterpret_cast<wchar_t *>(service_record), L"TheBestTheyHad", 16);
    service_record->header_data[0x20] = 1;
    service_record->header_data[0x4C] = 1;

    s_service_record_campaign_stats * campaign_stats = reinterpret_cast<s_service_record_campaign_stats *>(service_record->data.summary_data + 5);
    campaign_stats->valid = true;
    campaign_stats->summary.last_played_time = static_cast<unsigned long>(time(0));
    campaign_stats->summary.campaign_progress = _campaign_progress_complete_impossible;
    campaign_stats->summary.missions_completed = 99;
    campaign_stats->summary.total_missions = 33;
    campaign_stats->summary.time_played_seconds = 86400;
    for (long i = 0; i < k_service_record_campaign_difficulty_count; i++)
    {
        s_service_record_campaign_difficulty_stats & stats = campaign_stats->difficulty_stats[i];
        stats.kills = 100 * i;
        stats.deaths = 50 * i;
        stats.missions_completed = 3 - i;
        stats.missions_in_progress = i;
        stats.best_time = (3 - i) + 1;
        stats.highest_score = 0;
    }

    s_service_record_firefight_stats * firefight_stats = reinterpret_cast<s_service_record_firefight_stats *>(service_record->data.summary_data + 230);
    firefight_stats->valid = true;
    firefight_stats->summary.kills = 100;
    firefight_stats->summary.deaths = 34;
    firefight_stats->summary.assists = 4;
    firefight_stats->summary.games_played = 1000;
    firefight_stats->summary.waves_completed = 44;
    firefight_stats->summary.sets_completed = 46;
    firefight_stats->summary.highest_score = 24;
    for (long i = 0; i < k_service_record_firefight_difficulty_count; i++)
    {
        s_service_record_firefight_difficulty_stats & stats = firefight_stats->difficulty_stats[i];
        stats.kills = 100 * i + 25;
        stats.deaths = 50 * i + 25;
        stats.assists = (3 - i) + 1;
        stats.games_played = 100 * i + 1;
        stats.waves_completed = 1000 * i;
        stats.sets_completed = 0;
        stats.highest_score = 25000 * i;
    }

    s_service_record_matchmaking_stats * matchmaking = &service_record->data.matchmaking_stats;
    matchmaking->matchmaking_header[0] = 1;
    reinterpret_cast<s_service_record_matchmaking_summary_stats *>(matchmaking->matchmaking_header + 1)->kills = 500;
    reinterpret_cast<s_service_record_matchmaking_summary_stats *>(matchmaking->matchmaking_header + 1)->deaths = 1000;
    reinterpret_cast<s_service_record_matchmaking_summary_stats *>(matchmaking->matchmaking_header + 1)->assists = 250;
    reinterpret_cast<s_service_record_matchmaking_summary_stats *>(matchmaking->matchmaking_header + 1)->games_played = 100;
    for (long i = 0; i < k_service_record_matchmaking_category_count; i++)
    {
        s_service_record_matchmaking_category_stats & stats =
            (*reinterpret_cast<s_static_array<s_service_record_matchmaking_category_stats, k_service_record_matchmaking_category_count> *>(matchmaking->matchmaking_header + 17))[i];
        stats.kills = 500 * (i + 1);
        stats.deaths = 1000 * (i + 1);
        stats.assists = 250 * (i + 1);
        stats.games_played = 100 * (i + 1);
        stats.wins = 25 * i + 25;
    }

    *reinterpret_cast<long *>(matchmaking->matchmaking_header + 117) = k_service_record_arena_season_count;
    for (long season_index = 0; season_index < k_service_record_arena_season_count; season_index++)
    {
        s_service_record_matchmaking_arena_season_stats & season = matchmaking->arena_season_stats[season_index];
        *reinterpret_cast<long *>(season.season_header) = season_index + 1;
        *reinterpret_cast<long *>(season.season_header + 4) = 2;
        for (long hopper_index = 0; hopper_index < 2; hopper_index++)
        {
            s_service_record_matchmaking_hopper_arena_stats & hopper = season.hopper_stats[hopper_index];
            hopper.hopper_name.set(hopper_index == 0 ? "Team Slayer" : "Slayer Pro");
            reinterpret_cast<long *>(hopper.stats_data)[0] = hopper_index;
            reinterpret_cast<long *>(hopper.stats_data)[1] = hopper_index * season_index * 1000;
            reinterpret_cast<long *>(hopper.stats_data)[2] = hopper_index * season_index * 999;
            reinterpret_cast<long *>(hopper.stats_data)[3] = 3 * hopper_index + 3;
            reinterpret_cast<long *>(hopper.stats_data)[4] = hopper_index * season_index * 1000 + 1000;
            reinterpret_cast<long *>(hopper.stats_data)[5] = season_index + hopper_index;
            reinterpret_cast<long *>(hopper.stats_data)[6] = hopper_index * season_index * 3;
            reinterpret_cast<long *>(hopper.stats_data)[7] = hopper_index * season_index * 1000 + 999;
            reinterpret_cast<long *>(hopper.stats_data)[8] = season_index + hopper_index;
            reinterpret_cast<long *>(hopper.stats_data)[9] = 4;
            reinterpret_cast<long *>(hopper.stats_data)[10] = 2000;
            reinterpret_cast<long *>(hopper.stats_data)[11] = hopper_index * season_index * 500;
            reinterpret_cast<long *>(hopper.stats_data)[12] = reinterpret_cast<long *>(hopper.stats_data)[11] / 2;
            reinterpret_cast<long *>(hopper.stats_data)[13] = hopper_index * season_index * 100;
            reinterpret_cast<long *>(hopper.stats_data)[14] = hopper_index * season_index * 99;
            reinterpret_cast<long *>(hopper.stats_data)[15] = hopper_index * season_index * 75;
            reinterpret_cast<s_packed_service_record_member<float> *>(hopper.stats_data + 0x40)->value = static_cast<float>(hopper_index * season_index) * 2.0f;
            reinterpret_cast<s_packed_service_record_member<float> *>(hopper.stats_data + 0x40)->value = static_cast<float>(hopper_index * season_index) * 1.5f;
        }
    }

    s_service_record_custom_games_stats * custom_games_stats = reinterpret_cast<s_service_record_custom_games_stats *>(reinterpret_cast<char *>(&service_record->data) + 3248);
    custom_games_stats->valid = true;
    custom_games_stats->kills = 2000;
    custom_games_stats->deaths = 1500;
    custom_games_stats->assists = 1000;
    custom_games_stats->games_played = 5000;

    s_service_record_legacy_stats * legacy_stats = reinterpret_cast<s_service_record_legacy_stats *>(reinterpret_cast<char *>(&service_record->data) + 3265);
    legacy_stats->valid = true;
    legacy_stats->summary.time_played = static_cast<unsigned long>(time(0));
    legacy_stats->summary.kills = static_cast<unsigned long>(time(0));
    legacy_stats->summary.games_played = static_cast<unsigned long>(time(0));
    legacy_stats->halo2.campaign_progress = _campaign_progress_complete_normal;
    legacy_stats->halo2.kills = 1000;
    legacy_stats->halo2.games_played = 750;
    legacy_stats->halo3.campaign_progress = _campaign_progress_complete_hard;
    legacy_stats->halo3.kills = 2000;
    legacy_stats->halo3.games_played = 1750;
    legacy_stats->halo3odst.campaign_progress = _campaign_progress_complete_impossible;
    legacy_stats->halo3odst.kills = 500000;

    campaign_stats->commendation_count = 3;
    firefight_stats->commendation_count = 3;
    *reinterpret_cast<long *>(reinterpret_cast<char *>(matchmaking) + 2641) = 3;
    for (long i = 0; i < 3; i++)
    {
        s_service_record_commendation_stat * stat = &campaign_stats->commendations[i];
        stat->commendation_index = i;
        stat->progress = 10 * i + 10;
        stat = &firefight_stats->commendations[i];
        stat->commendation_index = i;
        stat->progress = 10 * i + 10;
        stat = &(*reinterpret_cast<s_static_array<s_service_record_commendation_stat, k_service_record_max_commendations_per_mode> *>(reinterpret_cast<char *>(matchmaking) + 2645))[i];
        stat->commendation_index = i;
        stat->progress = 10 * i + 10;
    }
}

void c_service_record_data_component::update_top_commendations(void)
{
    c_cui_static_vector<s_service_record_commendation_stat, k_service_record_max_total_commendations> type;
    s_service_record_campaign_stats * selection =
        m_service_record.data.summary_data[5] != 0 ? reinterpret_cast<s_service_record_campaign_stats *>(m_service_record.data.summary_data + 5) : 0;
    s_service_record_firefight_stats * info =
        m_service_record.data.summary_data[230] != 0 ? reinterpret_cast<s_service_record_firefight_stats *>(m_service_record.data.summary_data + 230) : 0;
    s_service_record_matchmaking_stats * chunk =
        m_service_record.data.matchmaking_stats.matchmaking_header[0] != 0 ? &m_service_record.data.matchmaking_stats : 0;

    m_top_commendations_valid = false;
    if (selection != 0)
    {
        qsort_elements(
            selection->commendations.begin(),
            selection->commendation_count,
            sizeof(s_service_record_commendation_stat),
            &compare_commendation_stats_sort,
            0);
        for (long i = 0; i < selection->commendation_count; i++)
        {
            type.push_back(selection->commendations[i]);
        }
        m_top_commendations_valid = true;
    }
    if (info != 0)
    {
        qsort_elements(
            info->commendations.begin(),
            info->commendation_count,
            sizeof(s_service_record_commendation_stat),
            &compare_commendation_stats_sort,
            0);
        for (long i = 0; i < info->commendation_count; i++)
        {
            type.push_back(info->commendations[i]);
        }
        m_top_commendations_valid = true;
    }
    if (chunk != 0)
    {
        qsort_elements(
            reinterpret_cast<s_static_array<s_service_record_commendation_stat, k_service_record_max_commendations_per_mode> *>(reinterpret_cast<char *>(chunk) + 2645)->begin(),
            *reinterpret_cast<long *>(reinterpret_cast<char *>(chunk) + 2641),
            sizeof(s_service_record_commendation_stat),
            &compare_commendation_stats_sort,
            0);
        for (long i = 0; i < *reinterpret_cast<long *>(reinterpret_cast<char *>(chunk) + 2641); i++)
        {
            type.push_back((*reinterpret_cast<s_static_array<s_service_record_commendation_stat, k_service_record_max_commendations_per_mode> *>(reinterpret_cast<char *>(chunk) + 2645))[i]);
        }
        m_top_commendations_valid = true;
    }
    if (m_top_commendations_valid && !type.empty())
    {
        unsigned int count = int_min(type.size(), m_top_commendations.capacity());
        qsort_elements(
            type.begin(),
            type.size(),
            sizeof(s_service_record_commendation_stat),
            &compare_commendation_stats_sort,
            0);
        m_top_commendations.assign(type.begin(), type.begin() + count);
    }
}

bool compare_commendation_stats_sort(void const * a, void const * b, void const * context)
{
    s_service_record_commendation_stat const * stack = static_cast<s_service_record_commendation_stat const *>(a);
    s_service_record_commendation_stat const * primary = static_cast<s_service_record_commendation_stat const *>(b);
    s_commendation_globals_definition const * global = commendation_globals_try_and_get();
    long options = 0;
    if (global != 0)
    {
        s_commendation_definition const * table = try_get_commendation_definition(global, stack->commendation_index);
        s_commendation_definition const * top = try_get_commendation_definition(global, primary->commendation_index);
        options = (top != 0 ? 1 : 0) - (table != 0 ? 1 : 0);
        if (options == 0 && table != 0)
        {
            e_commendation_progression_level tail = commendation_definition_get_progress_level(table, stack->progress);
            e_commendation_progression_level stream = commendation_definition_get_progress_level(top, primary->progress);
            options = stream - tail;
            if (options == 0 && tail < _commendation_progression_level_max)
            {
                e_commendation_progression_level buffer = commendation_definition_get_next_progress_level(table, stack->progress);
                e_commendation_progression_level next_b = commendation_definition_get_next_progress_level(top, primary->progress);
                long base_a = commendation_definition_get_progress_level_minimum(table, tail);
                long local = commendation_definition_get_progress_level_minimum(top, stream);
                long record = commendation_definition_get_progress_level_minimum(table, buffer);
                long pair = commendation_definition_get_progress_level_minimum(top, next_b);
                long map = 100;
                long score_b = 100;
                if (record - base_a != 0)
                {
                    map = ROUND_REAL_TO_LONG((static_cast<real>(stack->progress - base_a) / static_cast<real>(record - base_a)) * 100.0f);
                }
                if (pair - local != 0)
                {
                    score_b = ROUND_REAL_TO_LONG((static_cast<real>(primary->progress - local) / static_cast<real>(pair - local)) * 100.0f);
                }
                options = score_b - map;
            }
        }
    }
    return options > 0;
}

s_commendation_definition const * try_get_commendation_definition(
    s_commendation_globals_definition const * globals,
    long index)
{
    return (index >= 0 && index < globals->commendations.count) ?
        static_cast<s_commendation_definition const *>(
            tag_block_get_element_with_size(&globals->commendations, index, sizeof(s_commendation_definition))) : 0;
}
