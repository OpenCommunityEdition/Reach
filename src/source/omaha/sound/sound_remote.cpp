#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_remote.cpp"

/* ---------- headers */

#include "omaha\sound\sound_remote.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_strings.h"
#include "omaha\memory\data_packet_groups.h"
#include "omaha\memory\data_packets.h"
#include "omaha\networking\tools\remote_command.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\sound_definitions.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_groups.h"

/* ---------- constants */

enum
{
    k_maximum_encoded_sound_command_length = 1024,
    k_maximum_decoded_sound_command_length = 1024,
    k_remote_sound_command_version = 1,
};

enum
{
    _sound_packet_class_command = 0,
    k_number_of_sound_packet_classes,
};

/* ---------- definitions */

/* ---------- prototypes */

bool process_looping_sound_command(long sound_command, long tag_index, void * command_data);
bool process_impulse_sound_command(long sound_command, long tag_index, void * command_data);
long sound_tag_load(unsigned long group_tag, char const * tag_name);

/* ---------- globals */

/* ---------- private variables */

static data_packet_field start_sound_command_packet_definition_fields[] =
{
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition start_sound_command_packet_definition =
{
    "start_sound_command_packet_definition",
    0,
    264,
    k_remote_sound_command_version,
    start_sound_command_packet_definition_fields,
};

static data_packet_field stop_sound_command_packet_definition_fields[] =
{
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_char, 1 },
    { __pack_pad, 3 },
    { __pack_end },
};

static data_packet_definition stop_sound_command_packet_definition =
{
    "stop_sound_command_packet_definition",
    0,
    264,
    k_remote_sound_command_version,
    stop_sound_command_packet_definition_fields,
};

static data_packet_field set_scale_sound_command_packet_definition_fields[] =
{
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_long, 1 },
    { __pack_end },
};

static data_packet_definition set_scale_sound_command_packet_definition =
{
    "set_scale_sound_command_packet_definition",
    0,
    264,
    k_remote_sound_command_version,
    set_scale_sound_command_packet_definition_fields,
};

static data_packet_field set_alternate_sound_command_packet_definition_fields[] =
{
    { __pack_long, 1 },
    { __pack_string, 256 },
    { __pack_char, 1 },
    { __pack_pad, 3 },
    { __pack_end },
};

static data_packet_definition set_alternate_sound_command_packet_definition =
{
    "set_alternate_sound_command_packet_definition",
    0,
    264,
    k_remote_sound_command_version,
    set_alternate_sound_command_packet_definition_fields,
};

static data_packet_group_packet remote_sound_command_packets_group_packets[k_number_of_remote_sound_commands] =
{
    { _sound_packet_class_command, &start_sound_command_packet_definition },
    { _sound_packet_class_command, &stop_sound_command_packet_definition },
    { _sound_packet_class_command, &set_scale_sound_command_packet_definition },
    { _sound_packet_class_command, &set_alternate_sound_command_packet_definition },
};

static data_packet_group_definition remote_sound_command_packets_group =
{
    "remote_sound_command_packets_group",
    k_number_of_remote_sound_commands,
    k_number_of_sound_packet_classes,
    k_maximum_decoded_sound_command_length,
    k_maximum_encoded_sound_command_length,
    remote_sound_command_packets_group_packets,
};

/* ---------- public code */

bool process_remote_sound_command(long sound_command, void const * command_data, long command_length)
{
    bool success = false;
    short decoded_length = static_cast<short>(command_length);
    short decoded_command_type;
    unsigned char packet_buffer[k_maximum_decoded_sound_command_length];
    short version;
    if (data_packet_group_decode_packet(&remote_sound_command_packets_group, packet_buffer, const_cast<void *>(command_data), &decoded_length, &decoded_command_type, &version, _sound_packet_class_command)
        && version == k_remote_sound_command_version
        && decoded_command_type == sound_command)
    {
        s_sound_command_header const * header = reinterpret_cast<s_sound_command_header const *>(packet_buffer);
        if (header->group_tag == SOUND_DEFINITION_TAG || header->group_tag == LOOPING_SOUND_DEFINITION_TAG)
        {
            long tag_index = sound_tag_load(header->group_tag, header->tag_name);
            if (tag_index != NONE)
            {
                switch (header->group_tag)
                {
                case SOUND_DEFINITION_TAG:
                    success = process_impulse_sound_command(sound_command, tag_index, packet_buffer);
                    break;
                case LOOPING_SOUND_DEFINITION_TAG:
                    success = process_looping_sound_command(sound_command, tag_index, packet_buffer);
                    break;
                default:
                    dwarn("trying to run a sound command on an invalid tag type");
                    break;
                }
            }
            else
            {
                s_tag_group const * group = tag_group_get(header->group_tag);
                generate_event(_event_warning, "could not load '%s.%s'", tag_name_strip_path(header->tag_name), group != NULL ? group->name : "");
                success = true;
            }
        }
    }
    return success;
}

bool send_remote_sound_command(long sound_command, void const * command_data, long command_length)
{
    bool success = false;
    short encoded_length = static_cast<short>(command_length);
    unsigned char encoded_command_data[k_maximum_encoded_sound_command_length];
    if (data_packet_group_encode_packet(&remote_sound_command_packets_group, const_cast<void *>(command_data), encoded_command_data, &encoded_length, static_cast<short>(sound_command), k_remote_sound_command_version))
    {
        success = remote_sound_command(sound_command, encoded_command_data, encoded_length);
    }
    return success;
}

void sound_command_update_remote_parameter(long tag_index, long parameter_type, long pitch_range_index, long permutation_index, float minimum_value, float maximum_value, float scale)
{
    c_static_string<1024> expression;
    expression.print("sound_set_tag_parameter_unsafe \"%s\" \"%s\" %d %d %d %f %f %f", tag_get_name(tag_index), tag_group_get(tag_get_group_tag(tag_index))->name, parameter_type, pitch_range_index, permutation_index, minimum_value, maximum_value, scale);
    remote_hs_expression_send(expression.get_string());
}

/* ---------- private code */

bool process_looping_sound_command(long sound_command, long tag_index, void * command_data)
{
    bool success = true;
    return success;
}

bool process_impulse_sound_command(long sound_command, long tag_index, void * command_data)
{
    bool success = true;
    return success;
}

long sound_tag_load(unsigned long group_tag, char const * tag_name)
{
    return tag_load(group_tag, tag_name, FLAG(1) | FLAG(7));
}
