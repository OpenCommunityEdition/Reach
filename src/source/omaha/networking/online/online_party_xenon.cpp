#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_party_xenon.cpp"

/* ---------- headers */

#include "omaha\networking\online\online_party_xenon.h"

#include <string.h>
#include <xtl.h>
#include <xparty.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool online_party_get_membership(s_online_party * party)
{
    s_online_party user_list;
    bool success = false;
    HRESULT hr = E_FAIL;
    memset(party, 0, sizeof(*party));
    memset(&user_list, 0, sizeof(user_list));
    hr = XPartyGetUserList(reinterpret_cast<XPARTY_USER_LIST *>(&user_list));
    if (hr != S_OK && hr != XPARTY_E_NOT_IN_PARTY)
    {
        generate_event(_event_warning, "networking:online:party: failed to call XPartyGetUserList [%d]", hr);
    }
    else
    {
        *party = user_list;
        success = true;
    }
    return success;
}

unsigned __int64 online_party_get_bandwidth_used_since_boot(void)
{
    unsigned __int64 bandwidth_used = 0;
    XPartyGetBandwidth(XPARTY_BANDWIDTH_UPLOAD_TOTAL_BYTES, &bandwidth_used);
    return bandwidth_used;
}

bool online_party_user_is_local(s_online_party_user const * online_party_user)
{
    assert_tag_debug_untracked_jul_11_2011(60, online_party_user);
    return (online_party_user->flags & XPARTY_USER_ISLOCAL) != 0;
}

bool online_party_user_is_in_party_voice(s_online_party_user const * online_party_user)
{
    assert_tag_debug_untracked_jul_11_2011(68, online_party_user);
    return (online_party_user->flags & XPARTY_USER_ISINPARTYVOICE) != 0;
}

bool online_party_user_is_talking(s_online_party_user const * online_party_user)
{
    assert_tag_debug_untracked_jul_11_2011(76, online_party_user);
    return (online_party_user->flags & XPARTY_USER_ISTALKING) != 0;
}

bool online_party_user_in_game_session(s_online_party_user const * online_party_user)
{
    assert_tag_debug_untracked_jul_11_2011(84, online_party_user);
    return (online_party_user->flags & XPARTY_USER_ISINGAMESESSION) != 0;
}

/* ---------- private code */
