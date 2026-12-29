#pragma once
#ifndef __NETWORK_STATUS_COMPONENT_H__
#define __NETWORK_STATUS_COMPONENT_H__

/* ---------- headers */

#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\game\player_appearance.h"
#include "omaha\input\controllers.h"
#include "omaha\interface\cui\cui_object_component.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\text\static_wchar_string.h"

/* ---------- constants */

/* ---------- definitions */

class c_cui_update_context;

class c_network_status_component :
    public c_cui_object_component
{
public:
    enum e_quality_rating
    {
        _quality_rating_unknown = 0,
        _quality_rating_poor = 1,
        _quality_rating_moderate = 2,
        _quality_rating_good = 3,
        k_quality_rating_count = 4
    };

    c_network_status_component(void);
    c_network_status_component(c_network_status_component const & other);

    c_enum<e_quality_rating, unsigned char, _quality_rating_unknown, k_quality_rating_count> get_nat_rating(void) const
    {
        return m_nat_rating;
    }
    c_enum<e_quality_rating, unsigned char, _quality_rating_unknown, k_quality_rating_count> get_bandwidth_rating(void) const
    {
        return m_bandwidth_rating;
    }
    c_enum<e_quality_rating, unsigned char, _quality_rating_unknown, k_quality_rating_count> get_packet_loss_rating(void) const
    {
        return m_packet_loss_rating;
    }
    wchar_t const * get_url(void) const
    {
        return m_url.get_string();
    }
    c_enum<e_controller_index, short, k_no_controller, k_any_controller> get_controller_index(void) const
    {
        return m_controller_index;
    }
    void set_controller_index(c_enum<e_controller_index, short, k_no_controller, k_any_controller> controller_index)
    {
        m_controller_index = controller_index;
    }
    char const * get_sneakernet_code(void) const
    {
        return m_sneakernet_code.get_string();
    }

protected:
    virtual void do_update(c_cui_update_context * update_context);

private:
    void update_items(void);

    e_quality_rating m_nat_rating;
    e_quality_rating m_bandwidth_rating;
    e_quality_rating m_packet_loss_rating;
    c_static_wchar_string<256> m_url;
    e_controller_index m_controller_index;
    unsigned __int64 m_player_xuid;
    s_player_appearance m_player_appearance;
    c_static_string<256> m_sneakernet_code;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __NETWORK_STATUS_COMPONENT_H__

