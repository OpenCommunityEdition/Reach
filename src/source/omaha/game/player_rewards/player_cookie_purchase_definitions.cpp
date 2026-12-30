/* ---------- headers */

#include "omaha\game\player_rewards\player_cookie_purchase_definitions.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "omaha\game\player_rewards\player_cookie_purchases.h"
#include "omaha\interface\user_interface.h"
#include "omaha\main\main_game.h"
#include "omaha\memory\crc.h"
#include "omaha\scenario\scenario.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\player_rewards\\player_cookie_purchase_definitions.cpp"

/* ---------- globals */

static s_tag_struct_legacy_vtable const purchase_definition_reference_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_definition_reference_struct_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_definition_reference_struct_vtable_shim(
    &purchase_definition_reference_struct_legacy_vtable,
    &purchase_definition_reference_struct_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_prerequisite_grade_definition_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_prerequisite_grade_definition_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_prerequisite_grade_definition_block_struct_definition_vtable_shim(
    &purchase_prerequisite_grade_definition_block_struct_definition_legacy_vtable,
    &purchase_prerequisite_grade_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_prerequisite_purchased_item_definition_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_prerequisite_purchased_item_definition_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_prerequisite_purchased_item_definition_block_struct_definition_vtable_shim(
    &purchase_prerequisite_purchased_item_definition_block_struct_definition_legacy_vtable,
    &purchase_prerequisite_purchased_item_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_prerequisites_unlockable_definition_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_prerequisites_unlockable_definition_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_prerequisites_unlockable_definition_block_struct_definition_vtable_shim(
    &purchase_prerequisites_unlockable_definition_block_struct_definition_legacy_vtable,
    &purchase_prerequisites_unlockable_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_prerequisites_definition_block_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_prerequisites_definition_block_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_prerequisites_definition_block_vtable_shim(
    &purchase_prerequisites_definition_block_legacy_vtable,
    &purchase_prerequisites_definition_block_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_player_appearance_effect_model_permutation_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_player_appearance_effect_model_permutation_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_player_appearance_effect_model_permutation_block_struct_definition_vtable_shim(
    &purchase_player_appearance_effect_model_permutation_block_struct_definition_legacy_vtable,
    &purchase_player_appearance_effect_model_permutation_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_player_appearance_effect_non_model_permutation_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_player_appearance_effect_non_model_permutation_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_player_appearance_effect_non_model_permutation_block_struct_definition_vtable_shim(
    &purchase_player_appearance_effect_non_model_permutation_block_struct_definition_legacy_vtable,
    &purchase_player_appearance_effect_non_model_permutation_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_player_appearance_effect_visor_tint_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_player_appearance_effect_visor_tint_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_player_appearance_effect_visor_tint_block_struct_definition_vtable_shim(
    &purchase_player_appearance_effect_visor_tint_block_struct_definition_legacy_vtable,
    &purchase_player_appearance_effect_visor_tint_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_player_appearance_effect_emblem_index_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_player_appearance_effect_emblem_index_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_player_appearance_effect_emblem_index_block_struct_definition_vtable_shim(
    &purchase_player_appearance_effect_emblem_index_block_struct_definition_legacy_vtable,
    &purchase_player_appearance_effect_emblem_index_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_player_appearance_effect_voice_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_player_appearance_effect_voice_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_player_appearance_effect_voice_block_struct_definition_vtable_shim(
    &purchase_player_appearance_effect_voice_block_struct_definition_legacy_vtable,
    &purchase_player_appearance_effect_voice_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const purchase_player_appearance_struct_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const purchase_player_appearance_struct_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim purchase_player_appearance_struct_vtable_shim(
    &purchase_player_appearance_struct_legacy_vtable,
    &purchase_player_appearance_struct_manual_fixup);

static s_tag_struct_legacy_vtable const cookie_purchase_definition_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cookie_purchase_definition_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim cookie_purchase_definition_block_struct_definition_vtable_shim(
    &cookie_purchase_definition_block_struct_definition_legacy_vtable,
    &cookie_purchase_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cookie_purchase_definition_reference_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cookie_purchase_definition_reference_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim cookie_purchase_definition_reference_block_struct_definition_vtable_shim(
    &cookie_purchase_definition_reference_block_struct_definition_legacy_vtable,
    &cookie_purchase_definition_reference_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cookie_purchase_family_definition_block_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cookie_purchase_family_definition_block_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim cookie_purchase_family_definition_block_struct_definition_vtable_shim(
    &cookie_purchase_family_definition_block_struct_definition_legacy_vtable,
    &cookie_purchase_family_definition_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cookie_purchase_external_unlockable_block_definition_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cookie_purchase_external_unlockable_block_definition_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim cookie_purchase_external_unlockable_block_definition_struct_definition_vtable_shim(
    &cookie_purchase_external_unlockable_block_definition_struct_definition_legacy_vtable,
    &cookie_purchase_external_unlockable_block_definition_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const cookie_purchase_globals_struct_definition_legacy_vtable = {};
static s_tag_struct_manual_fixup_definition const cookie_purchase_globals_struct_definition_manual_fixup = { NULL, NULL };
static c_legacy_tag_struct_vtable_shim cookie_purchase_globals_struct_definition_vtable_shim(
    &cookie_purchase_globals_struct_definition_legacy_vtable,
    &cookie_purchase_globals_struct_definition_manual_fixup);

static bool cookie_purchase_globals_postprocess(long tag_index, bool for_editor);

s_tag_group_legacy_vtable legacy_cookie_purchase_globals_vtable =
{
    cookie_purchase_globals_postprocess,
    NULL,
    NULL,
    NULL
};
s_tag_group_stream_definition legacy_cookie_purchase_globals_stream_definition;
s_tag_group_sync_definition legacy_cookie_purchase_globals_xsync_declaration;
c_legacy_tag_group_vtable_shim legacy_cookie_purchase_globals_vtable_shim(
    &legacy_cookie_purchase_globals_vtable,
    &legacy_cookie_purchase_globals_stream_definition,
    &legacy_cookie_purchase_globals_xsync_declaration);

/* ---------- private prototypes */

static s_cookie_purchase_globals_definition const * cookie_purchase_globals_try_and_get(void);
static long find_unnamed_family_index(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category);
static s_purchasable_family_handle find_unnamed_family(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category);
static s_purchasable_family_handle build_family_handle(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category, long family_index);
static s_purchasable_family_handle build_family_handle_from_item_handle(s_purchasable_item_handle item_handle);
static long cookie_purchase_get_family_count_in_category_internal(c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category);
static bool is_external_unlockable_item_unlocked(s_tag_block const * unlockables_block, unsigned long unlock_flags, long item_absolute_index);
static bool is_item_externally_unlockable(s_tag_block const * unlockables_block, long item_absolute_index);

/* ---------- public code */

s_purchasable_item_handle::s_purchasable_item_handle(void)
{
    set_invalid();
}

bool s_purchasable_item_handle::operator==(s_purchasable_item_handle const & other) const
{
    bool result = category == other.category
        && family_index == other.family_index
        && item_index == other.item_index;
    return result;
}

bool s_purchasable_item_handle::is_valid(void)
{
    bool result = category != _purchase_category_none
        && family_index != NONE
        && item_index != NONE;
    return result;
}

void s_purchasable_item_handle::set_invalid(void)
{
    category = _purchase_category_none;
    family_index = 0xFF;
    item_index = 0xFF;
}

s_purchasable_family_handle::s_purchasable_family_handle(void)
{
    set_invalid();
}

bool s_purchasable_family_handle::operator==(s_purchasable_family_handle const & other) const
{
    bool result = category == other.category
        && family_index == other.family_index;
    return result;
}

bool s_purchasable_family_handle::is_valid(void)
{
    bool result = category != _purchase_category_none
        && family_index != NONE;
    return result;
}

void s_purchasable_family_handle::set_invalid(void)
{
    category = _purchase_category_none;
    family_index = 0xFF;
}

long cookie_purchase_get_top_level_item_count_in_category(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category)
{
    long result = 0;

    if (category.in_range())
    {
        s_purchasable_family_handle family_handle = find_unnamed_family(category);
        if (family_handle.is_valid())
        {
            s_cookie_purchase_family_definition const * family_definition = cookie_purchase_family_get_definition(family_handle);
            result = family_definition->purchasable_item_index.count;
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:cookie_purchase: Out of range category provided.");
    }

    return result;
}

s_purchasable_item_handle cookie_purchase_get_top_level_item_handle(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category,
    long item_index)
{
    s_purchasable_item_handle result;

    if (category.in_range())
    {
        s_purchasable_family_handle family_handle = find_unnamed_family(category);
        if (family_handle.is_valid())
        {
            result = cookie_purchase_get_family_item_handle(family_handle, item_index);
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:cookie_purchase: Out of range category provided.");
    }

    return result;
}

long cookie_purchase_get_family_count_in_category(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category)
{
    long result = 0;

    if (category.in_range())
    {
        result = cookie_purchase_get_family_count_in_category_internal(category);
        if (find_unnamed_family_index(category) != NONE)
        {
            result--;
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:cookie_purchase: Out of range category provided.");
    }

    return result;
}

s_purchasable_family_handle cookie_purchase_get_family_handle(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category,
    long family_index)
{
    s_purchasable_family_handle result;

    if (category.in_range())
    {
        result.category = category;
        result.family_index = static_cast<unsigned char>(family_index);

        long unnamed_family_index = find_unnamed_family_index(category);
        if (unnamed_family_index != NONE && result.family_index >= unnamed_family_index)
        {
            result.family_index = static_cast<unsigned char>(result.family_index + 1);
        }
    }
    else
    {
        generate_event(_event_error, "player_rewards:cookie_purchase: Out of range category provided.");
    }

    return result;
}

s_purchasable_item_handle cookie_purchase_get_family_item_handle(
    s_purchasable_family_handle family_handle,
    long item_index)
{
    s_purchasable_item_handle result;
    result.category = family_handle.category;
    result.family_index = family_handle.family_index;
    result.item_index = static_cast<unsigned char>(item_index);
    return result;
}

long cookie_purchase_get_global_item_count(void)
{
    long result = 0;
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    if (globals != NULL)
    {
        result = globals->purchasable_items.count;
    }
    return result;
}

s_cookie_purchase_definition const * cookie_purchase_global_item_get_definition(long item_absolute_index)
{
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    s_cookie_purchase_definition const * result = static_cast<s_cookie_purchase_definition const *>(
        tag_block_get_element_with_size(&globals->purchasable_items, item_absolute_index, sizeof(s_cookie_purchase_definition)));
    return result;
}

s_cookie_purchase_family_definition const * cookie_purchase_family_get_definition(s_purchasable_family_handle family_handle)
{
    s_cookie_purchase_family_definition const * result = NULL;
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    if (globals != NULL)
    {
        if (family_handle.category >= 0
            && static_cast<unsigned long>(family_handle.category) < k_purchase_category_count
            && family_handle.family_index >= 0
            && family_handle.family_index < globals->purchasable_families_by_category[family_handle.category].count)
        {
            result = static_cast<s_cookie_purchase_family_definition const *>(
                tag_block_get_element_with_size(
                    &globals->purchasable_families_by_category[family_handle.category],
                    family_handle.family_index,
                    sizeof(s_cookie_purchase_family_definition)));
        }
    }
    if (result == NULL)
    {
        generate_event(
            _event_error,
            "player_rewards:cookie_purchase: Invalid family handle in cookie_purchase_family_get_definition. (%d/%d)",
            family_handle.category,
            family_handle.family_index);
    }
    return result;
}

long cookie_purchase_get_family_item_count(s_purchasable_family_handle family_handle)
{
    long result = 0;
    if (s_cookie_purchase_family_definition const * family_definition = cookie_purchase_family_get_definition(family_handle))
    {
        result = family_definition->purchasable_item_index.count;
    }
    return result;
}

s_cookie_purchase_definition const * cookie_purchase_item_get_definition(s_purchasable_item_handle item_handle)
{
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    s_cookie_purchase_definition const * result = NULL;

    if (globals != NULL && item_handle.category != _purchase_category_none)
    {
        s_purchasable_family_handle family_handle = build_family_handle_from_item_handle(item_handle);
        s_cookie_purchase_family_definition const * family =
            cookie_purchase_family_get_definition(family_handle);
        if (family != NULL)
        {
            if (item_handle.item_index >= 0 && item_handle.item_index < family->purchasable_item_index.count)
            {
                s_cookie_purchase_definition_reference const * ref =
                    static_cast<s_cookie_purchase_definition_reference const *>(
                        tag_block_get_element_with_size(
                            &family->purchasable_item_index,
                            item_handle.item_index,
                            sizeof(s_cookie_purchase_definition_reference)));
                if (ref->item_reference >= 0 && ref->item_reference < globals->purchasable_items.count)
                {
                    result = static_cast<s_cookie_purchase_definition const *>(
                        tag_block_get_element_with_size(
                            &globals->purchasable_items,
                            ref->item_reference,
                            sizeof(s_cookie_purchase_definition)));
                }
                else
                {
                    generate_event(
                        _event_error,
                        "player_rewards: item within family refers to an item in the global list that does not exist. (%d not in [%d, %d])",
                        ref->item_reference,
                        0,
                        globals->purchasable_items.count);
                }
            }
            else
            {
                generate_event(
                    _event_error,
                    "player_rewards: item index is out of range of the specified family (%d not in [%d, %d])",
                    item_handle.item_index,
                    0,
                    family->purchasable_item_index.count);
            }
        }
        else
        {
            generate_event(
                _event_error,
                "player_rewards: family index invalid (%d not in [%d, %d])",
                item_handle.family_index,
                0,
                globals->purchasable_families_by_category[item_handle.category].count);
        }
    }

    return result;
}

long cookie_purchase_item_get_absolute_index(s_purchasable_item_handle item_handle)
{
    long absolute_index = 0;
    s_purchasable_family_handle family_handle = build_family_handle_from_item_handle(item_handle);

    assert_tag_debug_untracked_jul_11_2011(291, item_handle.is_valid());
    assert_tag_debug_untracked_jul_11_2011(292, family_handle.is_valid());

    if (family_handle.is_valid())
    {
        s_cookie_purchase_family_definition const * family_definition = cookie_purchase_family_get_definition(family_handle);
        vassert_tag_debug_untracked_jul_11_2011(
            298,
            (item_handle.item_index >= 0 && item_handle.item_index < family_definition->purchasable_item_index.count),
            "VALID_INDEX(item_handle.item_index, family->purchasable_item_index.count)");
        s_cookie_purchase_definition_reference const * purchase_reference =
            static_cast<s_cookie_purchase_definition_reference const *>(
                tag_block_get_element_with_size(
                    &family_definition->purchasable_item_index,
                    item_handle.item_index,
                    sizeof(s_cookie_purchase_definition_reference)));
        absolute_index = purchase_reference->item_reference;
    }

    return absolute_index;
}

unsigned long cookie_purchase_definition_generate_checksum(void)
{
    s_cookie_purchase_globals_definition const * cookie_data = cookie_purchase_globals_try_and_get();
    unsigned long checksum = crc_new();

    if (cookie_data != NULL)
    {
        checksum = fast_checksum(checksum, &cookie_data->purchasable_items.count);
        for (unsigned long category_index = 0; category_index < k_purchase_category_count; category_index++)
        {
            checksum = fast_checksum(checksum, &cookie_data->purchasable_families_by_category[category_index].count);
        }
        for (long item_index = 0; item_index < cookie_data->purchasable_items.count; item_index++)
        {
            s_cookie_purchase_definition const * definition =
                static_cast<s_cookie_purchase_definition const *>(
                    tag_block_get_element_with_size(
                        &cookie_data->purchasable_items,
                        item_index,
                        sizeof(s_cookie_purchase_definition)));
            checksum = fast_checksum(checksum, &definition->cookie_cost);
        }
    }

    return checksum;
}

long cookie_purchase_get_string_id_for_purchase_category(e_purchase_category category)
{
    long result = k_string_id_invalid;

    switch (category)
    {
    case 0:
        result = 0x2015D;
        break;
    case 1:
        result = 0x2015E;
        break;
    case 2:
        result = 0x2015F;
        break;
    case 3:
        result = 0xC1;
        break;
    case 4:
        result = 0x2018D;
        break;
    case 5:
        result = 0x2018E;
        break;
    case 6:
        result = 0x2018F;
        break;
    case 7:
        result = 0x20190;
        break;
    case 8:
        result = 0x20192;
        break;
    case 9:
        result = 0x20193;
        break;
    case 10:
        result = 0x20614;
        break;
    case 11:
        result = 0x20615;
        break;
    case 12:
        result = 0x20194;
        break;
    }

    return result;
}

bool cookie_purchase_item_unlocked_by_dlc(unsigned long dlc_unlock_flags, long item_absolute_index)
{
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    return globals != NULL ? is_external_unlockable_item_unlocked(&globals->dlc_unlockables, dlc_unlock_flags, item_absolute_index) : false;
}

bool cookie_purchase_item_can_be_unlocked_by_dlc(long item_absolute_index)
{
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    return globals != NULL ? is_item_externally_unlockable(&globals->dlc_unlockables, item_absolute_index) : false;
}

bool cookie_purchase_item_unlocked_by_waypoint(unsigned long waypoint_unlock_flags, long item_absolute_index)
{
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    return globals != NULL ? is_external_unlockable_item_unlocked(&globals->waypoint_unlockables, waypoint_unlock_flags, item_absolute_index) : false;
}

/* ---------- private code */

static s_cookie_purchase_globals_definition const * cookie_purchase_globals_try_and_get(void)
{
    s_cookie_purchase_globals_definition const * result = NULL;
    if (main_game_loaded_map())
    {
        s_user_interface_tag_globals const * ui_globals;
        {
            c_game_tag_defense_push_scope scope(false);
            ui_globals = user_interface_tag_globals_try_and_get();
            if (ui_globals != NULL && ui_globals->cookie_purchase_globals.index != NONE)
            {
                result = static_cast<s_cookie_purchase_globals_definition const *>(
                    tag_get(COOKIE_PURCHASE_GLOBALS_DEFINITION_TAG, ui_globals->cookie_purchase_globals.index));
            }
        }
    }
    return result;
}

static long find_unnamed_family_index(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category)
{
    long result = NONE;

    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();
    if (globals != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(505, category.in_range());
        if (category.in_range())
        {
            long family_count = cookie_purchase_get_family_count_in_category_internal(category);
            for (long family_index = 0; family_index < family_count; family_index++)
            {
                s_purchasable_family_handle family_handle = build_family_handle(category, family_index);
                s_cookie_purchase_family_definition const * family_definition = cookie_purchase_family_get_definition(family_handle);
                if (family_definition->display_name == _string_id_empty_string)
                {
                    result = family_index;
                    break;
                }
            }
        }
        else
        {
            generate_event(_event_error, "player_rewards:cookie_purchase: Out of range category provided.");
        }
    }

    return result;
}

static s_purchasable_family_handle find_unnamed_family(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category)
{
    s_purchasable_family_handle result;

    assert_tag_debug_untracked_jul_11_2011(539, category.in_range());
    if (category.in_range())
    {
        long unnamed_family_index = find_unnamed_family_index(category);
        if (unnamed_family_index != NONE)
        {
            result.category = category;
            result.family_index = static_cast<unsigned char>(unnamed_family_index);
        }
    }

    return result;
}

static s_purchasable_family_handle build_family_handle(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category,
    long family_index)
{
    s_purchasable_family_handle result;

    assert_tag_debug_untracked_jul_11_2011(559, category.in_range());
    result.category = category;
    result.family_index = static_cast<unsigned char>(family_index);
    return result;
}

static s_purchasable_family_handle build_family_handle_from_item_handle(s_purchasable_item_handle item_handle)
{
    return build_family_handle(item_handle.category, item_handle.family_index);
}

static long cookie_purchase_get_family_count_in_category_internal(
    c_enum<e_purchase_category, char, _purchase_category_none, k_purchase_category_count> category)
{
    long result = 0;
    s_cookie_purchase_globals_definition const * globals = cookie_purchase_globals_try_and_get();

    if (globals != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(581, category.in_range());
        if (category.in_range())
        {
            result = globals->purchasable_families_by_category[category].count;
        }
        else
        {
            generate_event(_event_error, "player_rewards:cookie_purchase: Out of range category provided.");
        }
    }

    return result;
}

static bool is_external_unlockable_item_unlocked(
    s_tag_block const * unlockables_block,
    unsigned long unlock_flags,
    long item_absolute_index)
{
    bool unlocked = false;

    for (long unlockable_index = 0; unlockable_index < unlockables_block->count && !unlocked; unlockable_index++)
    {
        if ((unlock_flags & 1) != 0)
        {
            s_cookie_purchase_external_unlockable_definition const * unlockable =
                static_cast<s_cookie_purchase_external_unlockable_definition const *>(
                    tag_block_get_element_with_size(
                        unlockables_block,
                        unlockable_index,
                        sizeof(s_cookie_purchase_external_unlockable_definition)));
            for (long item_index = 0; item_index < unlockable->purchasable_items.count; item_index++)
            {
                s_cookie_purchase_definition_reference const * ref =
                    static_cast<s_cookie_purchase_definition_reference const *>(
                        tag_block_get_element_with_size(
                            &unlockable->purchasable_items,
                            item_index,
                            sizeof(s_cookie_purchase_definition_reference)));
                if (ref->item_reference == item_absolute_index)
                {
                    unlocked = true;
                    break;
                }
            }
        }
        unlock_flags >>= 1;
    }

    return unlocked;
}

static bool is_item_externally_unlockable(s_tag_block const * unlockables_block, long item_absolute_index)
{
    bool unlockable_found = false;

    for (long unlockable_index = 0; unlockable_index < unlockables_block->count && !unlockable_found; unlockable_index++)
    {
        s_cookie_purchase_external_unlockable_definition const * unlockable =
            static_cast<s_cookie_purchase_external_unlockable_definition const *>(
                tag_block_get_element_with_size(
                    unlockables_block,
                    unlockable_index,
                    sizeof(s_cookie_purchase_external_unlockable_definition)));
        for (long item_index = 0; item_index < unlockable->purchasable_items.count; item_index++)
        {
            s_cookie_purchase_definition_reference const * ref =
                static_cast<s_cookie_purchase_definition_reference const *>(
                    tag_block_get_element_with_size(
                        &unlockable->purchasable_items,
                        item_index,
                        sizeof(s_cookie_purchase_definition_reference)));
            if (ref->item_reference == item_absolute_index)
            {
                unlockable_found = true;
                break;
            }
        }
    }

    return unlockable_found;
}

static bool cookie_purchase_globals_postprocess(long tag_index, bool for_editor)
{
    s_cookie_purchase_globals_definition * globals =
        static_cast<s_cookie_purchase_globals_definition *>(
            tag_get(COOKIE_PURCHASE_GLOBALS_DEFINITION_TAG, tag_index));
    generate_event(_event_verbose, "cookie_purchase_globals_postprocess: %d purchasable items", globals->purchasable_items.count);
    return true;
}
