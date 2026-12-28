#pragma once
#ifndef __MARKETPLACE_OFFER_COMPONENT_H__
#define __MARKETPLACE_OFFER_COMPONENT_H__

/* ---------- headers */

#include "omaha\interface\components\event_handler_component.h"

/* ---------- constants */

/* ---------- definitions */

class c_marketplace_offer_component : public c_event_handler_component
{
public:
    c_marketplace_offer_component(void);
    c_marketplace_offer_component(c_marketplace_offer_component const & other);

    unsigned __int64 get_marketplace_offer_id(void) const;
    void set_marketplace_offer_id(unsigned __int64 marketplace_offer_id);

protected:
    virtual void do_handle_event(c_cui_update_context * update_context, c_event_component * event);

private:
    unsigned __int64 m_marketplace_offer_id;
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __MARKETPLACE_OFFER_COMPONENT_H__

