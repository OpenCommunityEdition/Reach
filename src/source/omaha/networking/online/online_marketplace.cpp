/* ---------- headers */

#include "omaha\networking\online\online_marketplace.h"
#include "omaha\networking\online\online_error.h"
#include "omaha\interface\c_controller.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\interface\c_player_profile.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"

#include <string.h>

/* ---------- constants */

#ifndef VALID_HANDLE
#define VALID_HANDLE(handle) (((handle) != NULL) && ((handle) != INVALID_HANDLE_VALUE))
#endif

/* ---------- public code */

#line 18 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
c_online_marketplace_enumerate_offers_task::c_online_marketplace_enumerate_offers_task() :
    c_overlapped_task(__FILE__, __LINE__)
{
    m_controller_index = k_no_controller;
    m_enumeration_handle = INVALID_HANDLE_VALUE;
    m_overlapped_results_buffer = NULL;
    m_result_count = 0;
}

c_online_marketplace_enumerate_offers_task::~c_online_marketplace_enumerate_offers_task()
{
    cleanup();
}

void c_online_marketplace_enumerate_offers_task::initialize(char const * file, long line, e_controller_index controller_index, unsigned long offer_filter_flags)
{
#line 42 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(!busy());

    set_file(file);
    set_line(line);
    m_controller_index = controller_index;
    m_offer_filter_flags = offer_filter_flags;
    m_enumeration_handle = INVALID_HANDLE_VALUE;
    m_result_count = 0;
}

char const * c_online_marketplace_enumerate_offers_task::get_context_string() const
{
    return "XMarketplaceCreateOfferEnumerator";
}

unsigned long c_online_marketplace_enumerate_offers_task::start(void * platform_handle)
{
#line 64 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(m_enumeration_handle == INVALID_HANDLE_VALUE);

    unsigned long result = static_cast<unsigned long>(E_FAIL);
    m_result_count = 0;

    if (controller_get(m_controller_index)->is_signed_in_to_live())
    {
        unsigned long buffer_size = 0;
        result = XMarketplaceCreateOfferEnumerator(
            m_controller_index,
            0xFFFFFFFF,
            m_offer_filter_flags,
            k_maximum_number_of_offers_to_enumerate,
            &buffer_size,
            &m_enumeration_handle);
        if (result == ERROR_SUCCESS)
        {
#line 79 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
            assert(VALID_HANDLE(m_enumeration_handle));
            result = ERROR_CANCELLED;
            generate_event(_event_message, "networking:online:marketplace: XMarketplaceCreateOfferEnumerator succeeded and wants %d bytes", buffer_size);
#line 85 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
            m_overlapped_results_buffer = overlapped_malloc_tracked(buffer_size, __FILE__, __LINE__);
            memset(m_overlapped_results_buffer, 0, buffer_size);
            if (m_overlapped_results_buffer != NULL)
            {
                result = XEnumerate(
                    m_enumeration_handle,
                    m_overlapped_results_buffer,
                    buffer_size,
                    NULL,
                    reinterpret_cast<XOVERLAPPED *>(platform_handle));
            }
        }
        if (result != ERROR_IO_PENDING)
        {
            cleanup();
        }
    }

    return result;
}

void c_online_marketplace_enumerate_offers_task::success(unsigned long return_result)
{
    generate_event(_event_message, "networking:online:marketplace: marketplace enumerate completed with %d results", return_result);
#line 113 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(m_result_count == 0);

    XMARKETPLACE_CONTENTOFFER_INFO * offers = reinterpret_cast<XMARKETPLACE_CONTENTOFFER_INFO *>(m_overlapped_results_buffer);
    for (unsigned long offer_index = 0; offer_index < return_result; offer_index++)
    {
        XMARKETPLACE_CONTENTOFFER_INFO * offer = &offers[offer_index];
        generate_event(_event_status, "networking:online:marketplace: offer_id=%I64x, name=%S", offer->qwOfferID, offer->wszOfferName);
        m_results[m_result_count].offer_id = offer->qwOfferID;
        m_result_count++;
    }
}

void c_online_marketplace_enumerate_offers_task::cleanup()
{
    if (VALID_HANDLE(m_enumeration_handle))
    {
        CloseHandle(m_enumeration_handle);
        m_enumeration_handle = INVALID_HANDLE_VALUE;
    }
}

void c_online_marketplace_enumerate_offers_task::complete()
{
    cleanup();
    if (m_overlapped_results_buffer != NULL)
    {
        overlapped_free(m_overlapped_results_buffer);
        m_overlapped_results_buffer = NULL;
    }
}

void c_online_marketplace_enumerate_offers_task::reset()
{
    c_overlapped_task::reset();
    cleanup();
#line 163 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(m_enumeration_handle == INVALID_HANDLE_VALUE);
}

bool c_online_marketplace_enumerate_offers_task::is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error)
{
    return
        (calling_result == ERROR_SUCCESS || calling_result == ERROR_IO_PENDING) &&
        ((overlapped_error == ERROR_SUCCESS && overlapped_extended_error == ERROR_SUCCESS) ||
         (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == static_cast<unsigned long>(__HRESULT_FROM_WIN32(ERROR_NO_MORE_FILES))));
}

#line 184 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
c_online_marketplace_enumerate_assets_task::c_online_marketplace_enumerate_assets_task() :
    c_overlapped_task(__FILE__, __LINE__)
{
    m_controller_index = k_no_controller;
    m_enumeration_handle = INVALID_HANDLE_VALUE;
    m_overlapped_results_buffer = NULL;
    m_result_count = 0;
}

c_online_marketplace_enumerate_assets_task::~c_online_marketplace_enumerate_assets_task()
{
    cleanup();
}

void c_online_marketplace_enumerate_assets_task::initialize(char const * file, long line, e_controller_index controller_index)
{
#line 207 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(!busy());

    set_file(file);
    set_line(line);
    m_controller_index = controller_index;
    m_enumeration_handle = INVALID_HANDLE_VALUE;
    m_result_count = 0;
}

char const * c_online_marketplace_enumerate_assets_task::get_context_string() const
{
    return "XMarketplaceCreateAssetEnumerator";
}

unsigned long c_online_marketplace_enumerate_assets_task::start(void * platform_handle)
{
#line 228 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(m_enumeration_handle == INVALID_HANDLE_VALUE);

    unsigned long result = static_cast<unsigned long>(E_FAIL);
    m_result_count = 0;

    if (controller_get(m_controller_index)->is_signed_in_to_live())
    {
        unsigned long buffer_size = 0;
        result = XMarketplaceCreateAssetEnumerator(
            m_controller_index,
            k_maximum_number_of_assets_to_enumerate,
            &buffer_size,
            &m_enumeration_handle);
        if (result == ERROR_SUCCESS)
        {
#line 243 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
            assert(VALID_HANDLE(m_enumeration_handle));
            result = ERROR_CANCELLED;
            generate_event(_event_message, "networking:online:marketplace: XMarketplaceCreateAssetEnumerator succeeded and wants %d bytes", buffer_size);
#line 249 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
            m_overlapped_results_buffer = overlapped_malloc_tracked(buffer_size, __FILE__, __LINE__);
            memset(m_overlapped_results_buffer, 0, buffer_size);
            if (m_overlapped_results_buffer != NULL)
            {
                result = XEnumerate(
                    m_enumeration_handle,
                    m_overlapped_results_buffer,
                    buffer_size,
                    NULL,
                    reinterpret_cast<XOVERLAPPED *>(platform_handle));
            }
        }
        if (result != ERROR_IO_PENDING)
        {
            cleanup();
        }
    }

    return result;
}

void c_online_marketplace_enumerate_assets_task::success(unsigned long return_result)
{
    generate_event(_event_message, "networking:online:marketplace: marketplace enumerate completed with %d results", return_result);
#line 278 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(return_result == 0 || return_result == 1);
#line 279 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(m_result_count == 0);

    if (return_result == 1)
    {
        XMARKETPLACE_ASSET_PACKAGE * package = &reinterpret_cast<XMARKETPLACE_ASSET_ENUMERATE_REPLY *>(m_overlapped_results_buffer)->assetPackage;
        for (unsigned long asset_index = 0; asset_index < package->cAssets; asset_index++)
        {
            XMARKETPLACE_ASSET * asset = &package->aAssets[asset_index];
            generate_event(_event_status, "networking:online:marketplace: asset_id=%08X, quantity=%d", asset->dwAssetID, asset->dwQuantity);
            m_results[m_result_count] = *asset;
            m_result_count++;
        }
    }
}

void c_online_marketplace_enumerate_assets_task::cleanup()
{
    if (VALID_HANDLE(m_enumeration_handle))
    {
        CloseHandle(m_enumeration_handle);
        m_enumeration_handle = INVALID_HANDLE_VALUE;
    }
}

void c_online_marketplace_enumerate_assets_task::complete()
{
    cleanup();
    if (m_overlapped_results_buffer != NULL)
    {
        overlapped_free(m_overlapped_results_buffer);
        m_overlapped_results_buffer = NULL;
    }
}

void c_online_marketplace_enumerate_assets_task::reset()
{
    c_overlapped_task::reset();
    cleanup();
#line 333 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(m_enumeration_handle == INVALID_HANDLE_VALUE);
}

bool c_online_marketplace_enumerate_assets_task::is_result_successful(unsigned long calling_result, unsigned long overlapped_error, unsigned long overlapped_extended_error)
{
    return
        (calling_result == ERROR_SUCCESS || calling_result == ERROR_IO_PENDING) &&
        ((overlapped_error == ERROR_SUCCESS && overlapped_extended_error == ERROR_SUCCESS) ||
         (overlapped_error == ERROR_FUNCTION_FAILED && overlapped_extended_error == static_cast<unsigned long>(__HRESULT_FROM_WIN32(ERROR_NO_MORE_FILES))));
}

#line 354 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
c_online_marketplace_consume_asset_task::c_online_marketplace_consume_asset_task() :
    c_overlapped_task(__FILE__, __LINE__)
{
    m_controller_index = k_no_controller;
}

c_online_marketplace_consume_asset_task::~c_online_marketplace_consume_asset_task()
{
}

void c_online_marketplace_consume_asset_task::initialize(char const * file, long line, e_controller_index controller_index, XMARKETPLACE_ASSET const * asset)
{
#line 373 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(!busy());

    set_file(file);
    set_line(line);
    m_controller_index = controller_index;
    m_asset = *asset;
}

char const * c_online_marketplace_consume_asset_task::get_context_string() const
{
    return "XMarketplaceConsumeAssets";
}

unsigned long c_online_marketplace_consume_asset_task::start(void * platform_handle)
{
    unsigned long result = static_cast<unsigned long>(E_FAIL);
    if (controller_get(m_controller_index)->is_signed_in_to_live())
    {
        result = XMarketplaceConsumeAssets(
            m_controller_index,
            1,
            &m_asset,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    return result;
}

#line 409 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
c_online_marketplace_purchase_task::c_online_marketplace_purchase_task() :
    c_overlapped_task(__FILE__, __LINE__)
{
    m_controller_index = k_no_controller;
    m_entry_point = _entry_point_paid;
    m_offer_id_count = 0;
    m_purchase_result = E_FAIL;
}

c_online_marketplace_purchase_task::~c_online_marketplace_purchase_task()
{
}

void c_online_marketplace_purchase_task::initialize(char const * file, long line, e_controller_index controller_index, e_entry_point entry_point, unsigned __int64 const * offer_ids, long offer_id_count)
{
#line 433 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(offer_ids);
#line 434 "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\networking\\online\\online_marketplace.cpp"
    assert(!busy());

    set_file(file);
    set_line(line);
    m_controller_index = controller_index;
    m_entry_point = entry_point;
    for (m_offer_id_count = 0; m_offer_id_count < offer_id_count && m_offer_id_count < k_max_offer_count; m_offer_id_count++)
    {
        m_offer_ids[m_offer_id_count] = offer_ids[m_offer_id_count];
    }
    m_purchase_result = E_FAIL;
}

char const * c_online_marketplace_purchase_task::get_context_string() const
{
    return "XShowMarketplaceDownloadItemsUI";
}

unsigned long c_online_marketplace_purchase_task::start(void * platform_handle)
{
    unsigned long result = static_cast<unsigned long>(E_FAIL);
    if (controller_get(m_controller_index)->is_signed_in_to_live())
    {
        result = XShowMarketplaceDownloadItemsUI(
            m_controller_index,
            m_entry_point == _entry_point_paid ? XSHOWMARKETPLACEDOWNLOADITEMS_ENTRYPOINT_PAIDITEMS : XSHOWMARKETPLACEDOWNLOADITEMS_ENTRYPOINT_FREEITEMS,
            m_offer_ids,
            m_offer_id_count,
            &m_purchase_result,
            reinterpret_cast<XOVERLAPPED *>(platform_handle));
    }
    return result;
}

void c_online_marketplace_purchase_task::success(unsigned long return_result)
{
    generate_event(_event_message, "networking:online:marketplace: XShowMarketplaceDownloadItemsUI result: %s", online_error_get_string(static_cast<unsigned long>(m_purchase_result)).get_string());
}
