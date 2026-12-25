#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\scenario\\scenario_load_parameters.cpp"

/* ---------- headers */

#include "omaha\scenario\scenario_load_parameters.h"

#include <ctype.h>
#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\tag_files\tag_group_definitions.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

char g_scenario_load_path[256];
bool g_scenario_load_in_progress;

static s_tag_struct_legacy_vtable global_scenario_load_parameters_block_struct_definition_legacy_vtable;
static s_tag_struct_manual_fixup_definition global_scenario_load_parameters_block_struct_definition_manual_fixup;
static c_legacy_tag_struct_vtable_shim global_scenario_load_parameters_block_struct_definition_vtable_shim(&global_scenario_load_parameters_block_struct_definition_legacy_vtable, &global_scenario_load_parameters_block_struct_definition_manual_fixup);

/* ---------- public code */

void scenario_load_parameters_begin(char const * scenario_path)
{
    assert_tag_debug_untracked_jul_11_2011(56, scenario_path);
    assert_tag_debug_untracked_jul_11_2011(57, !g_scenario_load_in_progress);

    csstrnzcpy(g_scenario_load_path, scenario_path, sizeof(g_scenario_load_path));
    g_scenario_load_in_progress = true;
}

void scenario_load_parameters_end(void)
{
    assert_tag_debug_untracked_jul_11_2011(68, g_scenario_load_in_progress);

    g_scenario_load_in_progress = false;
}

s_scenario_load_parameters const * scenario_load_parameters_get(long tag_index, s_tag_block const * parameters_block)
{
    s_scenario_load_parameters const * result = NULL;

    assert_tag_debug_untracked_jul_11_2011(80, parameters_block);

    if (g_scenario_load_in_progress)
    {
        for (long index = 0; index < parameters_block->count; index++)
        {
            s_scenario_load_parameters const * parameters = static_cast<s_scenario_load_parameters const *>(tag_block_get_element_with_size(parameters_block, index, sizeof(s_scenario_load_parameters)));

            if (parameters->scenario.name_length > 0 && strncmp(parameters->scenario.name, g_scenario_load_path, sizeof(g_scenario_load_path)) == 0)
            {
                if (result == NULL)
                {
                    result = parameters;
                }
                else
                {
                    generate_event(_event_error, "tag %s has more than one parameters block for scenario %s!", tag_get_name(tag_index), g_scenario_load_path);
                    break;
                }
            }
        }
    }

    return result;
}

bool scenario_load_parameters_parse_string(s_tag_data const * parameters_text, long * string_offset, long command_buffer_length, char * command_buffer, long argument_buffer_length, char * argument_buffer)
{
    bool result = false;

    assert_tag_debug_untracked_jul_11_2011(121, parameters_text);
    assert_tag_debug_untracked_jul_11_2011(122, string_offset);
    assert_tag_debug_untracked_jul_11_2011(123, command_buffer_length>0);
    assert_tag_debug_untracked_jul_11_2011(124, command_buffer);
    assert_tag_debug_untracked_jul_11_2011(125, argument_buffer_length>0);
    assert_tag_debug_untracked_jul_11_2011(126, argument_buffer);

    if (parameters_text->size - *string_offset > 1)
    {
        assert_tag_debug_untracked_jul_11_2011(132, parameters_text->address);

        char const * text = static_cast<char const *>(parameters_text->address) + *string_offset;

        while (*text && isspace(*text))
        {
            text++;
        }

        char const * command = text;
        long command_length = 0;
        while (*text && !isspace(*text))
        {
            text++;
            command_length++;
        }
        command_length = CEILING(command_length, command_buffer_length - 1);
        csstrnzcpy(command_buffer, command, command_length + 1);

        while (*text && *text != '\r' && *text != '\n' && isspace(*text))
        {
            text++;
        }

        char const * argument = text;
        long arguments_length = 0;
        while (*text && *text != '\r' && *text != '\n')
        {
            text++;
            arguments_length++;
        }
        arguments_length = CEILING(arguments_length, argument_buffer_length - 1);
        csstrnzcpy(argument_buffer, argument, arguments_length + 1);

        while (arguments_length > 0 && isspace(argument_buffer[arguments_length - 1]))
        {
            arguments_length--;
            argument_buffer[arguments_length] = 0;
        }

        *string_offset = text - static_cast<char const *>(parameters_text->address);
        result = command_buffer[0] != 0;
    }

    return result;
}

/* ---------- private code */

/* ---------- reverse engineering */

// struct s_tag_struct_definition global_scenario_load_parameters_block_struct_definition; // "?global_scenario_load_parameters_block_struct_definition@@3Us_tag_struct_definition@@A"
// struct s_tag_block_definition global_scenario_load_parameters_block; // "?global_scenario_load_parameters_block@@3Us_tag_block_definition@@A"
