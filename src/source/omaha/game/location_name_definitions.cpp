#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\game\\location_name_definitions.cpp"

/* ---------- headers */

#include "core/corelib/cseries/cseries_asserts.h"
#include "core/corelib/cseries/cseries_events.h"
#include "core/corelib/cseries/cseries_macros.h"
#include "omaha/cseries/cseries.h"
#include "omaha/game/location_name_definitions.h"
#include "omaha/game/player_control.h"
#include "omaha/game/player_rewards/player_grade_definitions.h"
#include "omaha/game/players.h"
#include "omaha/objects/multiplayer_game_objects.h"
#include "omaha/objects/object_iterators.h"
#include "omaha/objects/objects.h"
#include "omaha/scenario/scenario.h"
#include "omaha/tag_files/string_ids.h"
#include "omaha/tag_files/tag_group_definitions.h"
#include "omaha/text/text_group.h"

/* ---------- prototypes */

extern long named_location_volumes_get_location_name_index_for_point(real_point3d const * point);
extern void output_message(char const * format, ...);

/* ---------- globals */

static s_tag_struct_legacy_vtable const location_name_block_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const location_name_block_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim location_name_block_struct_definition_vtable_shim(
    &location_name_block_struct_definition_vtable,
    &location_name_block_struct_definition_manual_fixup);

static s_tag_struct_legacy_vtable const location_name_globals_definition_struct_definition_vtable = {};
static s_tag_struct_manual_fixup_definition const location_name_globals_definition_struct_definition_manual_fixup = {};
static c_legacy_tag_struct_vtable_shim location_name_globals_definition_struct_definition_vtable_shim(
    &location_name_globals_definition_struct_definition_vtable,
    &location_name_globals_definition_struct_definition_manual_fixup);

s_tag_group_legacy_vtable legacy_location_name_globals_definition_vtable = {};
s_tag_group_stream_definition legacy_location_name_globals_definition_stream_definition = {};
s_tag_group_sync_definition legacy_location_name_globals_definition_xsync_declaration = {};
c_legacy_tag_group_vtable_shim legacy_location_name_globals_definition_vtable_shim(
    &legacy_location_name_globals_definition_vtable,
    &legacy_location_name_globals_definition_stream_definition,
    &legacy_location_name_globals_definition_xsync_declaration);

/* ---------- public code */

long location_names_get_name_count(void)
{
    s_location_name_globals_tag_definition const * globals = try_and_get_location_name_globals();
    {
        long count = 0;
        if (globals)
            count = globals->location_names.count;
        return count;
    }
}

void location_names_get_name_string(long string_id, c_static_wchar_string<256> * buffer)
{
    s_location_name_globals_tag_definition const * globals = try_and_get_location_name_globals();
    if (globals && globals->location_name_strings.index != NONE)
        string_list_get_normal_string(globals->location_name_strings.index, string_id, buffer, NULL);
}

long location_names_get_name_index_from_string_id(long string_id)
{
    long name_index = NONE;
    if (string_id != 0 && string_id != -1)
    {
        s_location_name_globals_tag_definition const * globals = try_and_get_location_name_globals();
        if (globals)
        {
            long count = globals->location_names.count;
            for (long index = 0; name_index == NONE && index < count; ++index)
            {
                s_location_name const * location_name = static_cast<s_location_name const *>(
                    tag_block_get_element_with_size(&globals->location_names, index, sizeof(s_location_name)));
                if (string_id == location_name->name)
                    name_index = index;
            }

            if (name_index == NONE)
            {
                generate_event(_event_error,
                    "scenario: location names: cannot find '%s' in the location_globals name list for this scenario",
                    string_id_get_string_const(string_id));
            }
        }
        else
        {
            generate_event(_event_error, "scenario: location names: no location name globals found.");
        }
    }

    if (name_index == NONE)
        name_index = 0;
    return name_index;
}

long location_names_get_name(long name_index)
{
    long name = NONE;
    s_location_name_globals_tag_definition const * globals = try_and_get_location_name_globals();
    if (globals && name_index >= 0 && name_index < globals->location_names.count)
    {
        s_location_name const * location_name = static_cast<s_location_name const *>(
            tag_block_get_element_with_size(&globals->location_names, name_index, sizeof(s_location_name)));
        name = location_name->name;
    }
    return name;
}

long location_names_get_name_index_for_player(long player_index)
{
    long name_index = NONE;
    float smallest_volume = 0.0f;
    {
        c_multiplayer_object_iterator<object_datum> iterator;
        iterator.begin(FLAG(_object_type_scenery), 0, FLAG(_object_iteration_match_named_location_area_bit));
        while (iterator.next())
        {
            s_multiplayer_object_properties const * multiplayer_properties = static_cast<s_multiplayer_object_properties const *>(
                object_header_block_get(iterator.get_index(), &iterator.get_datum()->object.multiplayer));
            assert_tag_debug_untracked_jul_11_2011(236, multiplayer_properties);

            {
                s_multiplayer_object_boundary_geometry_data boundary;
                multiplayer_object_calculate_boundary_geometry(iterator.get_index(), &boundary, false);
                if (player_in_multiplayer_object_boundary(player_index, &boundary))
                {
                    float volume = 0.0f;
                    switch (boundary.shape)
                    {
                    case _multiplayer_object_boundary_shape_sphere:
                        volume = static_cast<float>((4.0 / 3.0) * k_pi * boundary.width_or_radius *
                            boundary.width_or_radius * boundary.width_or_radius);
                        break;

                    case _multiplayer_object_boundary_shape_cylinder:
                        volume = k_pi * boundary.width_or_radius * boundary.width_or_radius *
                            (boundary.positive_height + boundary.negative_height);
                        break;

                    case _multiplayer_object_boundary_shape_box:
                        volume = boundary.width_or_radius * boundary.box_length *
                            (boundary.positive_height + boundary.negative_height);
                        break;

                    default:
                        halt_tag_debug_untracked_jul_11_2011(259, "unreachable");
                    }

                    if (name_index == NONE || volume < smallest_volume)
                    {
                        name_index = multiplayer_properties->location_name_index;
                        smallest_volume = volume;
                    }
                }
            }
        }
    }

    if (name_index == NONE && player_index != NONE && player_get(player_index)->unit_index != NONE)
    {
        real_point3d origin;
        object_get_origin_interpolated(player_get(player_index)->unit_index, &origin);
        name_index = named_location_volumes_get_location_name_index_for_point(&origin);
    }
    return name_index;
}

long location_names_get_name_index_for_point(real_point3d const * point)
{
    long name_index = NONE;
    float smallest_volume = 0.0f;
    {
        c_multiplayer_object_iterator<object_datum> iterator;
        iterator.begin(FLAG(_object_type_scenery), 0, FLAG(_object_iteration_match_named_location_area_bit));
        while (iterator.next())
        {
            s_multiplayer_object_properties const * multiplayer_properties = object_try_and_get_multiplayer(iterator.get_index());
            if (multiplayer_properties)
            {
                s_multiplayer_object_boundary_geometry_data boundary;
                multiplayer_object_calculate_boundary_geometry(iterator.get_index(), &boundary, false);
                if (point_in_multiplayer_object_boundary(point, &boundary))
                {
                    float volume = 0.0f;
                    switch (boundary.shape)
                    {
                    case _multiplayer_object_boundary_shape_sphere:
                        volume = static_cast<float>((4.0 / 3.0) * k_pi * boundary.width_or_radius *
                            boundary.width_or_radius * boundary.width_or_radius);
                        break;

                    case _multiplayer_object_boundary_shape_cylinder:
                        volume = k_pi * boundary.width_or_radius * boundary.width_or_radius *
                            (boundary.positive_height + boundary.negative_height);
                        break;

                    case _multiplayer_object_boundary_shape_box:
                        volume = boundary.width_or_radius * boundary.box_length *
                            (boundary.positive_height + boundary.negative_height);
                        break;

                    default:
                        halt_tag_debug_untracked_jul_11_2011(320, "unreachable");
                    }

                    if (name_index == NONE || volume < smallest_volume)
                    {
                        name_index = multiplayer_properties->location_name_index;
                        smallest_volume = volume;
                    }
                }
            }
        }
    }

    if (name_index == NONE)
        name_index = named_location_volumes_get_location_name_index_for_point(point);
    return name_index;
}

void location_names_print_hs(void)
{
    long count = location_names_get_name_count();
    for (long index = 0; index < count; ++index)
        output_message("%i: %s", index, string_id_get_string_const(location_names_get_name(index)));
}

s_location_name_globals_tag_definition const * try_and_get_location_name_globals(void)
{
    s_scenario_location_name_layout const * scenario = reinterpret_cast<s_scenario_location_name_layout const *>(global_scenario_get());
    s_location_name_globals_tag_definition const * globals = NULL;
    if (scenario->location_name_globals.index != NONE)
        globals = static_cast<s_location_name_globals_tag_definition const *>(tag_get('locs', scenario->location_name_globals.index));
    return globals;
}

