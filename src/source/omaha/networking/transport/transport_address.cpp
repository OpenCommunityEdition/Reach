#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_address.cpp"

/* ---------- headers */

#include "omaha\networking\transport\transport_address.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "omaha\networking\transport\transport_security.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool transport_address_valid(transport_address const * address)
{
    bool valid = false;
    if (address != NULL)
    {
        switch (address->address_length)
        {
        case IPV4_ADDRESS_LENGTH:
            valid = address->address.ipv4_address != 0;
            if (!valid)
            {
                generate_event(_event_warning, "networking:transport:transport_address_valid: the IPV4 address is NOT valid\n");
            }
            break;

        case IPV6_ADDRESS_LENGTH:
            for (long address_word_index = 0; address_word_index < static_cast<long>(NUMBEROF(address->address.ipv6_address)); address_word_index++)
            {
                if (address->address.ipv6_address[address_word_index] != 0)
                {
                    valid = true;
                    break;
                }
            }
            if (!valid)
            {
                generate_event(_event_warning, "networking:transport:transport_address_valid: the IPV6 address is NOT valid\n");
            }
            break;

        case FILE_SOCKET_ADDRESS_LENGTH:
            valid = address->address.file_socket_name != NULL;
            break;
        }
    }
    return valid;
}

bool transport_address_equivalent(transport_address const * a, transport_address const * b, bool include_port)
{
    long min_length = (a->address_length > b->address_length) ? b->address_length : a->address_length;
    bool equivalent;
    assert_tag_debug_untracked_jul_11_2011(79, a!=NULL);
    assert_tag_debug_untracked_jul_11_2011(80, b!=NULL);
    if (a->address_length > 0
        && a->address_length == b->address_length
        && memcmp(a, b, min_length) == 0
        && (!include_port || a->port == b->port))
    {
        equivalent = true;
    }
    else
    {
        equivalent = false;
    }
    return equivalent;
}

char * transport_address_to_string(
    transport_address const * address,
    s_transport_secure_address const * secure_address,
    char * string,
    short maximum_string_length,
    bool include_port,
    bool include_authentication_info)
{
    assert_tag_debug_untracked_jul_11_2011(105, address);
    assert_tag_debug_untracked_jul_11_2011(106, string);
    assert_tag_debug_untracked_jul_11_2011(107, maximum_string_length>0);
    csstrnzcpy(string, "", maximum_string_length);

    if (address->address_length == IPV4_ADDRESS_LENGTH)
    {
        csnzprintf(string, maximum_string_length, "%hd.%hd.%hd.%hd",
            (address->address.ipv4_address >> 24) & 0xFF,
            (address->address.ipv4_address >> 16) & 0xFF,
            (address->address.ipv4_address >> 8) & 0xFF,
            address->address.ipv4_address & 0xFF);
        if (include_port)
        {
            csnzappendf(string, maximum_string_length, ":%hd", address->port);
        }
        if (include_authentication_info)
        {
            csnzappendf(string, maximum_string_length, ":");
            if (secure_address == NULL)
            {
                s_transport_secure_address resolved_secure_address;
                s_transport_secure_identifier secure_identifier;
                if (transport_secure_identifier_retrieve(address, _transport_platform_unknown, &secure_identifier, &resolved_secure_address))
                {
                    char secure_address_string[256];
                    transport_secure_address_to_string(&resolved_secure_address, secure_address_string, sizeof(secure_address_string), false, false);
                    csstrnzcat(string, secure_address_string, maximum_string_length);
                    char const * secure_identifier_string = transport_secure_identifier_get_string(&secure_identifier);
                    csnzappendf(string, maximum_string_length, "[%s]", secure_identifier_string);
                }
                else
                {
                    csnzappendf(string, maximum_string_length, " (insecure)");
                }
            }
            else
            {
                char secure_address_string[256];
                transport_secure_address_to_string(secure_address, secure_address_string, sizeof(secure_address_string), false, false);
                csstrnzcat(string, secure_address_string, maximum_string_length);
            }
        }
    }
    else if (address->address_length == IPV6_ADDRESS_LENGTH)
    {
        csnzprintf(string, maximum_string_length, "%04X.%04X.%04X.%04X.%04X.%04X.%04X.%04X",
            address->address.ipv6_address[0],
            address->address.ipv6_address[1],
            address->address.ipv6_address[2],
            address->address.ipv6_address[3],
            address->address.ipv6_address[4],
            address->address.ipv6_address[5],
            address->address.ipv6_address[6],
            address->address.ipv6_address[7]);
        if (include_port)
        {
            csnzappendf(string, maximum_string_length, ":%hd", address->port);
        }
    }
    else if (address->address_length == FILE_SOCKET_ADDRESS_LENGTH)
    {
        csstrnzcpy(string, address->address.file_socket_name, maximum_string_length);
    }
    else if (address->address_length == 0)
    {
        csstrnzcpy(string, "NULL_ADDRESS", maximum_string_length);
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(189, "invalid transport address");
    }

    return string;
}

char const * transport_address_get_string(transport_address const * address)
{
    static char string[256];
    return transport_address_to_string(address, NULL, string, sizeof(string), false, true);
}

bool transport_address_is_loopback(transport_address const * address)
{
    bool loopback = false;
    assert_tag_debug_untracked_jul_11_2011(214, address);
    switch (address->address_length)
    {
    case IPV4_ADDRESS_LENGTH:
        loopback = address->address.ipv4_address == IPV4_LOOPBACK_ADDRESS;
        break;
    }
    return loopback;
}

void transport_get_listen_address(transport_address * address, unsigned short port)
{
    assert_tag_debug_untracked_jul_11_2011(230, address);
    address->address_length = IPV4_ADDRESS_LENGTH;
    address->address.ipv4_address = IPV4_UNKNOWN_ADDRESS;
    address->port = port;
}

void transport_get_loopback_address(transport_address * address, unsigned short port)
{
    assert_tag_debug_untracked_jul_11_2011(242, address);
    address->address_length = IPV4_ADDRESS_LENGTH;
    address->address.ipv4_address = IPV4_LOOPBACK_ADDRESS;
    address->port = port;
}

void transport_get_broadcast_address(transport_address * address, unsigned short port)
{
    assert_tag_debug_untracked_jul_11_2011(254, address);
    address->address_length = IPV4_ADDRESS_LENGTH;
    address->address.ipv4_address = IPV4_BROADCAST_ADDRESS;
    address->port = port;
}

void transport_address_ipv4_build(transport_address * address, unsigned long ipv4_address, unsigned short port)
{
    assert_tag_debug_untracked_jul_11_2011(268, address);
    address->address_length = IPV4_ADDRESS_LENGTH;
    address->address.ipv4_address = ipv4_address;
    address->port = port;
}

unsigned long transport_address_ipv4_extract(transport_address const * address)
{
    assert_tag_debug_untracked_jul_11_2011(279, address);
    return address->address.ipv4_address;
}

/* ---------- private code */
