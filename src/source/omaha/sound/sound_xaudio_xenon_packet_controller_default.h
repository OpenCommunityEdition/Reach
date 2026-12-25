#pragma once
#ifndef __SOUND_XAUDIO_XENON_PACKET_CONTROLLER_DEFAULT_H__
#define __SOUND_XAUDIO_XENON_PACKET_CONTROLLER_DEFAULT_H__

/* ---------- headers */

#include "omaha\sound\sound_xaudio_xenon_source.h"

/* ---------- constants */

/* ---------- definitions */

enum e_platform_source_packet_type
{
    _platform_source_packet_xaudio_packet = 0,
    _platform_source_packet_source_buffer = 1,
};

struct s_platform_source_packet
{
    e_platform_source_packet_type type; // 0x0
    union // 0x4
    {
        XAUDIOPACKET xaudio_packet;
        XAUDIOSOURCEBUFFER source_buffer;
    };
};

class c_platform_source_packet_controller
{
public:
    static void set_owner(c_platform_source_datum const * owner);
    static void notify_first_packet(c_platform_source_datum const * owner);
    static bool acquire_packet(c_platform_source_datum * owner, s_platform_source_packet * out_packet);
    static void success_packet(c_platform_source_datum * owner, s_platform_source_packet const * packet);
    static void failed_packet(c_platform_source_datum * owner, s_platform_source_packet const * packet);
    static void finished_packet(c_platform_source_datum * owner, void * context, unsigned long reason);
    static void debug_hardware_references(c_platform_source_datum * owner, c_sound_cache_debugger * debugger);
    static void flush(void);
    static bool more_sound_data_available(c_platform_source_datum const * owner, bool include_queued_packets);
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __SOUND_XAUDIO_XENON_PACKET_CONTROLLER_DEFAULT_H__

