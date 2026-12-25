#pragma once
#ifndef __NETWORK_LINK_H__
#define __NETWORK_LINK_H__

/* ---------- headers */

#include "omaha\networking\network_statistics.h"
#include "omaha\networking\transport\transport.h"
#include "omaha\networking\transport\transport_address.h"

/* ---------- constants */

enum e_network_packet_mode
{
    _network_packet_mode_none = -1,
    _network_packet_mode_channel = 0,
    _network_packet_mode_out_of_band = 1,
    k_network_packet_mode_count = 2
};

enum
{
    k_network_link_maximum_game_data_size = 1536,
    k_network_link_maximum_voice_data_size = 512,
};

enum
{
    k_network_port_broadcast = 1001,
};

/* ---------- definitions */

struct transport_endpoint;
class c_bitstream;
class c_network_channel;

class c_network_out_of_band_consumer
{
public:
    virtual bool receive_out_of_band_packet(transport_address const * incoming_address, unsigned long incoming_time, c_bitstream * packet) = 0;
};

class c_network_link
{
public:
    enum
    {
        k_network_link_maximum_channels = 32,
        k_network_link_maximum_encoded_packet_size = 4096,
        k_network_link_statistics_period = 2000,
    };

    struct s_link_packet
    {
        e_network_packet_mode packet_mode;          // 0x000
        bool simulated_receive_drop_flag;           // 0x004
        unsigned char m_pad_05[3];                  // 0x005
        transport_address address;                  // 0x008
        unsigned long reception_time;               // 0x01C
        long game_data_length;                      // 0x020
        unsigned char game_data[k_network_link_maximum_game_data_size]; // 0x024
        long voice_data_length;                     // 0x624
        unsigned char voice_data[k_network_link_maximum_voice_data_size]; // 0x628
    };

    bool initialize_link(void);
    void attach_out_of_band(c_network_out_of_band_consumer * consumer);
    void destroy_link(void);
    bool create_endpoints(void);
    void destroy_endpoints(void);
    static bool physical_link_available(void);
    static bool packet_has_voice(long packet_mode);
    static char const * get_packet_mode_string(long packet_mode);
    void get_link_status(
        unsigned __int64 * out_packets_transmitted,
        float * out_packets_transmitted_per_second,
        float * out_bytes_transmitted_per_second,
        unsigned __int64 * out_packets_received,
        float * out_packets_received_per_second,
        float * out_bytes_received_per_second,
        float * out_current_upstream_bits_per_second,
        float * out_current_downstream_bits_per_second);
    unsigned long generate_channel_identifier(void);
    static c_network_channel * get_associated_channel(transport_address const * address);
    void process_incoming_packets(void);
    void process_all_channels(void);
    static bool adjust_packet_size(bool out_of_band, long voice_data_length, long * game_data_length);
    void send_broadcast(c_bitstream const * packet, long * out_size_on_wire);
    void send_out_of_band(c_bitstream const * packet, transport_address const * address, long * out_size_on_wire);
    void send_channel(c_bitstream const * game_data, long voice_data_length, unsigned char const * voice_data, transport_address const * address, long * out_size_on_wire);

private:
    static bool create_endpoint(e_transport_type transport_type, long port, bool broadcast, transport_endpoint ** out_endpoint);
    static void initialize_packet(s_link_packet * packet);
    bool read_packet_internal(s_link_packet * packet);
    void send_packet_internal(s_link_packet const * packet);
    void process_packet_internal(s_link_packet const * packet);
    void encode_packet(s_link_packet const * packet, long * data_length, unsigned char * data_buffer, long data_buffer_size) const;
    bool decode_packet(long data_length, unsigned char const * data_buffer, s_link_packet * packet) const;
    long compute_size_on_wire(s_link_packet const * packet) const;
    bool read_data_immediate(long packet_mode, transport_address * address, long * out_packet_data_length, unsigned long * out_reception_network_time, unsigned char * packet_buffer, long packet_buffer_size);
    void send_data_immediate(long packet_mode, transport_address const * address, long packet_data_length, void const * packet_data);

    bool m_initialized;                             // 0x000
    unsigned char m_pad_01[3];                      // 0x001
    unsigned long m_next_channel_identifier;        // 0x004
    long m_next_channel_index;                      // 0x008
    bool m_endpoints_created;                       // 0x00C
    unsigned char m_pad_0D[3];                      // 0x00D
    transport_endpoint * m_endpoints[k_network_packet_mode_count]; // 0x010
    c_network_out_of_band_consumer * m_out_of_band_consumer; // 0x018
    unsigned char m_pad_1C[4];                      // 0x01C
    c_network_time_statistics m_packets_transmitted; // 0x020
    c_network_time_statistics m_packets_received;    // 0x100
    c_network_time_statistics m_bytes_transmitted;   // 0x1E0
    c_network_time_statistics m_bytes_received;      // 0x2C0
};

/* ---------- prototypes */

extern void network_process_voice_data(unsigned char * voice_data, long voice_data_length);

/* ---------- globals */

extern float g_network_drop_fraction_incoming;

/* ---------- public code */

#endif // __NETWORK_LINK_H__
