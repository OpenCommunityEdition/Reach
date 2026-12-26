#include "omaha\game\incidents\incident_definitions_internal.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game.h"
#include "omaha\game\game_globals.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_editing.h"

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\incidents\\incident_definitions.cpp"

char * format_specialized_incident_object_properties_block(long, __int64, s_tag_block *, long, char *, long);
bool postprocess_specialized_incident_object_properties_block(long, void *, bool);
char * format_incident_accumulator_child_incident_block(long, __int64, s_tag_block *, long, char *, long);
bool postprocess_incident_global_properties(long, void *, bool);

static s_tag_struct_legacy_vtable const suppressed_incident_block_vtable = {};
static s_tag_struct_manual_fixup_definition const suppressed_incident_block_fixup = {};
static c_legacy_tag_struct_vtable_shim suppressed_incident_block_struct_definition_vtable_shim(
    &suppressed_incident_block_vtable, &suppressed_incident_block_fixup);

static s_tag_struct_legacy_vtable const specialized_incident_kill_implement_block_vtable = {};
static s_tag_struct_manual_fixup_definition const specialized_incident_kill_implement_block_fixup = {};
static c_legacy_tag_struct_vtable_shim specialized_incident_kill_implement_block_struct_definition_vtable_shim(
    &specialized_incident_kill_implement_block_vtable, &specialized_incident_kill_implement_block_fixup);

static s_tag_struct_legacy_vtable const specialized_incident_object_properties_block_vtable = { 0, postprocess_specialized_incident_object_properties_block, 0, 0, 0, format_specialized_incident_object_properties_block };
static s_tag_struct_manual_fixup_definition const specialized_incident_object_properties_block_fixup = {};
static c_legacy_tag_struct_vtable_shim specialized_incident_object_properties_block_struct_definition_vtable_shim(
    &specialized_incident_object_properties_block_vtable, &specialized_incident_object_properties_block_fixup);

static s_tag_struct_legacy_vtable const specialized_incident_special_kill_type_block_vtable = {};
static s_tag_struct_manual_fixup_definition const specialized_incident_special_kill_type_block_fixup = {};
static c_legacy_tag_struct_vtable_shim specialized_incident_special_kill_type_block_struct_definition_vtable_shim(
    &specialized_incident_special_kill_type_block_vtable, &specialized_incident_special_kill_type_block_fixup);

static s_tag_struct_legacy_vtable const specialized_incident_block_vtable = {};
static s_tag_struct_manual_fixup_definition const specialized_incident_block_fixup = {};
static c_legacy_tag_struct_vtable_shim specialized_incident_block_struct_definition_vtable_shim(
    &specialized_incident_block_vtable, &specialized_incident_block_fixup);

static s_tag_struct_legacy_vtable const incident_accumulator_child_incident_block_vtable = { 0, 0, 0, 0, 0, format_incident_accumulator_child_incident_block };
static s_tag_struct_manual_fixup_definition const incident_accumulator_child_incident_block_fixup = {};
static c_legacy_tag_struct_vtable_shim incident_accumulator_child_incident_block_struct_definition_vtable_shim(
    &incident_accumulator_child_incident_block_vtable, &incident_accumulator_child_incident_block_fixup);

static s_tag_struct_legacy_vtable const incident_accumulator_block_vtable = {};
static s_tag_struct_manual_fixup_definition const incident_accumulator_block_fixup = {};
static c_legacy_tag_struct_vtable_shim incident_accumulator_block_struct_definition_vtable_shim(
    &incident_accumulator_block_vtable, &incident_accumulator_block_fixup);

static s_tag_struct_legacy_vtable const incident_definition_block_v1_vtable = {};
static s_tag_struct_manual_fixup_definition const incident_definition_block_v1_fixup = {};
static c_legacy_tag_struct_vtable_shim incident_definition_block_v1_struct_definition_vtable_shim(
    &incident_definition_block_v1_vtable, &incident_definition_block_v1_fixup);

static s_tag_struct_legacy_vtable const incident_globals_definition_v1_vtable = {};
static s_tag_struct_manual_fixup_definition const incident_globals_definition_v1_fixup = {};
static c_legacy_tag_struct_vtable_shim incident_globals_definition_v1_struct_definition_vtable_shim(
    &incident_globals_definition_v1_vtable, &incident_globals_definition_v1_fixup);

static s_tag_struct_legacy_vtable const incident_globals_block_vtable = {};
static s_tag_struct_manual_fixup_definition const incident_globals_block_fixup = {};
static c_legacy_tag_struct_vtable_shim incident_globals_block_struct_definition_vtable_shim(
    &incident_globals_block_vtable, &incident_globals_block_fixup);

static s_tag_struct_legacy_vtable const incident_global_properties_definition_vtable = { 0, postprocess_incident_global_properties };
static s_tag_struct_manual_fixup_definition const incident_global_properties_definition_fixup = {};
static c_legacy_tag_struct_vtable_shim incident_global_properties_definition_struct_definition_vtable_shim(
    &incident_global_properties_definition_vtable, &incident_global_properties_definition_fixup);

s_tag_group_legacy_vtable legacy_incident_globals_definition_v1_vtable = {};
s_tag_group_stream_definition legacy_incident_globals_definition_v1_stream_definition = {};
s_tag_group_sync_definition legacy_incident_globals_definition_v1_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_incident_globals_definition_v1_vtable_shim(
    &legacy_incident_globals_definition_v1_vtable, &legacy_incident_globals_definition_v1_stream_definition, &legacy_incident_globals_definition_v1_xsync_declaration);

s_tag_group_legacy_vtable legacy_incident_global_properties_definition_vtable = {};
s_tag_group_stream_definition legacy_incident_global_properties_definition_stream_definition = {};
s_tag_group_sync_definition legacy_incident_global_properties_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_incident_global_properties_definition_vtable_shim(
    &legacy_incident_global_properties_definition_vtable, &legacy_incident_global_properties_definition_stream_definition, &legacy_incident_global_properties_definition_xsync_declaration);

c_tag_struct_vtable<c_incident_definition_block_vtable> incident_definition_block_struct_struct_vtable;
c_tag_group_vtable<c_incident_globals_group_vtable> incident_globals_definition_vtable;
c_tag_struct_vtable<c_incident_globals_group_vtable> incident_globals_definition_block_struct_struct_vtable;

s_tag_struct_definition * c_incident_definition_block_vtable::get_fixup_source_definition_proc(void)
{
    return incident_definition_block_v1.struct_definition;
}

bool c_incident_definition_block_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool source_from_disk)
{
    s_incident_definition_v1 * old_incident = source.checked_cast();
    s_incident_definition * incident = destination.checked_cast();
    incident->name = old_incident->name;
    incident->flags = old_incident->flags;
    duplicate_recursive_tag_block_elements(&old_incident->suppressed_incidents, &incident->suppressed_incidents);
    duplicate_recursive_tag_block_elements(&old_incident->specialized_incidents, &incident->specialized_incidents);
    duplicate_recursive_tag_block_elements(&old_incident->accumulator_incidents, &incident->accumulator_incidents);
    duplicate_recursive_tag_block_elements(&old_incident->responses, &incident->responses);
    version_old_disallowed_game_type_flags_to_new_flags(&old_incident->disallowed_game_types, 0, 0, &incident->disallowed_game_modes);
    return true;
}

s_tag_struct_definition * c_incident_globals_group_vtable::get_fixup_source_definition_proc(void)
{
    return incident_globals_definition_v1_block.struct_definition;
}

bool c_incident_globals_group_vtable::fixup_old_struct_proc(
    c_basic_buffer<void> & source, s_tag_struct_definition const * source_definition,
    c_basic_buffer<void> & destination, s_tag_struct_definition const * destination_definition,
    c_tag_allocator * allocator, bool source_from_disk)
{
    s_incident_globals_definition_v1 * globals_v1 = source.checked_cast();
    s_incident_globals_definition * incident_globals = destination.checked_cast();
    duplicate_recursive_tag_block_elements(&globals_v1->incidents, &incident_globals->incidents);
    version_old_disallowed_game_type_flags_to_new_flags(&globals_v1->disallowed_game_types, 0, 0, &incident_globals->disallowed_game_modes);
    return true;
}

s_incident_global_properties_definition const * incident_global_properties_try_and_get(s_game_globals const * game_globals)
{
    s_incident_global_properties_definition const * incident_global_properties = 0;
    if (game_globals->incident_global_properties.index != NONE)
    {
        incident_global_properties = static_cast<s_incident_global_properties_definition const *>(
            tag_get('igpd', game_globals->incident_global_properties.index));
    }
    return incident_global_properties;
}

s_incident_definition const * get_default_incident_definition(void)
{
    s_incident_definition const * default_incident_definition = 0;
    s_game_globals const * game_globals = static_cast<s_game_globals const *>(
        tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get()));
    if (game_globals)
    {
        s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(game_globals);
        if (incident_global_properties)
        {
            assert_tag_debug_untracked_jul_11_2011(79, incident_global_properties->default_incident_block.count==1);
            default_incident_definition = static_cast<s_incident_definition const *>(tag_block_get_element_with_size(
                &incident_global_properties->default_incident_block, 0, sizeof(s_incident_definition)));
            assert_tag_debug_untracked_jul_11_2011(83, default_incident_definition);
        }
    }
    return default_incident_definition;
}

long incident_globals_get_count(s_incident_global_properties_definition const * incident_global_properties)
{
    return incident_global_properties->incident_definitions.count;
}

s_incident_globals_definition const * incident_global_properties_try_and_get_incident_globals(
    s_incident_global_properties_definition const * incident_global_properties, long incident_globals_index)
{
    assert_tag_debug_untracked_jul_11_2011(100, VALID_INDEX(incident_globals_index, incident_globals_get_count(incident_global_properties)));
    s_tag_reference const * reference = static_cast<s_tag_reference const *>(tag_block_get_element_with_size(
        &incident_global_properties->incident_definitions, incident_globals_index, sizeof(s_tag_reference)));
    return reference->index != NONE ? static_cast<s_incident_globals_definition const *>(tag_get(reference->group_tag, reference->index)) : 0;
}

s_suppressed_incident_definition const * incident_get_suppression_incident(
    s_incident_definition const * incident_definition, long suppressed_incident_index)
{
    return static_cast<s_suppressed_incident_definition const *>(tag_block_get_element_with_size(
        &incident_definition->suppressed_incidents, suppressed_incident_index, sizeof(s_suppressed_incident_definition)));
}

float incident_globals_get_multikill_time(void)
{
    float multikill_time = 0.0f;
    s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(
        static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get())));
    if (incident_global_properties)
    {
        if (game_is_campaign())
            multikill_time = incident_global_properties->campaign_multikill_time;
        else if (game_is_survival())
            multikill_time = incident_global_properties->survival_multikill_time;
        else if (game_is_multiplayer())
            multikill_time = incident_global_properties->multiplayer_multikill_time;
    }
    return multikill_time;
}

s_incident_definition * incident_get_incident_definition(long incident_globals_index, long incident_index)
{
    s_incident_definition * incident_definition = 0;
    s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(
        static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get())));
    if (incident_global_properties && VALID_INDEX(incident_globals_index, incident_globals_get_count(incident_global_properties)))
    {
        s_incident_globals_definition const * incident_globals =
            incident_global_properties_try_and_get_incident_globals(incident_global_properties, incident_globals_index);
        if (VALID_INDEX(incident_index, incident_globals->incidents.count))
        {
            incident_definition = static_cast<s_incident_definition *>(tag_block_get_element_with_size(
                &incident_globals->incidents, incident_index, sizeof(s_incident_definition)));
        }
    }
    return incident_definition;
}

void c_incident_iterator::begin(void)
{
    m_incident_globals_index = 0;
    m_incident_index = NONE;
}

bool c_incident_iterator::next(void)
{
    bool result = false;
    s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(
        static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get())));
    if (incident_global_properties && VALID_INDEX(m_incident_globals_index, incident_globals_get_count(incident_global_properties)))
    {
        ++m_incident_index;
        s_incident_globals_definition const * incident_globals =
            incident_global_properties_try_and_get_incident_globals(incident_global_properties, m_incident_globals_index);
        if (incident_globals && !test_disallowed_game_mode_flags(incident_globals->disallowed_game_modes))
        {
            if (!VALID_INDEX(m_incident_index, incident_globals->incidents.count))
            {
                ++m_incident_globals_index;
                m_incident_index = 0;
            }
            result = VALID_INDEX(m_incident_globals_index, incident_globals_get_count(incident_global_properties))
                && VALID_INDEX(m_incident_index, incident_globals->incidents.count);
        }
    }
    return result;
}

s_incident_definition const * c_incident_iterator::get_incident_definition(void) const
{
    s_incident_definition const * incident_definition = get_default_incident_definition();
    s_incident_global_properties_definition const * incident_global_properties = incident_global_properties_try_and_get(
        static_cast<s_game_globals const *>(tag_get(GAME_GLOBALS_DEFINITION_TAG, global_scenario_game_globals_index_get())));
    if (incident_global_properties)
    {
        s_incident_globals_definition const * incident_globals =
            incident_global_properties_try_and_get_incident_globals(incident_global_properties, m_incident_globals_index);
        if (incident_globals)
        {
            incident_definition = static_cast<s_incident_definition const *>(tag_block_get_element_with_size(
                &incident_globals->incidents, m_incident_index, sizeof(s_incident_definition)));
        }
    }
    return incident_definition;
}

char * format_specialized_incident_object_properties_block(
    long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_specialized_incident_object_properties_definition const * object_properties =
        static_cast<s_specialized_incident_object_properties_definition const *>(tag_block_get_element_with_size(
            block, element_index, sizeof(s_specialized_incident_object_properties_definition)));
    c_tag_field_name_splitter type_name(campaign_metagame_bucket_type_with_none_enum.strings[object_properties->bucket_type]);
    c_tag_field_name_splitter class_name(campaign_metagame_bucket_class_with_none_enum.strings[object_properties->bucket_class]);
    csnzprintf(buffer, buffer_size, "%s %s", type_name.get_field_name().get_elements(), class_name.get_field_name().get_elements());
    return buffer;
}

c_tag_field_name_splitter::c_tag_field_name_splitter(char const * name)
{
    if (name)
    {
        char const * field_name_end = tag_field_name_find_end(name);
        m_field_name = make_wrapped_array(name, field_name_end);
        if (*field_name_end == '{')
        {
            char const * description = field_name_end + 1;
            char const * description_end = find_tag_string_end_explicit(description, "{}");
            if (*description_end == '}')
                m_description = make_wrapped_array(description, description_end);
        }
    }
}

c_wrapped_array<char const> const & c_tag_field_name_splitter::get_field_name(void) const
{
    return m_field_name;
}

bool postprocess_specialized_incident_object_properties_block(long tag_index, void * address, bool new_tag)
{
    if (!new_tag)
    {
        s_specialized_incident_object_properties_definition * properties =
            static_cast<s_specialized_incident_object_properties_definition *>(address);
        properties->bucket_class = static_cast<char>(properties->bucket_class - 1);
        properties->bucket_type = static_cast<char>(properties->bucket_type - 1);
    }
    return true;
}

char * format_incident_accumulator_child_incident_block(
    long tag_index, __int64 locator, s_tag_block * block, long element_index, char * buffer, long buffer_size)
{
    s_incident_accumulator_child_incident_definition const * child =
        static_cast<s_incident_accumulator_child_incident_definition const *>(tag_block_get_element_with_size(
            block, element_index, sizeof(s_incident_accumulator_child_incident_definition)));
    csnzprintf(buffer, buffer_size, "%d %s", child->count, string_id_get_string_const(child->incident_name));
    return buffer;
}

bool postprocess_incident_global_properties(long tag_index, void * address, bool new_tag)
{
    s_incident_global_properties_definition * incident_global_properties =
        static_cast<s_incident_global_properties_definition *>(address);
    tag_block_delete_all_elements(&incident_global_properties->default_incident_block);
    tag_block_add_element(&incident_global_properties->default_incident_block);
    assert_tag_debug_untracked_jul_11_2011(799, incident_global_properties->default_incident_block.count==1);
    s_incident_definition * default_incident_definition = static_cast<s_incident_definition *>(tag_block_get_element_with_size(
        &incident_global_properties->default_incident_block, 0, sizeof(s_incident_definition)));
    default_incident_definition->name = 1;
    return true;
}
