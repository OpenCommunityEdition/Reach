#pragma once
#ifndef __ONLINE_MARKETPLACE_H__
#define __ONLINE_MARKETPLACE_H__

/* ---------- headers */

#include <xtl.h>
#include "omaha\cseries\async_xoverlapped.h"
#include "omaha\input\controllers.h"

/* ---------- constants */

/* ---------- definitions */

class c_online_marketplace_enumerate_offers_task :
    public c_overlapped_task
{
public:
    enum e_offer_filter_flags
    {
        _offer_filter_bnet_pro_subscription_bit = 0,
    };

    struct s_enumerated_offer
    {
        unsigned __int64 offer_id;
    };

    enum
    {
        k_maximum_number_of_offers_to_enumerate = 32,
    };

private:
    e_controller_index m_controller_index;
    unsigned long m_offer_filter_flags;
    void * m_enumeration_handle;
    void * m_overlapped_results_buffer;
    s_enumerated_offer m_results[k_maximum_number_of_offers_to_enumerate];
    long m_result_count;

    void cleanup();

public:
    c_online_marketplace_enumerate_offers_task();
    virtual ~c_online_marketplace_enumerate_offers_task();
    void initialize(char const * file, long line, e_controller_index controller_index, unsigned long offer_filter_flags);
    virtual char const * get_context_string() const;
    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    virtual void complete();
    virtual void reset();
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
};

class c_online_marketplace_enumerate_assets_task :
    public c_overlapped_task
{
public:
    enum
    {
        k_maximum_number_of_assets_to_enumerate = 32,
    };

private:
    e_controller_index m_controller_index;
    void * m_enumeration_handle;
    void * m_overlapped_results_buffer;
    XMARKETPLACE_ASSET m_results[k_maximum_number_of_assets_to_enumerate];
    long m_result_count;

    void cleanup();

public:
    c_online_marketplace_enumerate_assets_task();
    virtual ~c_online_marketplace_enumerate_assets_task();
    void initialize(char const * file, long line, e_controller_index controller_index);
    virtual char const * get_context_string() const;
    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    virtual void complete();
    virtual void reset();
    virtual bool is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error);
    long get_result_count(void) const
    {
        return m_result_count;
    }
    _XMARKETPLACE_ASSET const * get_results(void) const
    {
        return m_results;
    }
};

class c_online_marketplace_consume_asset_task :
    public c_overlapped_task
{
private:
    e_controller_index m_controller_index;
    XMARKETPLACE_ASSET m_asset;

public:
    c_online_marketplace_consume_asset_task();
    virtual ~c_online_marketplace_consume_asset_task();
    void initialize(char const * file, long line, e_controller_index controller_index, _XMARKETPLACE_ASSET const * asset);
    virtual char const * get_context_string() const;
    virtual unsigned long start(void * platform_handle);
};

class c_online_marketplace_purchase_task :
    public c_overlapped_task
{
public:
    enum e_entry_point
    {
        _entry_point_free = 0,
        _entry_point_paid = 1,
    };

    static unsigned int const k_max_offer_count = 4;

private:
    e_controller_index m_controller_index;
    e_entry_point m_entry_point;
    unsigned __int64 m_offer_ids[k_max_offer_count];
    long m_offer_id_count;
    HRESULT m_purchase_result;

public:
    c_online_marketplace_purchase_task();
    virtual ~c_online_marketplace_purchase_task();
    void initialize(char const * file, long line, e_controller_index controller_index, e_entry_point entry_point, unsigned __int64 const * offer_ids, long offer_id_count);
    virtual char const * get_context_string() const;
    virtual unsigned long start(void * platform_handle);
    virtual void success(unsigned long return_result);
    e_controller_index get_controller_index(void) const
    {
        return m_controller_index;
    }
    long get_purchase_result(void) const
    {
        return m_purchase_result;
    }
};

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

#endif // __ONLINE_MARKETPLACE_H__

