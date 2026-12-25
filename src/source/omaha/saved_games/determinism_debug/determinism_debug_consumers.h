#ifndef __DETERMINISM_DEBUG_CONSUMERS_H__
#define __DETERMINISM_DEBUG_CONSUMERS_H__
#pragma once

/* ---------- headers */

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\static_string.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\crc.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_log.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\saved_games\\determinism_debug\\determinism_debug_consumers.h"

/* ---------- constants */

/* ---------- definitions */

struct s_game_state_consumer_iterator
{
    unsigned char data[128];

    template<typename t_type>
    t_type * get(void) const;
};

class c_game_state_consumer_interface
{
public:
    virtual void iterate_begin(s_game_state_consumer_iterator * iterator, void const * game_state_allocation_base) = 0;
    virtual bool iterate_next(s_game_state_consumer_iterator * iterator) = 0;
    virtual long get_item_index(s_game_state_consumer_iterator const * iterator) = 0;
    virtual long get_item_size(s_game_state_consumer_iterator const * iterator) = 0;
    virtual void describe_item(s_game_state_consumer_iterator const * iterator, c_static_string<128> * description_out) = 0;
    virtual unsigned long get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address) = 0;
    virtual void get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out) = 0;
    virtual bool compare_deterministic_item_data(long item_1_index, long item_1_size, void const * item_1_data, long item_2_index, long item_2_size, void const * item_2_data) = 0;
};

template<typename T>
class c_game_state_consumer_datum_array : public c_game_state_consumer_interface
{
public:
    virtual void iterate_begin(s_game_state_consumer_iterator * iterator, void const * game_state_allocation_base);
    virtual bool iterate_next(s_game_state_consumer_iterator * iterator);
    virtual bool iterate_next_in_range(s_game_state_consumer_iterator * iterator, long minimum_index, long count);
    virtual long get_item_index(s_game_state_consumer_iterator const * iterator);
    virtual long get_item_size(s_game_state_consumer_iterator const * iterator);
    virtual void describe_item(s_game_state_consumer_iterator const * iterator, c_static_string<128> * description_out);
    virtual unsigned long get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
    virtual bool compare_deterministic_item_data(long item_1_index, long item_1_size, void const * item_1_data, long item_2_index, long item_2_size, void const * item_2_data);

    static T * g_m_item_1_data;
    static T * g_m_item_2_data;

protected:
    static c_data_iterator<T> * get_data_iterator(s_game_state_consumer_iterator const * iterator);
};

template<typename T, int count>
class c_game_state_consumer_generic : public c_game_state_consumer_interface
{
public:
    virtual void iterate_begin(s_game_state_consumer_iterator * iterator, void const * game_state_allocation_base);
    virtual bool iterate_next(s_game_state_consumer_iterator * iterator);
    virtual long get_item_index(s_game_state_consumer_iterator const * iterator);
    virtual long get_item_size(s_game_state_consumer_iterator const * iterator);
    virtual void describe_item(s_game_state_consumer_iterator const * iterator, c_static_string<128> * description_out);
    virtual unsigned long get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address);
    virtual void get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out);
    virtual bool compare_deterministic_item_data(long item_1_index, long item_1_size, void const * item_1_data, long item_2_index, long item_2_size, void const * item_2_data);

    static T * g_m_item_1_data;
    static T * g_m_item_2_data;

protected:
    static long get_iterator_index(s_game_state_consumer_iterator const * iterator);
    static void set_iterator_index(s_game_state_consumer_iterator * iterator, long index);
};

struct s_game_state_consumer_registration_item
{
    char const * name;
    c_game_state_consumer_interface * consumer_interface;
};

/* ---------- prototypes */

/* ---------- globals */

extern s_game_state_consumer_registration_item g_game_state_consumer_registration_list[];
extern long k_game_state_consumer_registration_list_count;

template<typename T>
T * c_game_state_consumer_datum_array<T>::g_m_item_1_data;

template<typename T>
T * c_game_state_consumer_datum_array<T>::g_m_item_2_data;

template<typename T, int count>
T * c_game_state_consumer_generic<T, count>::g_m_item_1_data;

template<typename T, int count>
T * c_game_state_consumer_generic<T, count>::g_m_item_2_data;

/* ---------- public code */

template<typename t_type>
t_type * s_game_state_consumer_iterator::get(void) const
{
    return reinterpret_cast<t_type *>(const_cast<unsigned char *>(data));
}

template<typename T>
void c_game_state_consumer_datum_array<T>::iterate_begin(s_game_state_consumer_iterator * iterator, void const * game_state_allocation_base)
{
    c_data_iterator<T> * data_iterator = NULL;

    assert_tag_debug_untracked_jul_11_2011(107, iterator);
    assert_tag_debug_untracked_jul_11_2011(108, game_state_allocation_base);

    data_iterator = get_data_iterator(iterator);
    data_iterator->begin(static_cast<s_data_array *>(const_cast<void *>(game_state_allocation_base)));
}

template<typename T>
bool c_game_state_consumer_datum_array<T>::iterate_next(s_game_state_consumer_iterator * iterator)
{
    c_data_iterator<T> * data_iterator = NULL;
    bool next_available = false;

    assert_tag_debug_untracked_jul_11_2011(123, iterator);

    data_iterator = get_data_iterator(iterator);
    next_available = data_iterator->next();
    return next_available;
}

template<typename T>
bool c_game_state_consumer_datum_array<T>::iterate_next_in_range(s_game_state_consumer_iterator * iterator, long minimum_index, long count)
{
    c_data_iterator<T> * data_iterator = NULL;
    bool next_available = false;

    assert_tag_debug_untracked_jul_11_2011(140, iterator);

    data_iterator = get_data_iterator(iterator);
    next_available = data_iterator->next();
    while (next_available && (data_iterator->get_absolute_index() < minimum_index || data_iterator->get_absolute_index() >= count))
    {
        next_available = data_iterator->next();
    }
    return next_available;
}

template<typename T>
long c_game_state_consumer_datum_array<T>::get_item_index(s_game_state_consumer_iterator const * iterator)
{
    c_data_iterator<T> * data_iterator = NULL;
    long item_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(160, iterator);

    data_iterator = get_data_iterator(iterator);
    item_index = data_iterator->get_index();
    return item_index;
}

template<typename T>
long c_game_state_consumer_datum_array<T>::get_item_size(s_game_state_consumer_iterator const * iterator)
{
    assert_tag_debug_untracked_jul_11_2011(172, iterator);

    return sizeof(T);
}

template<typename T>
void c_game_state_consumer_datum_array<T>::describe_item(s_game_state_consumer_iterator const * iterator, c_static_string<128> * description_out)
{
    long item_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(184, iterator);
    assert_tag_debug_untracked_jul_11_2011(185, description_out);

    item_index = get_item_index(iterator);
    description_out->print("item %d", item_index);
}

template<typename T>
unsigned long c_game_state_consumer_datum_array<T>::get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address)
{
    T const * datum = NULL;

    assert_tag_debug_untracked_jul_11_2011(201, index != NONE);
    assert_tag_debug_untracked_jul_11_2011(202, game_state_base_address);

    datum = static_cast<T const *>(datum_get_absolute(static_cast<s_data_array *>(const_cast<void *>(game_state_base_address)), DATUM_INDEX_TO_ABSOLUTE_INDEX(index)));
    crc = fast_checksum(crc, datum);
    return crc;
}

template<typename T>
void c_game_state_consumer_datum_array<T>::get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out)
{
    T const * datum = NULL;

    assert_tag_debug_untracked_jul_11_2011(221, index != NONE);
    assert_tag_debug_untracked_jul_11_2011(222, game_state_base_address);
    assert_tag_debug_untracked_jul_11_2011(223, data_out);
    assert_tag_debug_untracked_jul_11_2011(224, max_size > 0);
    assert_tag_debug_untracked_jul_11_2011(225, size_out);
    assert_tag_debug_untracked_jul_11_2011(227, sizeof(T) <= max_size);

    datum = static_cast<T const *>(datum_get_absolute(static_cast<s_data_array *>(const_cast<void *>(game_state_base_address)), DATUM_INDEX_TO_ABSOLUTE_INDEX(index)));
    *size_out = sizeof(T);
    memcpy(data_out, datum, sizeof(T));
}

template<typename T>
bool c_game_state_consumer_datum_array<T>::compare_deterministic_item_data(long item_1_index, long item_1_size, void const * item_1_data, long item_2_index, long item_2_size, void const * item_2_data)
{
    bool identical = false;

    assert_tag_debug_untracked_jul_11_2011(247, item_1_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(248, item_1_size > 0);
    assert_tag_debug_untracked_jul_11_2011(249, item_1_data);
    assert_tag_debug_untracked_jul_11_2011(250, item_2_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(251, item_2_size > 0);
    assert_tag_debug_untracked_jul_11_2011(252, item_2_data);
    assert_tag_debug_untracked_jul_11_2011(254, item_1_size == item_2_size);

    g_m_item_1_data = static_cast<T *>(const_cast<void *>(item_1_data));
    g_m_item_2_data = static_cast<T *>(const_cast<void *>(item_2_data));

    identical = memcmp(item_1_data, item_2_data, item_1_size) == 0;
    if (!identical)
    {
        for (long byte_index = 0; byte_index < item_1_size; byte_index++)
        {
            if (static_cast<unsigned char const *>(item_1_data)[byte_index] != static_cast<unsigned char const *>(item_2_data)[byte_index])
            {
                determinism_log_status(_determinism_log_status_level_error, "item compare: offset %d address %p", byte_index, &static_cast<unsigned char const *>(item_1_data)[byte_index]);
                dwarn("item compare failed");
                break;
            }
        }
    }
    return identical;
}

template<typename T>
c_data_iterator<T> * c_game_state_consumer_datum_array<T>::get_data_iterator(s_game_state_consumer_iterator const * iterator)
{
    assert_tag_debug_untracked_jul_11_2011(280, iterator);

    return iterator->get<c_data_iterator<T> >();
}

template<typename T, int count>
void c_game_state_consumer_generic<T, count>::iterate_begin(s_game_state_consumer_iterator * iterator, void const * game_state_allocation_base)
{
    assert_tag_debug_untracked_jul_11_2011(292, iterator);
    assert_tag_debug_untracked_jul_11_2011(293, game_state_allocation_base);

    set_iterator_index(iterator, NONE);
}

template<typename T, int count>
bool c_game_state_consumer_generic<T, count>::iterate_next(s_game_state_consumer_iterator * iterator)
{
    long current_index = NONE;
    bool next_available = false;

    assert_tag_debug_untracked_jul_11_2011(307, iterator);

    current_index = get_iterator_index(iterator);
    if (current_index < count)
    {
        set_iterator_index(iterator, current_index + 1);
        next_available = current_index + 1 < count;
    }
    return next_available;
}

template<typename T, int count>
long c_game_state_consumer_generic<T, count>::get_item_index(s_game_state_consumer_iterator const * iterator)
{
    long current_index = NONE;

    assert_tag_debug_untracked_jul_11_2011(326, iterator);

    current_index = get_iterator_index(iterator);
    assert_tag_debug_untracked_jul_11_2011(329, VALID_INDEX(current_index, count));
    return current_index;
}

template<typename T, int count>
long c_game_state_consumer_generic<T, count>::get_item_size(s_game_state_consumer_iterator const * iterator)
{
    long size = NONE;

    assert_tag_debug_untracked_jul_11_2011(340, iterator);

    size = sizeof(T);
    return size;
}

template<typename T, int count>
void c_game_state_consumer_generic<T, count>::describe_item(s_game_state_consumer_iterator const * iterator, c_static_string<128> * description_out)
{
    assert_tag_debug_untracked_jul_11_2011(352, iterator);
    assert_tag_debug_untracked_jul_11_2011(353, description_out);

    description_out->set("GENERIC");
}

template<typename T, int count>
unsigned long c_game_state_consumer_generic<T, count>::get_deterministic_item_checksum(unsigned long crc, long index, void const * game_state_base_address)
{
    T const * item = static_cast<T const *>(game_state_base_address);

    assert_tag_debug_untracked_jul_11_2011(368, VALID_INDEX(index, count));
    assert_tag_debug_untracked_jul_11_2011(369, game_state_base_address);

    item += index;
    crc = fast_checksum(crc, item);
    return crc;
}

template<typename T, int count>
void c_game_state_consumer_generic<T, count>::get_deterministic_item_data(long index, void const * game_state_base_address, void * data_out, long max_size, long * size_out)
{
    void const * item = NULL;

    assert_tag_debug_untracked_jul_11_2011(388, VALID_INDEX(index, count));
    assert_tag_debug_untracked_jul_11_2011(389, game_state_base_address);
    assert_tag_debug_untracked_jul_11_2011(390, data_out);
    assert_tag_debug_untracked_jul_11_2011(391, max_size);
    assert_tag_debug_untracked_jul_11_2011(392, size_out);
    assert_tag_debug_untracked_jul_11_2011(394, sizeof(T) <= max_size);

    item = offset_pointer(const_cast<void *>(game_state_base_address), sizeof(T) * index);
    memcpy(data_out, item, sizeof(T));
    *size_out = sizeof(T);
}

template<typename T, int count>
bool c_game_state_consumer_generic<T, count>::compare_deterministic_item_data(long item_1_index, long item_1_size, void const * item_1_data, long item_2_index, long item_2_size, void const * item_2_data)
{
    bool identical = false;

    assert_tag_debug_untracked_jul_11_2011(414, item_1_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(415, item_1_size > 0);
    assert_tag_debug_untracked_jul_11_2011(416, item_1_data);
    assert_tag_debug_untracked_jul_11_2011(417, item_1_index != NONE);
    assert_tag_debug_untracked_jul_11_2011(418, item_1_size > 0);
    assert_tag_debug_untracked_jul_11_2011(419, item_1_data);
    assert_tag_debug_untracked_jul_11_2011(421, item_1_size == item_2_size);

    g_m_item_1_data = static_cast<T *>(const_cast<void *>(item_1_data));
    g_m_item_2_data = static_cast<T *>(const_cast<void *>(item_2_data));

    identical = memcmp(item_1_data, item_2_data, item_1_size) == 0;
    if (!identical)
    {
        for (long byte_index = 0; byte_index < item_1_size; byte_index++)
        {
            if (static_cast<unsigned char const *>(item_1_data)[byte_index] != static_cast<unsigned char const *>(item_2_data)[byte_index])
            {
                generate_event(_event_warning, "item compare: offset %d address %p", byte_index, &static_cast<unsigned char const *>(item_1_data)[byte_index]);
                dwarn("item compare failed");
                break;
            }
        }
    }
    return identical;
}

template<typename T, int count>
long c_game_state_consumer_generic<T, count>::get_iterator_index(s_game_state_consumer_iterator const * iterator)
{
    long index_out = NONE;
    long const * iterator_index = NULL;

    assert_tag_debug_untracked_jul_11_2011(450, iterator);

    iterator_index = reinterpret_cast<long const *>(iterator->data);
    index_out = *iterator_index;
    return index_out;
}

template<typename T, int count>
void c_game_state_consumer_generic<T, count>::set_iterator_index(s_game_state_consumer_iterator * iterator, long index)
{
    long * iterator_index = NULL;

    assert_tag_debug_untracked_jul_11_2011(465, iterator);

    iterator_index = reinterpret_cast<long *>(iterator->data);
    *iterator_index = index;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")

#endif // __DETERMINISM_DEBUG_CONSUMERS_H__
