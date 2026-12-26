/* ---------- headers */

#include "omaha\game\challenges\challenge_definition_iterator.h"

#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\game\game_globals.h"
#include "omaha\scenario\scenario.h"
#include "omaha\tag_files\string_ids.h"
#include "omaha\tag_files\tag_group_definitions.h"

/* ---------- globals */

static s_tag_struct_legacy_vtable const challenge_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const challenge_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim challenge_block_struct_definition_vtable_shim(
    &challenge_block_struct_definition_vtable, &challenge_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const challenge_category_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const challenge_category_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim challenge_category_block_struct_definition_vtable_shim(
    &challenge_category_block_struct_definition_vtable, &challenge_category_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const challenge_globals_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const challenge_globals_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim challenge_globals_definition_struct_definition_vtable_shim(
    &challenge_globals_definition_struct_definition_vtable, &challenge_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_challenge_globals_definition_vtable = { challenge_globals_postprocess };
s_tag_group_stream_definition legacy_challenge_globals_definition_stream_definition = {};
s_tag_group_sync_definition legacy_challenge_globals_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_challenge_globals_definition_vtable_shim(
    &legacy_challenge_globals_definition_vtable,
    &legacy_challenge_globals_definition_stream_definition,
    &legacy_challenge_globals_definition_xsync_declaration);

/* ---------- public code */

c_challenge_definition_iterator::c_challenge_definition_iterator(s_challenge_globals_definition const * globals)
{
    m_challenge_index = NONE;
    m_category_index = NONE;
    m_globals = globals;
}

bool c_challenge_definition_iterator::next(void)
{
    bool found = false;
    if (m_globals)
    {
        bool searching = true;
        m_challenge_index += 1;
        if (m_category_index == NONE)
        {
            m_category_index = 0;
            m_challenge_index = 0;
        }
        while (!found && searching)
        {
            if (VALID_INDEX(m_category_index, m_globals->challenge_categories.count))
            {
                s_challenge_category_definition const * category = static_cast<s_challenge_category_definition const *>(
                    tag_block_get_element_with_size(&m_globals->challenge_categories, m_category_index, sizeof(s_challenge_category_definition)));
                if (VALID_INDEX(m_challenge_index, category->challenges.count))
                    found = true;
                else
                {
                    m_category_index = static_cast<short>(m_category_index + 1);
                    m_challenge_index = 0;
                }
            }
            else
                searching = false;
        }
    }
    return found;
}

s_challenge_definition const * c_challenge_definition_iterator::get(void)
{
    s_challenge_definition const * challenge = static_cast<s_challenge_definition const *>(
        tag_block_get_element_with_size(&get_category()->challenges, m_challenge_index, sizeof(s_challenge_definition)));
    return challenge;
}

s_challenge_category_definition const * c_challenge_definition_iterator::get_category(void)
{
    s_challenge_category_definition const * category = static_cast<s_challenge_category_definition const *>(
        tag_block_get_element_with_size(&m_globals->challenge_categories, m_category_index, sizeof(s_challenge_category_definition)));
    return category;
}

s_challenge_definition const * challenge_definition_find(long challenge_name)
{
    s_challenge_definition const * result = NULL;
    if (s_challenge_globals_definition const * globals = challenge_globals_definition_try_and_get())
    {
        c_challenge_definition_iterator iterator(globals);
        while (iterator.next())
        {
            if (iterator.get()->challenge_name == challenge_name)
            {
                result = iterator.get();
                break;
            }
        }
    }
    return result;
}

s_challenge_globals_definition const * challenge_globals_definition_try_and_get(void)
{
    s_challenge_globals_definition const * result = NULL;
    {
        c_game_tag_defense_push_scope tag_defense(false);
        s_game_globals const * game_globals = scenario_try_and_get_game_globals();
        if (game_globals && game_globals->challenge_globals.index != NONE)
            result = static_cast<s_challenge_globals_definition const *>(tag_get(CHALLENGE_GLOBALS_DEFINITION_TAG, game_globals->challenge_globals.index));
        return result;
    }
}

s_challenge_category_definition const * challenge_category_definition_try_and_get(long category_index)
{
    s_challenge_category_definition const * result = NULL;
    if (s_challenge_globals_definition const * globals = challenge_globals_definition_try_and_get())
    {
        if (VALID_INDEX(category_index, globals->challenge_categories.count))
            result = static_cast<s_challenge_category_definition const *>(
                tag_block_get_element_with_size(&globals->challenge_categories, category_index, sizeof(s_challenge_category_definition)));
        else
            generate_event(_event_error, "challenges: challenge_category_definition_try_and_get() fed invalid category index (lsp?).");
    }
    return result;
}

s_challenge_definition const * challenge_definition_try_and_get(long category_index, long challenge_index)
{
    s_challenge_definition const * result = NULL;
    if (s_challenge_globals_definition const * globals = challenge_globals_definition_try_and_get())
    {
        if (VALID_INDEX(category_index, globals->challenge_categories.count))
        {
            s_challenge_category_definition const * category = static_cast<s_challenge_category_definition const *>(
                tag_block_get_element_with_size(&globals->challenge_categories, category_index, sizeof(s_challenge_category_definition)));
            if (VALID_INDEX(challenge_index, category->challenges.count))
                result = static_cast<s_challenge_definition const *>(
                    tag_block_get_element_with_size(&category->challenges, challenge_index, sizeof(s_challenge_definition)));
            else
                generate_event(_event_error, "challenges: challenge_definition_try_and_get() fed invalid challenge index (lsp?).");
        }
        else
            generate_event(_event_error, "challenges: challenge_definition_try_and_get() fed invalid category index (lsp?).");
    }
    return result;
}

bool challenge_globals_postprocess(long tag_index, bool for_editor)
{
    s_challenge_globals_definition const * globals = static_cast<s_challenge_globals_definition const *>(
        tag_get(CHALLENGE_GLOBALS_DEFINITION_TAG, tag_index));
    c_challenge_definition_iterator iterator(globals);
    while (iterator.next())
    {
        s_challenge_definition const * challenge = iterator.get();
        c_challenge_definition_iterator other_iterator(globals);
        while (other_iterator.next())
        {
            s_challenge_definition const * other_challenge = other_iterator.get();
            if (challenge != other_challenge && challenge->challenge_name == other_challenge->challenge_name &&
                challenge->challenge_name != k_string_id_invalid && challenge->challenge_name != 0)
            {
                generate_event(_event_warning,
                    "challenges: duplicate name found - challenge named %s found in both category %s and %s - both challenges may progress simultaneously! TELL LUKE SMITH.",
                    string_id_get(challenge->challenge_name),
                    string_id_get(iterator.get_category()->category_name),
                    string_id_get(other_iterator.get_category()->category_name));
            }
        }
    }
    return true;
}

