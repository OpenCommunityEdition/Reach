/* ---------- headers */

#include "omaha\ai\ai_orders.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\units\units.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

static char const * rule_type_enum_strings[k_trigger_condition_rule_type_count] =
{
    "A or greater alive",
    "A or fewer alive",
    "X or greater strength",
    "X or less strength",
    "If enemy sighted",
    "After A ticks",
    "If alerted by squad A",
    "Script ref TRUE",
    "Script ref FALSE",
    "If player in trigger volume",
    "If ALL players in trigger volume",
    "Combat status A or more",
    "Combat status A or less",
    "Arrived",
    "In vehicle",
    "Sighted player",
    "A or greater fighting",
    "A or fewer fighting",
    "Player within X world units",
    "Player shot more than X seconds ago",
    "Game safe to save",
};

static s_tag_struct_legacy_vtable order_completion_condition_struct_definition_legacy_vtable =
{
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    format_order_completion_condition,
    NULL,
};
static s_tag_struct_manual_fixup_definition order_completion_condition_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim order_completion_condition_struct_definition_vtable_shim(
    &order_completion_condition_struct_definition_legacy_vtable,
    &order_completion_condition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable secondary_zone_set_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition secondary_zone_set_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim secondary_zone_set_block_struct_definition_vtable_shim(
    &secondary_zone_set_block_struct_definition_legacy_vtable,
    &secondary_zone_set_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable triggers_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition triggers_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim triggers_block_struct_definition_vtable_shim(
    &triggers_block_struct_definition_legacy_vtable,
    &triggers_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable trigger_references_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition trigger_references_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim trigger_references_struct_definition_vtable_shim(
    &trigger_references_struct_definition_legacy_vtable,
    &trigger_references_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable order_ending_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition order_ending_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim order_ending_block_struct_definition_vtable_shim(
    &order_ending_block_struct_definition_legacy_vtable,
    &order_ending_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable secondary_set_trigger_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition secondary_set_trigger_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim secondary_set_trigger_block_struct_definition_vtable_shim(
    &secondary_set_trigger_block_struct_definition_legacy_vtable,
    &secondary_set_trigger_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable orders_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition orders_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim orders_block_struct_definition_vtable_shim(
    &orders_block_struct_definition_legacy_vtable,
    &orders_block_struct_definition_manual_fixup);

/* ---------- public code */

char * format_order_completion_condition(
    long tag_index,
    __int64 locator_offset,
    s_tag_block * block,
    long element_index,
    char * formatted_buffer,
    long buffer_size)
{
    s_trigger_condition * condition = static_cast<s_trigger_condition *>(
        tag_block_get_element_with_size(block, element_index, sizeof(s_trigger_condition)));

    if ((condition->flags & FLAG(_trigger_condition_not_bit)) != 0)
    {
        csnzprintf(formatted_buffer, buffer_size, "NOT %s", rule_type_enum_strings[condition->rule_type]);
    }
    else
    {
        csnzprintf(formatted_buffer, buffer_size, "%s", rule_type_enum_strings[condition->rule_type]);
    }

    return formatted_buffer;
}

/* ---------- private code */
