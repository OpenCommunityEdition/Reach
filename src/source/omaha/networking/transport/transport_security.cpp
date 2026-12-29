#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"

/* ---------- headers */

#include "omaha\networking\transport\transport_security.h"

#include <string.h>
#include <xtl.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\math\random_math.h"
#include "omaha\networking\online\online_error.h"
#include "omaha\networking\online\online_xenon.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\transport\transport.h"

/* ---------- constants */

enum
{
    k_meg = 1024 * 1024,
    k_maximum_transport_security_keys = 10,
};

/* ---------- definitions */

struct s_transport_security_key
{
    bool active;
    bool generated_locally;
    long key_platform;
    s_transport_secure_identifier key_id;
    s_transport_secure_key key;
};

struct s_transport_security_globals
{
    bool initialized;
    bool local_address_valid;
    s_transport_secure_address local_secure_address;
    transport_address local_insecure_address;
    bool local_machine_nonce_valid;
    unsigned __int64 local_machine_nonce;
    s_transport_unique_identifier local_unique_identifier;
    s_transport_security_key keys[k_maximum_transport_security_keys];
};

/* ---------- prototypes */

extern bool transport_secure_address_resolve(void);
extern void transport_security_incompatible_version_clear(void);
extern unsigned __int64 transport_secure_address_extract_identifier_into_qword(s_transport_secure_address const * secure_address);
extern bool transport_secure_nonce_valid(unsigned __int64 nonce);

static void transport_secure_address_reset_for_new_networking_mode(void * context);
static void transport_unique_identifier_resolve(void);
static bool transport_address_get_insecure_xbox_address(transport_address const * insecure_address, IN_ADDR * xbox_address);

/* ---------- globals */

extern unsigned __int64 const global_invalid_nonce = 0;

static s_transport_security_globals transport_security_globals;
static IN_ADDR g_last_public_ip_address;

/* ---------- public code */

void transport_security_initialize(void)
{
    XNADDR local_xnaddr;
    memset(&transport_security_globals, 0, sizeof(transport_security_globals));
    assert(sizeof(s_transport_secure_address) == sizeof(XNADDR));
    assert(sizeof(s_transport_secure_identifier) == sizeof(XNKID));
    assert(sizeof(s_transport_secure_key) == sizeof(XNKEY));
    assert(sizeof(s_transport_unique_identifier) == sizeof(local_xnaddr.abEnet));
    transport_register_transition_functions(
        NULL,
        transport_secure_address_reset_for_new_networking_mode,
        transport_secure_address_reset_for_new_networking_mode,
        NULL);
    XNetGetTitleXnAddr(reinterpret_cast<XNADDR *>(&transport_security_globals.local_secure_address));
    transport_secure_address_extract_identifier(
        &transport_security_globals.local_secure_address,
        &transport_security_globals.local_unique_identifier);
    transport_security_globals.initialized = true;
}

void transport_security_startup(void)
{
    transport_unique_identifier_resolve();
    transport_secure_address_resolve();
}

bool transport_security_incompatible_version_detected(bool * newer_version)
{
    bool incompatible_version = false;
    DWORD status = XNetGetBroadcastVersionStatus(FALSE);
    switch (status)
    {
    case 0:
        break;
    case XNET_BROADCAST_VERSION_OLDER:
        incompatible_version = true;
        if (newer_version != NULL)
        {
            *newer_version = false;
        }
        break;
    case XNET_BROADCAST_VERSION_NEWER:
        incompatible_version = true;
        if (newer_version != NULL)
        {
            *newer_version = true;
        }
        break;
    default:
        generate_event(
            _event_error,
            "networking:transport:security: XNetGetBroadcastVersionStatus returned unknown status %s",
            online_error_get_string(status).get_string());
        transport_security_incompatible_version_clear();
        break;
    }
    return incompatible_version;
}

void transport_security_incompatible_version_clear(void)
{
    XNetGetBroadcastVersionStatus(TRUE);
}

bool transport_secure_key_create(s_transport_session_description * secure_host_description, e_transport_platform secure_key_platform)
{
    bool succeeded = false;
    if (!transport_secure_address_get(&secure_host_description->host_address))
    {
        generate_event(_event_error, "networking:transport:security: failed to get IP address");
    }
    else if (secure_key_platform == _transport_platform_unknown)
    {
        bool link_active = XNetGetEthernetLinkStatus() != 0;
        if (!link_active)
        {
            generate_event(_event_warning, "networking:transport:security: can't call XNetCreateKey, ethernet not connected");
        }
        else
        {
            int error = 0;
            error = XNetCreateKey(
                reinterpret_cast<XNKID *>(&secure_host_description->id),
                reinterpret_cast<XNKEY *>(secure_host_description->key));
            if (error == 0)
            {
                succeeded = true;
            }
            else
            {
                generate_event(
                    _event_error,
                    "networking:transport:security: failed to create a new secure key (XNetCreateKey returned %s)",
                    online_error_get_string(error).get_string());
            }
        }
    }
    else
    {
        memset(&secure_host_description->id, 0, sizeof(secure_host_description->id));
        memset(secure_host_description->key, 0, sizeof(secure_host_description->key));
        succeeded = true;
    }
    return succeeded;
}

bool transport_secure_key_register(s_transport_session_description * secure_host_description, e_transport_platform secure_key_platform)
{
    bool succeeded = false;
    if (secure_key_platform == _transport_platform_unknown)
    {
        int error = XNetRegisterKey(
            reinterpret_cast<XNKID const *>(&secure_host_description->id),
            reinterpret_cast<XNKEY const *>(secure_host_description->key));
        if (error == 0)
        {
            succeeded = true;
        }
        else
        {
            generate_event(
                _event_error,
                "networking:transport:security: failed to register secure key (XNetRegisterKey returned %s)",
                online_error_get_string(error).get_string());
        }
    }
    return succeeded;
}

void transport_secure_key_unregister(s_transport_session_description * secure_host_description, e_transport_platform secure_key_platform)
{
    if (transport_available() && secure_key_platform == _transport_platform_unknown)
    {
        XNetUnregisterKey(reinterpret_cast<XNKID const *>(&secure_host_description->id));
    }
}

bool transport_secure_address_pending(void)
{
    return !transport_security_globals.local_address_valid;
}

bool transport_secure_address_resolve(void)
{
    XNADDR local_xnaddr;
    DWORD status = XNetGetTitleXnAddr(&local_xnaddr);
    if (status == XNET_GET_XNADDR_PENDING || status == XNET_GET_XNADDR_NONE)
    {
        transport_security_globals.local_address_valid = false;
        memset(&transport_security_globals.local_insecure_address, 0, sizeof(transport_security_globals.local_insecure_address));
    }
    else
    {
        if (memcmp(&local_xnaddr.inaOnline, &g_last_public_ip_address, sizeof(g_last_public_ip_address)) != 0)
        {
            g_last_public_ip_address = local_xnaddr.inaOnline;
            generate_event(
                _event_message,
                "networking: resolved public ip address -> %d.%d.%d.%d",
                g_last_public_ip_address.S_un.S_un_b.s_b1,
                g_last_public_ip_address.S_un.S_un_b.s_b2,
                g_last_public_ip_address.S_un.S_un_b.s_b3,
                g_last_public_ip_address.S_un.S_un_b.s_b4);
        }
        transport_security_globals.local_address_valid = true;
        if ((status & (XNET_GET_XNADDR_STATIC | XNET_GET_XNADDR_DHCP | XNET_GET_XNADDR_PPPOE)) != 0)
        {
            transport_address_ipv4_build(&transport_security_globals.local_insecure_address, local_xnaddr.ina.s_addr, 0);
        }
    }
    memcpy(&transport_security_globals.local_secure_address, &local_xnaddr, sizeof(transport_security_globals.local_secure_address));
    return transport_security_globals.local_address_valid;
}

bool transport_secure_address_get(s_transport_secure_address * secure_address)
{
#line 367 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(transport_security_globals.initialized);
    if (secure_address != NULL)
    {
        *secure_address = transport_security_globals.local_secure_address;
    }
    return transport_security_globals.local_address_valid;
}

s_transport_secure_address const * transport_secure_address_get_safe(void)
{
    s_transport_secure_address const * result = NULL;
    result = &transport_security_globals.local_secure_address;
    return result;
}

bool transport_secure_address_get_insecure(transport_address * insecure_address)
{
#line 388 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(transport_security_globals.initialized);
    if (insecure_address != NULL)
    {
        *insecure_address = transport_security_globals.local_insecure_address;
    }
    return transport_security_globals.local_address_valid;
}

void transport_secure_address_sanitize_out_ip_information(s_transport_secure_address * secure_address)
{
    XNADDR * xnaddr = reinterpret_cast<XNADDR *>(secure_address);
    memset(&xnaddr->ina, 0, sizeof(xnaddr->ina));
    memset(&xnaddr->inaOnline, 0, sizeof(xnaddr->inaOnline));
    memset(&xnaddr->wPortOnline, 0, sizeof(xnaddr->wPortOnline));
}

bool transport_secure_address_decode(
    s_transport_session_description const * secure_host_description,
    s_transport_secure_address const * secure_address,
    unsigned short port,
    transport_address * usable_address)
{
    bool succeeded = false;
    IN_ADDR in_address;
#line 427 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(secure_host_description);
#line 428 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(secure_address);
#line 429 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(usable_address);

    if (transport_available())
    {
        int error = XNetXnAddrToInAddr(
            reinterpret_cast<XNADDR const *>(secure_address),
            reinterpret_cast<XNKID const *>(&secure_host_description->id),
            &in_address);
        if (error == 0)
        {
            succeeded = true;
        }
        else
        {
            generate_event(
                _event_warning,
                "networking:transport: unable to decode secure address [%s] using id [%s], result= %d\n",
                transport_secure_address_get_string(secure_address),
                transport_secure_identifier_get_string(&secure_host_description->id),
                error);
        }
    }
    if (succeeded)
    {
        transport_address_ipv4_build(usable_address, in_address.s_addr, port);
        succeeded = transport_address_valid(usable_address);
    }
    return succeeded;
}

bool transport_secure_address_retrieve(
    transport_address const * usable_address,
    e_transport_platform address_platform,
    s_transport_secure_address * secure_address)
{
    bool succeeded = false;
#line 480 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(usable_address);
#line 481 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(secure_address);

    if (usable_address->address_length == IPV4_ADDRESS_LENGTH && usable_address->address.ipv4_address != 0)
    {
        IN_ADDR xbox_address;
        switch (address_platform)
        {
        case _transport_platform_unknown:
            {
                if (transport_address_get_insecure_xbox_address(usable_address, &xbox_address))
                {
                    int error = XNetInAddrToXnAddr(
                        xbox_address,
                        reinterpret_cast<XNADDR *>(secure_address),
                        NULL);
                    if (error == 0)
                    {
                        succeeded = true;
                    }
                }
            }
            break;

        default:
            {
                xbox_address.s_addr = usable_address->address.ipv4_address;
                memset(secure_address, 0, sizeof(*secure_address));
                memcpy(secure_address, &xbox_address, sizeof(xbox_address));
                succeeded = true;
            }
            break;
        }
    }
    return succeeded;
}

void transport_secure_identifier_invalidate(s_transport_secure_identifier * identifier)
{
    memset(identifier, 0, sizeof(*identifier));
}

bool transport_secure_identifier_valid(s_transport_secure_identifier const * identifier)
{
    bool valid = false;
    s_transport_secure_identifier blank_identifier;
    transport_secure_identifier_invalidate(&blank_identifier);
    valid = !transport_secure_identifier_compare(identifier, &blank_identifier);
    return valid;
}

bool transport_secure_identifier_retrieve(
    transport_address const * usable_address,
    e_transport_platform address_platform,
    s_transport_secure_identifier * secure_identifier,
    s_transport_secure_address * secure_address)
{
    bool succeeded = false;
#line 555 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(usable_address);
#line 556 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(secure_identifier);
#line 557 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(secure_address);

    if (usable_address->address_length == IPV4_ADDRESS_LENGTH && usable_address->address.ipv4_address != 0)
    {
        IN_ADDR xbox_address;
        switch (address_platform)
        {
        case _transport_platform_unknown:
            {
                if (transport_address_get_insecure_xbox_address(usable_address, &xbox_address) && transport_available())
                {
                    int error = XNetInAddrToXnAddr(
                        xbox_address,
                        reinterpret_cast<XNADDR *>(secure_address),
                        reinterpret_cast<XNKID *>(secure_identifier));
                    if (error == 0)
                    {
                        succeeded = true;
                    }
                }
            }
            break;

        default:
            {
                xbox_address.s_addr = usable_address->address.ipv4_address;
                memset(secure_address, 0, sizeof(*secure_address));
                memcpy(secure_address, &xbox_address, sizeof(xbox_address));
                succeeded = true;
            }
            break;
        }
    }
    return succeeded;
}

bool transport_secure_identifier_compare(s_transport_secure_identifier const * identifier1, s_transport_secure_identifier const * identifier2)
{
    return memcmp(identifier1, identifier2, sizeof(*identifier1)) == 0;
}

bool transport_secure_address_compare(s_transport_secure_address const * address1, s_transport_secure_address const * address2)
{
    bool identical = false;
    XNADDR const * left_address = reinterpret_cast<XNADDR const *>(address1);
    XNADDR const * right_address = reinterpret_cast<XNADDR const *>(address2);
    unsigned __int64 first_machine_id;
    unsigned __int64 second_machine_id;

    if (left_address->inaOnline.s_addr != 0 &&
        right_address->inaOnline.s_addr != 0 &&
        XNetXnAddrToMachineId(left_address, &first_machine_id) == 0 &&
        XNetXnAddrToMachineId(right_address, &second_machine_id) == 0)
    {
        identical = (first_machine_id == second_machine_id) ? 1 : 0;
    }
    else
    {
        first_machine_id = transport_secure_address_extract_identifier_into_qword(address1);
        second_machine_id = transport_secure_address_extract_identifier_into_qword(address2);
        if (first_machine_id == second_machine_id)
        {
            identical = (left_address->ina.s_addr == 0 ||
                right_address->ina.s_addr == 0 ||
                left_address->ina.s_addr == right_address->ina.s_addr) ? 1 : 0;
        }
    }
    return identical;
}

void transport_secure_address_extract_identifier(s_transport_secure_address const * secure_address, s_transport_unique_identifier * unique_identifier)
{
    XNADDR const * xnaddr = reinterpret_cast<XNADDR const *>(secure_address);
    assert(sizeof(s_transport_unique_identifier) == sizeof(xnaddr->abEnet));
    memcpy(unique_identifier, xnaddr->abEnet, sizeof(*unique_identifier));
}

unsigned __int64 transport_secure_address_extract_identifier_into_qword(s_transport_secure_address const * secure_address)
{
    XNADDR const * xnaddr = reinterpret_cast<XNADDR const *>(secure_address);
    assert(sizeof(s_transport_unique_identifier) == sizeof(xnaddr->abEnet));
    unsigned __int64 identifier = *reinterpret_cast<unsigned __int64 const *>(xnaddr->abEnet);
    identifier >>= 16;
    return identifier;
}

void transport_secure_address_build_from_identifier(s_transport_unique_identifier const * identifier, s_transport_secure_address * out_address)
{
    XNADDR * xnaddr = reinterpret_cast<XNADDR *>(out_address);
    assert(sizeof(s_transport_unique_identifier) == sizeof(xnaddr->abEnet));
    memset(xnaddr, 0, sizeof(*xnaddr));
    memcpy(xnaddr->abEnet, identifier, sizeof(*identifier));
}

bool transport_secure_address_get_secure_machine_id(s_transport_secure_address const * secure_address, unsigned __int64 * out_machine_id)
{
    bool succeeded = false;
    if (online_is_connected_to_live_immediate())
    {
        if (XNetXnAddrToMachineId(reinterpret_cast<XNADDR const *>(secure_address), out_machine_id) == 0)
        {
            succeeded = true;
        }
    }
    return succeeded;
}

bool transport_secure_address_get_local_secure_machine_id(unsigned __int64 * out_machine_id)
{
    bool success = false;
    s_transport_secure_address local_secure_address;
    unsigned __int64 local_machine_id;
    if (transport_secure_address_get(&local_secure_address) &&
        transport_secure_address_get_secure_machine_id(&local_secure_address, &local_machine_id))
    {
        success = true;
    }
    if (success)
    {
        *out_machine_id = local_machine_id;
    }
    return success;
}

bool transport_secure_connection_initiate(transport_address const * address)
{
    bool succeeded = false;
    IN_ADDR in_address;
    if (transport_address_get_insecure_xbox_address(address, &in_address))
    {
        int error = XNetConnect(in_address);
        if (error == 0)
        {
            succeeded = true;
        }
        else
        {
            generate_event(
                _event_error,
                "networking:transport:security: XNetConnect([%s]) failed with result %s",
                transport_address_get_string(address),
                online_error_get_string(error).get_string());
        }
    }
    else
    {
        generate_event(
            _event_error,
            "networking:transport:security: transport_secure_connection_initiate with an invalid address, %s",
            transport_address_get_string(address));
    }
    return succeeded;
}

e_transport_secure_connection transport_secure_connection_status(transport_address const * address)
{
    e_transport_secure_connection result;
    IN_ADDR xbox_address;
    if (transport_address_get_insecure_xbox_address(address, &xbox_address) && transport_available())
    {
        DWORD status = XNetGetConnectStatus(xbox_address);
        switch (status)
        {
        case XNET_CONNECT_STATUS_IDLE:
            result = _transport_secure_connection_none;
            break;
        case XNET_CONNECT_STATUS_PENDING:
            result = _transport_secure_connection_connecting;
            break;
        case XNET_CONNECT_STATUS_CONNECTED:
            result = _transport_secure_connection_connected;
            break;
        case XNET_CONNECT_STATUS_LOST:
            result = _transport_secure_connection_unconnected;
            break;
        default:
            generate_event(
                _event_error,
                "networking:transport:security: XNetGetConnectStatus(%s) returned unknown result %s",
                transport_address_get_string(address),
                online_error_get_string(status).get_string());
            result = _transport_secure_connection_failed;
            break;
        }
    }
    else
    {
        result = _transport_secure_connection_failed;
    }
    return result;
}

void transport_secure_connection_terminate(transport_address const * address)
{
    IN_ADDR xbox_address;
    if (transport_address_get_insecure_xbox_address(address, &xbox_address))
    {
        e_transport_secure_connection status = transport_secure_connection_status(address);
        if (status == _transport_secure_connection_connecting || status == _transport_secure_connection_connected)
        {
            XNetUnregisterInAddr(xbox_address);
        }
    }
}

unsigned __int64 transport_secure_nonce_generate(void)
{
    unsigned __int64 nonce;
    do
    {
        transport_secure_random(sizeof(nonce), reinterpret_cast<unsigned char *>(&nonce));
    } while (!transport_secure_nonce_valid(nonce));
    return nonce;
}

char const * transport_secure_nonce_get_string(unsigned __int64 nonce)
{
    static char local_buffer[64];
    char const * string = csnzprintf(
        local_buffer,
        NUMBEROF(local_buffer),
        "%02X%02X%02X%02X-%02X%02X%02X%02X",
        nonce & 0xFF,
        (nonce >> 1) & 0xFF,
        (nonce >> 2) & 0xFF,
        (nonce >> 3) & 0xFF,
        (nonce >> 4) & 0xFF,
        (nonce >> 5) & 0xFF,
        (nonce >> 6) & 0xFF,
        (nonce >> 7) & 0xFF);
    return string;
}

bool transport_secure_nonce_compare(unsigned __int64 a, unsigned __int64 b)
{
    return (a == b) ? 1 : 0;
}

bool transport_secure_nonce_valid(unsigned __int64 nonce)
{
    return (nonce != 0) ? 1 : 0;
}

void transport_secure_random(long random_length, unsigned char * random_data)
{
    bool generated = false;
#line 940 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(random_data);
#line 941 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(random_length>0 && random_length<k_meg);

    XNetRandom(random_data, random_length);
    generated = true;

    if (!generated)
    {
        unsigned long seed = generate_random_seed();
        long byte_index;
        for (byte_index = 0; byte_index < random_length; byte_index++)
        {
#line 958 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
            random_data[byte_index] = static_cast<unsigned char>(_random_range(&seed, NULL, __FILE__, __LINE__, 0, BYTE_MAX + 1));
        }
    }
}

unsigned __int64 transport_local_machine_nonce_get(void)
{
#line 968 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(transport_security_globals.initialized);
    if (!transport_security_globals.local_machine_nonce_valid)
    {
        transport_security_globals.local_machine_nonce = transport_secure_nonce_generate();
        transport_security_globals.local_machine_nonce_valid = true;
    }
    return transport_security_globals.local_machine_nonce;
}

s_transport_unique_identifier const * transport_unique_identifier_get(void)
{
    s_transport_unique_identifier zero = { 0 };
#line 985 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(transport_security_globals.initialized);
#line 986 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(memcmp(&zero, &transport_security_globals.local_unique_identifier, sizeof(zero)));
    return &transport_security_globals.local_unique_identifier;
}

char const * transport_secure_address_get_mac_string(s_transport_secure_address const * address)
{
    s_transport_unique_identifier identifier;
    transport_secure_address_extract_identifier(address, &identifier);
    return transport_unique_identifier_get_string(&identifier);
}

char const * transport_unique_identifier_get_string(s_transport_unique_identifier const * unique_identifier)
{
#line 1005 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(unique_identifier!=NULL);
    static char local_buffer[13];
    char const * string = csnzprintf(
        local_buffer,
        NUMBEROF(local_buffer),
        "%02X%02X%02X%02X%02X%02X",
        unique_identifier->data[0],
        unique_identifier->data[1],
        unique_identifier->data[2],
        unique_identifier->data[3],
        unique_identifier->data[4],
        unique_identifier->data[5]);
    return string;
}

bool transport_unique_identifier_compare(s_transport_unique_identifier const * a, s_transport_unique_identifier const * b)
{
    bool equal = false;
    equal = (memcmp(a, b, sizeof(*a)) == 0);
    return equal;
}

char const * transport_session_description_get_string(s_transport_session_description const * session_description)
{
    static char local_buffer[64];
    csnzprintf(
        local_buffer,
        NUMBEROF(local_buffer),
        "%02X%02X%02X%02X:%02X%02X%02X%02X-",
        session_description->id.data[0],
        session_description->id.data[1],
        session_description->id.data[2],
        session_description->id.data[3],
        session_description->id.data[4],
        session_description->id.data[5],
        session_description->id.data[6],
        session_description->id.data[7]);
    transport_secure_address_to_string(&session_description->host_address, &local_buffer[18], 46, false, false);
    return local_buffer;
}

char * transport_secure_address_get_string(s_transport_secure_address const * address)
{
    static char secure_address_string[32];
    transport_secure_address_to_string(address, secure_address_string, NUMBEROF(secure_address_string), false, false);
    return secure_address_string;
}

char * transport_secure_address_to_string(
    s_transport_secure_address const * address,
    char * string,
    long maximum_count,
    bool include_online_id,
    bool include_port)
{
    XNADDR address_copy = *reinterpret_cast<XNADDR const *>(address);
    unsigned short addr_port = address_copy.wPortOnline;
    unsigned long ina = address_copy.ina.s_addr;

    csnzprintf(
        string,
        maximum_count,
        "%hd.%hd.%hd.%hd",
        (ina >> 24) & 0xFF,
        (ina >> 16) & 0xFF,
        (ina >> 8) & 0xFF,
        ina & 0xFF);

    if (include_port)
    {
        csnzappendf(
            string,
            maximum_count,
            "!MAC=%02X:%02X:%02X:%02X:%02X:%02X",
            address_copy.abEnet[0],
            address_copy.abEnet[1],
            address_copy.abEnet[2],
            address_copy.abEnet[3],
            address_copy.abEnet[4],
            address_copy.abEnet[5]);
    }

    if (include_online_id)
    {
        unsigned long online_ip = address_copy.inaOnline.s_addr;
        csnzappendf(
            string,
            maximum_count,
            "!online=%hd.%hd.%hd.%hd:%hd",
            (online_ip >> 24) & 0xFF,
            (online_ip >> 16) & 0xFF,
            (online_ip >> 8) & 0xFF,
            online_ip & 0xFF,
            addr_port);

        if (include_port)
        {
            csnzappendf(
                string,
                maximum_count,
                "!online-ident=%08X:%08X:%08X:%08X:%08X",
                (address_copy.abOnline[0] << 24) | (address_copy.abOnline[1] << 16) | (address_copy.abOnline[2] << 8) | address_copy.abOnline[3],
                (address_copy.abOnline[4] << 24) | (address_copy.abOnline[5] << 16) | (address_copy.abOnline[6] << 8) | address_copy.abOnline[7],
                (address_copy.abOnline[8] << 24) | (address_copy.abOnline[9] << 16) | (address_copy.abOnline[10] << 8) | address_copy.abOnline[11],
                (address_copy.abOnline[12] << 24) | (address_copy.abOnline[13] << 16) | (address_copy.abOnline[14] << 8) | address_copy.abOnline[15],
                (address_copy.abOnline[16] << 24) | (address_copy.abOnline[17] << 16) | (address_copy.abOnline[18] << 8) | address_copy.abOnline[19]);
        }
    }
    return string;
}

char const * transport_secure_identifier_get_string(s_transport_secure_identifier const * identifier)
{
    static long s_buffer_index;
    static s_static_array<c_static_string<32>, 3> s_buffers;

    c_static_string<32> & buffer = s_buffers[s_buffer_index];
    s_buffer_index = (s_buffer_index + 1) % s_buffers.get_count();
    buffer.print(
        "%02X%02X%02X%02X:%02X%02X%02X%02X",
        identifier->data[0],
        identifier->data[1],
        identifier->data[2],
        identifier->data[3],
        identifier->data[4],
        identifier->data[5],
        identifier->data[6],
        identifier->data[7]);
    return buffer.get_string();
}

/* ---------- private code */

static void transport_secure_address_reset_for_new_networking_mode(void * context)
{
    transport_security_globals.local_address_valid = false;
}

static void transport_unique_identifier_resolve(void)
{
    XNADDR copy_address;
    memset(&copy_address, 0, sizeof(copy_address));
    XNetGetTitleXnAddr(&copy_address);
    transport_secure_address_extract_identifier(
        reinterpret_cast<s_transport_secure_address const *>(&copy_address),
        &transport_security_globals.local_unique_identifier);

    s_transport_unique_identifier blank_identifier;
    memset(&blank_identifier, 0, sizeof(blank_identifier));
#line 1185 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(memcmp(&blank_identifier, &transport_security_globals.local_unique_identifier, sizeof(blank_identifier))!=0);
}

static bool transport_address_get_insecure_xbox_address(transport_address const * insecure_address, IN_ADDR * xbox_address)
{
    bool succeeded = false;
#line 1204 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(insecure_address);
#line 1205 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\transport\\transport_security.cpp"
    assert(xbox_address);

    if (transport_address_valid(insecure_address) && insecure_address->address_length == IPV4_ADDRESS_LENGTH)
    {
        xbox_address->s_addr = insecure_address->address.ipv4_address;
        if (xbox_address->S_un.S_un_b.s_b1 == 0)
        {
            succeeded = true;
        }
    }
    return succeeded;
}
