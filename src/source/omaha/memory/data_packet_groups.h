#pragma once
#ifndef __DATA_PACKET_GROUPS_H__
#define __DATA_PACKET_GROUPS_H__

/* ---------- headers */

/* ---------- constants */

/* ---------- definitions */

struct data_packet_definition;

struct data_packet_group_packet
{
    short packet_class;
    data_packet_definition * definition;
};

struct data_packet_group_definition
{
    char const * name;
    short packet_type_count;
    short packet_class_count;
    long maximum_decoded_packet_size;
    long maximum_encoded_packet_size;
    data_packet_group_packet * packets;
};

/* ---------- prototypes */

extern unsigned char data_packet_group_decode_packet(data_packet_group_definition * group_definition, void * decoded_packet, void * encoded_packet, short * encoded_packet_size, short * packet_type, short * packet_version, short expected_packet_class);
extern unsigned char data_packet_group_encode_packet(data_packet_group_definition * group_definition, void * decoded_packet, void * encoded_packet, short * encoded_packet_size, short packet_type, short packet_version);

/* ---------- globals */

/* ---------- public code */

#endif // __DATA_PACKET_GROUPS_H__

