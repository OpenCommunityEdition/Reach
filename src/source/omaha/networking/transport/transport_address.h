#pragma once
#ifndef __TRANSPORT_ADDRESS_H__
#define __TRANSPORT_ADDRESS_H__

/* ---------- headers */

/* ---------- constants */

enum
{
    IPV4_ADDRESS_LENGTH = 4,
    IPV6_ADDRESS_LENGTH = 16,
    FILE_SOCKET_ADDRESS_LENGTH = -1,

    IPV4_UNKNOWN_ADDRESS = 0,
    IPV4_LOOPBACK_ADDRESS = 0x7F000001,
    IPV4_BROADCAST_ADDRESS = 0xFFFFFFFF,
};

/* ---------- definitions */

struct s_transport_secure_address;

struct transport_address
{
    union
    {
        unsigned short ipv6_address[8];
        unsigned long ipv4_address;
        unsigned char ina[4];
        unsigned char ina6[16];
        char const * file_socket_name;
    } address;
    unsigned short port;
    short address_length;
};

struct c_transport_address_list_iterator
{
    long m_index;
};

class c_transport_address_list
{
public:
    c_transport_address_list(void);
    char const * get_description(void);
    void iterator_new(c_transport_address_list_iterator * iterator) const;
    bool iterator_next(c_transport_address_list_iterator * iterator, transport_address * address) const;
    void clear(void);
    void add(transport_address const * address);
    long max_count(void) const;
    long count(void) const;
    bool get_first(transport_address * address) const;

private:
    unsigned char m_data[292];
};

/* ---------- prototypes */

extern bool transport_address_valid(transport_address const * address);
extern bool transport_address_equivalent(transport_address const * address1, transport_address const * address2, bool compare_port);
extern char * transport_address_to_string(
    transport_address const * address,
    s_transport_secure_address const * secure_address,
    char * string,
    short maximum_string_length,
    bool include_port,
    bool include_authentication_info);
extern char const * transport_address_get_string(transport_address const * address);
extern bool transport_address_is_loopback(transport_address const * address);
extern void transport_get_listen_address(transport_address * address, unsigned short port);
extern void transport_get_loopback_address(transport_address * address, unsigned short port);
extern void transport_get_broadcast_address(transport_address * address, unsigned short port);
extern void transport_address_ipv4_build(transport_address * address, unsigned long ipv4_address, unsigned short port);
extern unsigned long transport_address_ipv4_extract(transport_address const * address);

/* ---------- globals */

/* ---------- public code */

#endif // __TRANSPORT_ADDRESS_H__
