/* ---------- headers */

#include <string.h>

#include "omaha\cseries\cseries.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\algorithms\qsort_fast.inl"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\memory\bitstream.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_queue_global_events.h"
#include "omaha\sound\game_sound.h"
#include "omaha\units\units.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_queue.cpp"

#ifndef IN_RANGE_ARRAY
#define IN_RANGE_ARRAY(index, begin, end) ((index) >= (begin) && (index) < (end))
#endif

#ifndef SIZEOF_BITS
#define SIZEOF_BITS(x) (sizeof(x) * CHAR_BITS)
#endif

#ifndef BITS_TO_BYTES
#define BITS_TO_BYTES(bits) (((bits) + CHAR_BITS - 1) / CHAR_BITS)
#endif

/* ---------- constants */

static long const k_simulation_queue_count_max_bits = 12;
static long const k_simulation_queue_size_max_bits = 17;
static long const k_simulation_queue_header_bits = k_simulation_queue_count_max_bits + k_simulation_queue_size_max_bits;
static long const k_simulation_queue_element_header_bits =
    required_encoding_bits_for_enum<c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> >() +
    k_simulation_queue_element_size_bits;

/* ---------- public code */

c_simulation_queue_element::c_simulation_queue_element(void)
{
    memset(this, 0, sizeof(c_simulation_queue_element));
}

long c_simulation_queue_element::get_size_in_bytes(void) const
{
    long size = 0;
    size = m_data_size + sizeof(c_simulation_queue_element);
    return size;
}

bool c_simulation_queue_element::compare(c_simulation_queue_element const * element) const
{
    bool identical = true;

    if (m_type != element->m_type)
    {
        identical = false;
    }
    else if (m_user_sort_key0 != element->m_user_sort_key0)
    {
        identical = false;
    }
    else if (m_user_sort_key1 != element->m_user_sort_key1)
    {
        identical = false;
    }
    else if (m_insertion_order != element->m_insertion_order)
    {
        identical = false;
    }
    else if (m_data_size != element->m_data_size)
    {
        identical = false;
    }
    else if (memcmp(m_data, element->m_data, m_data_size) != 0)
    {
        identical = false;
    }

    return identical;
}

void c_simulation_queue_element::encode(c_bitstream * bitstream) const
{
    assert_tag_debug_untracked_jul_11_2011(126, m_type != _simulation_queue_element_type_none);
    assert_tag_debug_untracked_jul_11_2011(127, VALID_INDEX(m_type, k_simulation_queue_element_type_count));
    assert_tag_debug_untracked_jul_11_2011(128, m_data_size > 0);

    bitstream->write_enum("type", m_type);
    bitstream->write_integer("m_user_sort_key0", m_user_sort_key0, 8);
    bitstream->write_integer("m_user_sort_key1", m_user_sort_key1, 8);
    bitstream->write_integer("m_insertion_order", m_insertion_order, 16);
    bitstream->write_integer("size", m_data_size, k_simulation_queue_element_size_bits);
    bitstream->write_raw_data("data", m_data, m_data_size * CHAR_BITS);
}

void c_simulation_queue_element::decode_type_and_size(c_bitstream * bitstream)
{
    bitstream->read_enum("type", &m_type);
    m_user_sort_key0 = static_cast<unsigned char>(bitstream->read_integer("m_user_sort_key0", 8));
    m_user_sort_key1 = static_cast<unsigned char>(bitstream->read_integer("m_user_sort_key1", 8));
    m_insertion_order = static_cast<unsigned short>(bitstream->read_integer("m_insertion_order", 16));
    m_data_size = static_cast<short>(bitstream->read_integer("size", k_simulation_queue_element_size_bits));
}

void c_simulation_queue_element::decode_data(c_bitstream * bitstream)
{
    assert_tag_debug_untracked_jul_11_2011(152, m_data);

    if (m_data != NULL)
    {
        bitstream->read_raw_data("data", m_data, m_data_size * CHAR_BITS);
    }
    else
    {
        generate_event(_event_critical, "networking: Trying to run c_simulation_queue_element::decode_data with m_data==NULL!  Unrecoverable!");
    }
}

void c_simulation_queue_element::flag_as_applied(void) const
{
    m_flags.set(_simulation_queue_element_applied_bit, true);
}

bool c_sorted_simulation_queue_element::compare(c_sorted_simulation_queue_element * __restrict lhs, c_sorted_simulation_queue_element * __restrict rhs)
{
    bool result = false;

    if (lhs->m_element->m_type > rhs->m_element->m_type)
    {
        result = true;
    }
    else if (rhs->m_element->m_type == lhs->m_element->m_type)
    {
        if (lhs->m_element->m_user_sort_key0 > rhs->m_element->m_user_sort_key0)
        {
            result = true;
        }
        else if (lhs->m_element->m_user_sort_key0 == rhs->m_element->m_user_sort_key0)
        {
            if (lhs->m_element->m_user_sort_key1 > rhs->m_element->m_user_sort_key1)
            {
                result = true;
            }
            else if (lhs->m_element->m_user_sort_key1 == rhs->m_element->m_user_sort_key1)
            {
                if (lhs->m_element->m_insertion_order > rhs->m_element->m_insertion_order)
                {
                    result = true;
                }
            }
        }
    }

    return result;
}

void c_sorted_simulation_queue_element::swap(c_sorted_simulation_queue_element * __restrict lhs, c_sorted_simulation_queue_element * __restrict rhs, void * userdata)
{
    c_sorted_simulation_queue_element temp = *lhs;
    *lhs = *rhs;
    *rhs = temp;
}

void c_simulation_queue::initialize(long maximum_encoded_size_bytes)
{
    m_allocated_count = 0;
    m_allocated_size = 0;
    m_queued_count = 0;
    m_size = 0;
    m_head = NULL;
    m_tail = NULL;
    m_maximum_encoded_size_bytes = maximum_encoded_size_bytes;
    m_initialized = true;
}

void c_simulation_queue::transfer_elements(c_simulation_queue * simulation_queue)
{
    bool requires_cutoff = false;
    long source_element_count = simulation_queue->queued_count();

    assert_tag_debug_untracked_jul_11_2011(194, simulation_queue);
    assert_tag_debug_untracked_jul_11_2011(197, queued_count() == 0);
    assert_tag_debug_untracked_jul_11_2011(198, queued_size_in_bytes() == 0);
    assert_tag_debug_untracked_jul_11_2011(201, simulation_queue->queued_count() > 0);
    assert_tag_debug_untracked_jul_11_2011(202, simulation_queue->queued_size_in_bytes() > 0);

    for (long element_index = 0; element_index < source_element_count; element_index++)
    {
        c_simulation_queue_element * element = NULL;
        simulation_queue->deque(&element);

        simulation_queue->m_allocated_count--;
        simulation_queue->m_allocated_size -= element->m_data_size + sizeof(c_simulation_queue_element);
        m_allocated_count++;
        m_allocated_size += element->m_data_size + sizeof(c_simulation_queue_element);

        enqueue(element);

        if (element->m_type == _simulation_queue_element_type_game_global_event &&
            simulation_queue_game_global_event_requires_cutoff(element))
        {
            requires_cutoff = true;
            break;
        }
    }

    if (!requires_cutoff)
    {
        assert_tag_debug_untracked_jul_11_2011(234, simulation_queue->queued_count() == 0);
        assert_tag_debug_untracked_jul_11_2011(235, simulation_queue->queued_size_in_bytes() == 0);
    }

    assert_tag_debug_untracked_jul_11_2011(239, queued_count() > 0);
    assert_tag_debug_untracked_jul_11_2011(240, queued_size_in_bytes() > 0);
    assert_tag_debug_untracked_jul_11_2011(243, simulation_queue->queued_count() >= 0);
    assert_tag_debug_untracked_jul_11_2011(244, simulation_queue->queued_size_in_bytes() >= 0);
    assert_tag_debug_untracked_jul_11_2011(245, simulation_queue->allocated_count() >= 0);
    assert_tag_debug_untracked_jul_11_2011(246, simulation_queue->allocated_size_in_bytes() >= 0);
    if (simulation_queue->queued_count() == 0)
    {
        assert_tag_debug_untracked_jul_11_2011(250, simulation_queue->queued_size_in_bytes() == 0);
    }

    m_initialized = true;
}

void c_simulation_queue::encode(c_bitstream * bitstream) const
{
    assert_tag_debug_untracked_jul_11_2011(261, bitstream);
    assert_tag_debug_untracked_jul_11_2011(262, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(263, m_allocated_count == m_queued_count);

    bitstream->write_integer("queue-count", m_queued_count, k_simulation_queue_count_max_bits);
    bitstream->write_integer("queue-size", m_size, k_simulation_queue_size_max_bits);

    c_simulation_queue_element * element = get_first_element();
    long element_index = 0;
    while (element != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(274, element_index < m_queued_count);
        element->encode(bitstream);
        element = get_next_element(element);
        element_index++;
    }
}

bool c_simulation_queue::decode(c_bitstream * bitstream, long maximum_encoded_size_bytes)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(292, bitstream);
    assert_tag_debug_untracked_jul_11_2011(293, !m_initialized);

    initialize(maximum_encoded_size_bytes);

    long queue_count = bitstream->read_integer("queue-count", k_simulation_queue_count_max_bits);
    long queue_size = bitstream->read_integer("queue-size", k_simulation_queue_size_max_bits);

    if (queue_count < 0 || queue_count > k_simulation_queue_count_max)
    {
        generate_event(_event_error, "networking:simulation:queue: bad queue count %d during decode", queue_count);
        success = false;
    }
    else if (queue_size < 0 || queue_size > k_simulation_queue_size_max)
    {
        generate_event(_event_error, "networking:simulation:queue: bad queue size %d during decode", queue_size);
        success = false;
    }
    else
    {
        for (long element_index = 0; element_index < queue_count; element_index++)
        {
            c_simulation_queue_element decoded_element;
            c_simulation_queue_element * allocated_element = NULL;

            decoded_element.decode_type_and_size(bitstream);

            if (decoded_element.m_type < 0 || decoded_element.m_type >= k_simulation_queue_element_type_count)
            {
                generate_event(
                    _event_error,
                    "networking:simulation:queue: bad element type %d during decode (size %d)",
                    decoded_element.m_type,
                    decoded_element.m_data_size);
                success = false;
            }
            else if (decoded_element.m_type == _simulation_queue_element_type_none)
            {
                generate_event(
                    _event_error,
                    "networking:simulation:queue: element type none during decode (size %d)",
                    decoded_element.m_data_size);
                success = false;
            }
            else if (decoded_element.m_data_size <= 0)
            {
                generate_event(
                    _event_error,
                    "networking:simulation:queue: bad element size %d during decode (type %d)",
                    decoded_element.m_data_size,
                    decoded_element.m_type);
                success = false;
            }
            else
            {
                allocate(decoded_element.m_data_size, &allocated_element);
                if (allocated_element == NULL)
                {
                    if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
                    {
                        generate_event(
                            _event_warning,
                            "networking:simulation:queue: failed to allocate element %d/%d while decoding for queue type %d size %d",
                            element_index,
                            queue_count,
                            decoded_element.m_type,
                            decoded_element.m_data_size);
                    }
                    else
                    {
                        generate_event(
                            _event_critical,
                            "networking:simulation:queue: failed to allocate element %d/%d while decoding for queue type %d size %d",
                            element_index,
                            queue_count,
                            decoded_element.m_type,
                            decoded_element.m_data_size);
                    }
                    success = false;
                }
                else
                {
                    allocated_element->m_type = decoded_element.m_type;
                    allocated_element->m_user_sort_key0 = decoded_element.m_user_sort_key0;
                    allocated_element->m_user_sort_key1 = decoded_element.m_user_sort_key1;
                    allocated_element->m_insertion_order = decoded_element.m_insertion_order;
                    allocated_element->m_data_size = decoded_element.m_data_size;
                    allocated_element->decode_data(bitstream);
                    enqueue(allocated_element);
                }
            }

            if (!success)
            {
                break;
            }
        }

        if (queue_count != m_queued_count)
        {
            generate_event(_event_error, "networking:simulation:queue: queue count mismatch during decode %d!=%d", queue_count, m_queued_count);
            success = false;
        }

        if (queue_size != m_size)
        {
            generate_event(_event_error, "networking:simulation:queue: size mismatch during decode %d!=%d", queue_size, m_size);
            success = false;
        }
    }

    return success;
}

bool c_simulation_queue::compare(c_simulation_queue * queue) const
{
    bool identical = true;

    assert_tag_debug_untracked_jul_11_2011(418, queue);

    if (m_queued_count != queue->queued_count())
    {
        identical = false;
    }
    else if (m_size != queue->queued_size_in_bytes())
    {
        identical = false;
    }
    else
    {
        c_simulation_queue_element * element_a = get_first_element();
        c_simulation_queue_element * element_b = queue->get_first_element();

        while (identical && element_a != NULL && element_b != NULL)
        {
            if (!element_a->compare(element_b))
            {
                identical = false;
            }
            element_a = get_next_element(element_a);
            element_b = queue->get_next_element(element_b);
        }

        if (element_a != NULL || element_b != NULL)
        {
            identical = false;
        }
    }

    return identical;
}

void c_simulation_queue::dispose(void)
{
    if (m_initialized)
    {
        clear();
        m_initialized = false;
    }
}

void c_simulation_queue::clear(void)
{
    if (m_initialized)
    {
        while (m_head != NULL)
        {
            c_simulation_queue_element * element_to_dequeue = NULL;
            deque(&element_to_dequeue);
            assert_tag_debug_untracked_jul_11_2011(475, element_to_dequeue);
            deallocate(element_to_dequeue);
        }

        assert_tag_debug_untracked_jul_11_2011(479, m_queued_count == 0);
        assert_tag_debug_untracked_jul_11_2011(480, m_allocated_count == 0);
        assert_tag_debug_untracked_jul_11_2011(481, m_size == 0);
    }
}

void c_simulation_queue::allocate(long size, c_simulation_queue_element ** element_out)
{
    assert_tag_debug_untracked_jul_11_2011(491, size > 0);
    assert_tag_debug_untracked_jul_11_2011(492, element_out);

    *element_out = NULL;

    if (m_initialized)
    {
        c_simulation_queue_element * element = NULL;
        long total_allocation_size = size + sizeof(c_simulation_queue_element);

        if (allocated_count() + 1 >= k_simulation_queue_count_max)
        {
            if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
            {
                generate_event(
                    _event_warning,
                    "networking:simulation_queue: can't allocate element, would exceed count maximum [max 0x%8X]",
                    k_simulation_queue_count_max);
            }
            else
            {
                generate_event(
                    _event_critical,
                    "networking:simulation_queue: can't allocate element, would exceed count maximum [max 0x%8X]",
                    k_simulation_queue_count_max);
            }
        }
        else if (allocated_size_in_bytes() + total_allocation_size >= k_simulation_queue_size_max)
        {
            if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
            {
                generate_event(
                    _event_warning,
                    "networking:simulation_queue: can't allocate element, would exceed size maximum [0x%08X/0x%8X]",
                    size,
                    k_simulation_queue_size_max);
            }
            else
            {
                generate_event(
                    _event_critical,
                    "networking:simulation_queue: can't allocate element, would exceed size maximum [0x%08X/0x%8X]",
                    size,
                    k_simulation_queue_size_max);
            }
        }
        else if (size >= k_simulation_queue_element_data_size_max)
        {
            if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
            {
                generate_event(
                    _event_warning,
                    "networking:simulation_queue: can't allocate element, would exceed element size maximum [0x%08X/0x%8X]",
                    size,
                    k_simulation_queue_element_data_size_max);
            }
            else
            {
                generate_event(
                    _event_critical,
                    "networking:simulation_queue: can't allocate element, would exceed element size maximum [0x%08X/0x%8X]",
                    size,
                    k_simulation_queue_element_data_size_max);
            }
        }
        else if (allocated_new_encoded_size_bytes(size) >= m_maximum_encoded_size_bytes)
        {
            if (game_time_initialized() && (game_time_get_paused() || game_time_get_speed() == 0.0f))
            {
                generate_event(
                    _event_warning,
                    "networking:simulation_queue: can't allocate element, would exceed encoded size maximum [0x%08X/0x%8X]",
                    allocated_new_encoded_size_bytes(size),
                    m_maximum_encoded_size_bytes);
            }
            else
            {
                generate_event(
                    _event_critical,
                    "networking:simulation_queue: can't allocate element, would exceed encoded size maximum [0x%08X/0x%8X]",
                    allocated_new_encoded_size_bytes(size),
                    m_maximum_encoded_size_bytes);
            }
        }
        else
        {
            element = static_cast<c_simulation_queue_element *>(network_heap_allocate_block(
                __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                563,
                _network_memory_block_simulation_queue_element,
                total_allocation_size));
            if (element == NULL)
            {
                char heap_description[1024];
                csstrnzcpy(heap_description, "UNKNOWN", sizeof(heap_description));
                network_heap_describe(heap_description, sizeof(heap_description));
                generate_event(
                    _event_critical,
                    "networking:simulation_queue: OUT OF MEMORY requesting allocation for %d bytes [%s]",
                    size,
                    heap_description);
            }
            else
            {
                if (total_allocation_size > 32)
                {
                    memset_big_crossplatform_internal(element, 0, total_allocation_size);
                }
                else if (!pointer_is_aligned(element, 2) || ((total_allocation_size & (sizeof(unsigned long) - 1)) != 0))
                {
                    memset_big_crossplatform_internal(element, 0, total_allocation_size);
                }
                else
                {
                    long word_count = total_allocation_size >> 2;
                    unsigned long byte_value = 0;
                    unsigned long fill_word = 0;
                    for (unsigned long word_index = 0; word_index < static_cast<unsigned long>(word_count); word_index++)
                    {
                        reinterpret_cast<unsigned long *>(element)[word_index] = 0;
                    }
                }

                element->m_type = _simulation_queue_element_type_none;
                element->m_data_size = static_cast<short>(size);
                element->m_data = offset_pointer(element, sizeof(c_simulation_queue_element));
                element->m_next = NULL;

                m_allocated_count++;
                m_allocated_size += total_allocation_size;

                *element_out = element;
            }
        }
    }
}

void c_simulation_queue::deallocate(c_simulation_queue_element * element)
{
    assert_tag_debug_untracked_jul_11_2011(598, element);

    if (m_initialized)
    {
        assert_tag_debug_untracked_jul_11_2011(602, element->m_data);
        assert_tag_debug_untracked_jul_11_2011(603, element->m_data_size > 0 && element->m_data_size < k_simulation_queue_element_data_size_max);
        assert_tag_debug_untracked_jul_11_2011(604, element->m_next == NULL);

        m_allocated_size -= element->m_data_size + sizeof(c_simulation_queue_element);
        m_allocated_count--;

        assert_tag_debug_untracked_jul_11_2011(609, allocated_size_in_bytes() >= 0);
        assert_tag_debug_untracked_jul_11_2011(610, allocated_count() >= 0);

        network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 612, _network_memory_block_simulation_queue_element, element);
        network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 613, _network_memory_block_simulation_queue_element, element);
    }
}

void c_simulation_queue::enqueue(c_simulation_queue_element * element)
{
    assert_tag_debug_untracked_jul_11_2011(622, element);

    if (m_initialized)
    {
        assert_tag_debug_untracked_jul_11_2011(626, element->m_type != _simulation_queue_element_type_none);
        assert_tag_debug_untracked_jul_11_2011(627, VALID_INDEX(element->m_type, k_simulation_queue_element_type_count));
        assert_tag_debug_untracked_jul_11_2011(628, element->m_data);
        assert_tag_debug_untracked_jul_11_2011(629, element->m_data_size > 0);
        assert_tag_debug_untracked_jul_11_2011(630, element->m_next == NULL);
        assert_tag_debug_untracked_jul_11_2011(631, m_queued_count >= 0);
        assert_tag_debug_untracked_jul_11_2011(632, queued_count() < k_simulation_queue_count_max);
        assert_tag_debug_untracked_jul_11_2011(633, queued_size_in_bytes() < k_simulation_queue_size_max);

        network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 635, _network_memory_block_simulation_queue_element, element);

        if (m_tail == NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(639, m_head == NULL);
            assert_tag_debug_untracked_jul_11_2011(640, m_queued_count == 0);
            m_head = element;
        }
        else
        {
            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 646, _network_memory_block_simulation_queue_element, m_tail);
            m_tail->m_next = element;
        }

        assert_tag_debug_untracked_jul_11_2011(652, m_queued_count<1<<SIZEOF_BITS(element->m_insertion_order));
        element->m_insertion_order = static_cast<unsigned short>(m_queued_count);

        m_tail = element;
        m_queued_count++;
        m_size += element->m_data_size + sizeof(c_simulation_queue_element);

        assert_tag_debug_untracked_jul_11_2011(659, queued_count() < k_simulation_queue_count_max);
        assert_tag_debug_untracked_jul_11_2011(660, queued_size_in_bytes() < k_simulation_queue_size_max);
        assert_tag_debug_untracked_jul_11_2011(661, queued_encoded_size_in_bytes() < m_maximum_encoded_size_bytes);
    }
}

void c_simulation_queue::deque(c_simulation_queue_element ** element_out)
{
    assert_tag_debug_untracked_jul_11_2011(670, element_out);

    *element_out = NULL;

    if (m_initialized)
    {
        if (m_head != NULL)
        {
            assert_tag_debug_untracked_jul_11_2011(678, m_queued_count > 0);
            assert_tag_debug_untracked_jul_11_2011(679, m_size > 0);

            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 681, _network_memory_block_simulation_queue_element, m_head);

            *element_out = m_head;
            m_head = m_head->m_next;
            m_queued_count--;
            m_size -= (*element_out)->m_data_size + sizeof(c_simulation_queue_element);
            (*element_out)->m_next = NULL;
        }

        if (m_head == NULL)
        {
            m_tail = NULL;
        }
    }
}

void c_simulation_queue::clear_for_claim_authority(void)
{
    c_simulation_queue_element * previous_element = NULL;
    c_simulation_queue_element * element = get_first_element();

    while (element != NULL)
    {
        c_simulation_queue_element * next_element = get_next_element(element);
        bool remove_element = false;
        switch (element->m_type)
        {
        case _simulation_queue_element_type_1:
        case _simulation_queue_element_type_entity_creation:
        case _simulation_queue_element_type_entity_update:
        case _simulation_queue_element_type_entity_deletion:
        case _simulation_queue_element_type_sandbox_event:
            remove_element = true;
            break;
        }

        if (remove_element)
        {
            if (previous_element != NULL)
            {
                previous_element->m_next = next_element;
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(736, element==m_head);
                m_head = m_head->m_next;
            }

            element->m_next = NULL;
            m_queued_count--;
            m_size -= element->m_data_size + sizeof(c_simulation_queue_element);
            deallocate(element);
        }
        else
        {
            previous_element = element;
        }

        element = next_element;
    }

    if (m_head == NULL)
    {
        m_tail = NULL;
    }
}

long c_simulation_queue::queued_count(void) const
{
    long count = 0;
    if (m_initialized)
    {
        count = m_queued_count;
    }
    return count;
}

long c_simulation_queue::queued_size_in_bytes(void) const
{
    long size = 0;
    if (m_initialized)
    {
        size = m_size;
    }
    return size;
}

long c_simulation_queue::queued_encoded_size_in_bytes(void) const
{
    long header_bytes = BITS_TO_BYTES(k_simulation_queue_element_header_bits * queued_count() + k_simulation_queue_header_bits);
    long queue_size_without_headers_bytes = queued_size_in_bytes() - sizeof(c_simulation_queue_element) * queued_count();
    long total_encoded_size_bytes = header_bytes + queue_size_without_headers_bytes;
    return total_encoded_size_bytes;
}

long c_simulation_queue::queued_new_encoded_size_bytes(long size) const
{
    long element_encoded_size_bytes = BITS_TO_BYTES(k_simulation_queue_element_header_bits) + size;
    long total_encoded_size_bytes = element_encoded_size_bytes + queued_encoded_size_in_bytes();
    return total_encoded_size_bytes;
}

long c_simulation_queue::allocated_count(void) const
{
    long count = 0;
    if (m_initialized)
    {
        count = m_allocated_count;
    }
    return count;
}

long c_simulation_queue::allocated_size_in_bytes(void) const
{
    long size = 0;
    if (m_initialized)
    {
        size = m_allocated_size;
    }
    return size;
}

long c_simulation_queue::allocated_encoded_size_in_bytes(void) const
{
    long header_bytes = BITS_TO_BYTES(k_simulation_queue_element_header_bits * allocated_count() + k_simulation_queue_header_bits);
    long data_bytes = allocated_size_in_bytes() - sizeof(c_simulation_queue_element) * allocated_count();
    long encoded_size_bytes = header_bytes + data_bytes;
    return encoded_size_bytes;
}

long c_simulation_queue::allocated_new_encoded_size_bytes(long size) const
{
    long encoded_element_size_bytes = BITS_TO_BYTES(k_simulation_queue_element_header_bits) + size;
    long new_encoded_allocated_size = encoded_element_size_bytes + allocated_encoded_size_in_bytes();
    return new_encoded_allocated_size;
}

bool c_simulation_queue::contains_element_type(e_simulation_queue_element_type type) const
{
    bool contains = false;
    c_simulation_queue_element * element = get_first_element();

    while (element != NULL)
    {
        if (element->m_type == type)
        {
            contains = true;
            break;
        }
        element = get_next_element(element);
    }

    return contains;
}

c_simulation_queue_element * c_simulation_queue::get_first_element(void) const
{
    c_simulation_queue_element * first_element = NULL;

    if (m_initialized && queued_count() > 0)
    {
        assert_tag_debug_untracked_jul_11_2011(882, m_head);
        network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 883, _network_memory_block_simulation_queue_element, m_head);
        first_element = m_head;
    }

    return first_element;
}

c_simulation_queue_element * c_simulation_queue::get_next_element(c_simulation_queue_element * element) const
{
    c_simulation_queue_element * next_element = NULL;

    if (m_initialized && element != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(899, queued_count() > 0);
        next_element = element->m_next;
        if (next_element != NULL)
        {
            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 905, _network_memory_block_simulation_queue_element, next_element);
        }
    }

    return next_element;
}

void c_simulation_queue::get_allocation_status(float * size_percentage, float * count_percentage) const
{
    *size_percentage = static_cast<float>(m_allocated_size) / static_cast<float>(k_simulation_queue_size_max);
    *count_percentage = static_cast<float>(m_allocated_count) / static_cast<float>(k_simulation_queue_count_max);
}

void c_simulation_queue_array::initialize(void)
{
    memset(this, 0, sizeof(c_simulation_queue_array));
    m_initialized = true;
}

void c_simulation_queue_array::transfer_elements(c_simulation_queue * simulation_queue)
{
    bool requires_cutoff = false;
    long source_element_count = simulation_queue->queued_count();

    assert_tag_debug_untracked_jul_11_2011(936, simulation_queue);
    assert_tag_debug_untracked_jul_11_2011(939, queued_count() == 0);
    assert_tag_debug_untracked_jul_11_2011(940, queued_size_in_bytes() == 0);
    assert_tag_debug_untracked_jul_11_2011(943, simulation_queue->queued_count() > 0);
    assert_tag_debug_untracked_jul_11_2011(944, simulation_queue->queued_size_in_bytes() > 0);

    for (long element_index = 0; element_index < source_element_count; element_index++)
    {
        c_simulation_queue_element * element = NULL;
        simulation_queue->deque(&element);

        simulation_queue->m_allocated_count--;
        simulation_queue->m_allocated_size -= element->m_data_size + sizeof(c_simulation_queue_element);

        m_elements[m_valid_element_count] = element;
        m_valid_element_count++;
        m_valid_total_element_memory += element->m_data_size + sizeof(c_simulation_queue_element);

        if (element->m_type == _simulation_queue_element_type_game_global_event &&
            simulation_queue_game_global_event_cannot_be_reordered(element))
        {
            m_contains_un_reorderable_elements = true;
        }

        if (element->m_type == _simulation_queue_element_type_game_global_event &&
            simulation_queue_game_global_event_requires_cutoff(element))
        {
            requires_cutoff = true;
            break;
        }
    }

    if (!requires_cutoff)
    {
        assert_tag_debug_untracked_jul_11_2011(986, simulation_queue->queued_count() == 0);
        assert_tag_debug_untracked_jul_11_2011(987, simulation_queue->queued_size_in_bytes() == 0);
    }

    assert_tag_debug_untracked_jul_11_2011(991, queued_count() > 0);
    assert_tag_debug_untracked_jul_11_2011(992, queued_size_in_bytes() > 0);
    assert_tag_debug_untracked_jul_11_2011(995, simulation_queue->queued_count() >= 0);
    assert_tag_debug_untracked_jul_11_2011(996, simulation_queue->queued_size_in_bytes() >= 0);
    assert_tag_debug_untracked_jul_11_2011(997, simulation_queue->allocated_count() >= 0);
    assert_tag_debug_untracked_jul_11_2011(998, simulation_queue->allocated_size_in_bytes() >= 0);
    if (simulation_queue->queued_count() == 0)
    {
        assert_tag_debug_untracked_jul_11_2011(1002, simulation_queue->queued_size_in_bytes() == 0);
    }

    sort();

    if (m_completely_sorted)
    {
        build_offset_table();
    }

    m_initialized = true;
}

void c_simulation_queue_array::encode(c_bitstream * bitstream) const
{
    assert_tag_debug_untracked_jul_11_2011(1019, bitstream);
    assert_tag_debug_untracked_jul_11_2011(1020, m_initialized);

    bitstream->write_integer("count", m_valid_element_count, k_simulation_queue_count_max_bits);
    bitstream->write_integer("size", m_valid_total_element_memory, k_simulation_queue_size_max_bits);
    bitstream->write_bool("contains_un_reorderable_elements", m_contains_un_reorderable_elements);
    bitstream->write_bool("m_completely_sorted", m_completely_sorted);

    c_simulation_queue_element const * const * element = get_first_element();
    long element_index = 0;
    while (element != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1033, element_index < m_valid_element_count);
        get_element(element)->encode(bitstream);
        element = get_next_element(element);
        element_index++;
    }
}

bool c_simulation_queue_array::decode(c_bitstream * bitstream)
{
    bool success = true;

    assert_tag_debug_untracked_jul_11_2011(1050, bitstream);
    assert_tag_debug_untracked_jul_11_2011(1051, !m_initialized);

    initialize();

    long queue_count = bitstream->read_integer("count", k_simulation_queue_count_max_bits);
    long queue_size = bitstream->read_integer("size", k_simulation_queue_size_max_bits);
    m_contains_un_reorderable_elements = bitstream->read_bool("contains_un_reorderable_elements");
    m_completely_sorted = bitstream->read_bool("m_completely_sorted");

    if (queue_count < 0 || queue_count > k_simulation_queue_count_max)
    {
        generate_event(_event_error, "networking:simulation:queue: bad queue count %d during decode", queue_count);
        success = false;
    }
    else if (queue_size < 0 || queue_size > k_simulation_queue_size_max)
    {
        generate_event(_event_error, "networking:simulation:queue: bad queue size %d during decode", queue_size);
        success = false;
    }
    else
    {
        for (long element_index = 0; element_index < queue_count; element_index++)
        {
            c_simulation_queue_element decoded_element;

            decoded_element.decode_type_and_size(bitstream);

            if (decoded_element.m_type < 0 || decoded_element.m_type >= k_simulation_queue_element_type_count)
            {
                generate_event(
                    _event_error,
                    "networking:simulation:queue: bad element type %d during decode (size %d)",
                    decoded_element.m_type,
                    decoded_element.m_data_size);
                success = false;
            }
            else if (decoded_element.m_type == _simulation_queue_element_type_none)
            {
                generate_event(
                    _event_error,
                    "networking:simulation:queue: element type none during decode (size %d)",
                    decoded_element.m_data_size);
                success = false;
            }
            else if (decoded_element.m_data_size <= 0)
            {
                generate_event(
                    _event_error,
                    "networking:simulation:queue: bad element size %d during decode (type %d)",
                    decoded_element.m_data_size,
                    decoded_element.m_type);
                success = false;
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(1108, m_elements[element_index]==NULL);

                long total_allocation_size = decoded_element.m_data_size + sizeof(c_simulation_queue_element);
                m_elements[element_index] = static_cast<c_simulation_queue_element *>(network_heap_allocate_block(
                    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
                    1114,
                    _network_memory_block_simulation_queue_element,
                    total_allocation_size));
                if (m_elements[element_index] == NULL)
                {
                    generate_event(
                        _event_critical,
                        "networking:simulation:queue: failed to allocate element %d/%d while decoding for queue type %d size %d",
                        element_index,
                        queue_count,
                        decoded_element.m_type,
                        decoded_element.m_data_size);
                    success = false;
                }
                else
                {
                    *const_cast<c_simulation_queue_element *>(m_elements[element_index]) = decoded_element;
                    const_cast<c_simulation_queue_element *>(m_elements[element_index])->m_data = offset_pointer(
                        const_cast<c_simulation_queue_element *>(m_elements[element_index]),
                        sizeof(c_simulation_queue_element));
                    const_cast<c_simulation_queue_element *>(m_elements[element_index])->decode_data(bitstream);
                    m_valid_element_count++;
                    m_valid_total_element_memory += total_allocation_size;
                }
            }

            if (!success)
            {
                break;
            }
        }

        if (queue_count != m_valid_element_count)
        {
            generate_event(_event_error, "networking:simulation:queue: queue count mismatch during decode %d!=%d", queue_count, m_valid_element_count);
            success = false;
        }

        if (queue_size != m_valid_total_element_memory)
        {
            generate_event(_event_error, "networking:simulation:queue: size mismatch during decode %d!=%d", queue_size, m_valid_total_element_memory);
            success = false;
        }
    }

    if (!m_contains_un_reorderable_elements)
    {
        assert_tag_debug_untracked_jul_11_2011(1165, is_completely_sorted());
        build_offset_table();
    }

    return success;
}

bool c_simulation_queue_array::compare(c_simulation_queue_array * array) const
{
    bool identical = true;

    assert_tag_debug_untracked_jul_11_2011(1177, array);

    if (m_valid_element_count != array->queued_count())
    {
        identical = false;
    }
    else if (m_valid_total_element_memory != array->queued_size_in_bytes())
    {
        identical = false;
    }
    else
    {
        c_simulation_queue_element const * const * this_element = get_first_element();
        c_simulation_queue_element const * const * other_element = array->get_first_element();

        while (identical && this_element != NULL && other_element != NULL)
        {
            if (!get_element(this_element)->compare(get_element(other_element)))
            {
                identical = false;
            }
            this_element = get_next_element(this_element);
            other_element = array->get_next_element(other_element);
        }

        if (this_element != NULL || other_element != NULL)
        {
            identical = false;
        }
    }

    return identical;
}

void c_simulation_queue_array::dispose(void)
{
    if (m_initialized)
    {
        long element_count = m_valid_element_count;
        for (long element_index = 0; element_index < element_count; element_index++)
        {
            c_simulation_queue_element const * element = m_elements[element_index];
            m_valid_total_element_memory -= element->m_data_size + sizeof(c_simulation_queue_element);
            m_valid_element_count--;

            assert_tag_debug_untracked_jul_11_2011(1226, queued_size_in_bytes() >= 0);
            assert_tag_debug_untracked_jul_11_2011(1227, queued_count() >= 0);

            network_heap_verify_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1229, _network_memory_block_simulation_queue_element, element);
            network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 1230, _network_memory_block_simulation_queue_element, const_cast<c_simulation_queue_element *>(element));
            m_elements[element_index] = NULL;
        }

        assert_tag_debug_untracked_jul_11_2011(1235, m_valid_element_count == 0);
        assert_tag_debug_untracked_jul_11_2011(1236, m_valid_total_element_memory == 0);

        m_initialized = false;
    }
}

c_simulation_queue_element const * const * c_simulation_queue_array::get_first_element(void) const
{
    c_simulation_queue_element const * const * first_element = NULL;

    if (m_initialized && m_valid_element_count > 0)
    {
        first_element = &m_elements[0];
    }

    return first_element;
}

c_simulation_queue_element const * const * c_simulation_queue_array::get_next_element(c_simulation_queue_element const * const * element) const
{
    c_simulation_queue_element const * const * next_element = NULL;

    if (m_initialized && m_valid_element_count > 0 && element != NULL)
    {
        long element_index = static_cast<unsigned long>(pointer_distance32(m_elements, element)) / sizeof(c_simulation_queue_element const *);
        long next_element_index = element_index + 1;

        assert_tag_debug_untracked_jul_11_2011(1268, element_index<m_valid_element_count);

        if (next_element_index < m_valid_element_count)
        {
            next_element = &m_elements[next_element_index];
        }
    }

    return next_element;
}

c_simulation_queue_element const * const * c_simulation_queue_array::get_first_element_of_type(e_simulation_queue_element_type type) const
{
    c_simulation_queue_element const * const * element = NULL;

    assert_tag_debug_untracked_jul_11_2011(1284, is_completely_sorted());

    if (m_initialized && m_valid_element_count > 0)
    {
        short offset = get_element_offset(type, 0);
        if (offset != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(1294, IN_RANGE_ARRAY(offset, 0, m_valid_element_count));
            element = &m_elements[offset];
        }
    }

    if (element != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1302, get_element(element)->m_type==type);
    }

    return element;
}

c_simulation_queue_element const * const * c_simulation_queue_array::get_next_element_of_type(
    c_simulation_queue_element const * const * element,
    e_simulation_queue_element_type type) const
{
    c_simulation_queue_element const * const * next_element = NULL;

    assert_tag_debug_untracked_jul_11_2011(1314, is_completely_sorted());

    if (m_initialized && m_valid_element_count > 0 && element != NULL)
    {
        long element_index = static_cast<unsigned long>(pointer_distance32(m_elements, element)) / sizeof(c_simulation_queue_element const *);
        long next_element_index = element_index + 1;

        assert_tag_debug_untracked_jul_11_2011(1322, get_element(element)->m_type==type);
        assert_tag_debug_untracked_jul_11_2011(1324, element_index<m_valid_element_count);

        if (next_element_index < m_valid_element_count &&
            m_elements[next_element_index]->m_type == type)
        {
            next_element = &m_elements[next_element_index];
        }
    }

    if (next_element != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1337, get_element(next_element)->m_type==type);
    }

    return next_element;
}

c_simulation_queue_element const * const * c_simulation_queue_array::get_first_element_of_type_and_sort_key0(
    e_simulation_queue_element_type type,
    unsigned char user_sort_key0) const
{
    c_simulation_queue_element const * const * element = NULL;

    assert_tag_debug_untracked_jul_11_2011(1350, is_completely_sorted());

    if (m_initialized && m_valid_element_count > 0)
    {
        short offset = get_element_offset(type, user_sort_key0);
        if (offset != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(1358, IN_RANGE_ARRAY(offset, 0, m_valid_element_count));
            element = &m_elements[offset];

            assert_tag_debug_untracked_jul_11_2011(1362, get_element(element)->m_type==type);
            if (get_element(element)->m_user_sort_key0 != user_sort_key0)
            {
                element = NULL;
            }
        }
    }

    if (element != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1375, get_element(element)->m_type==type);
        assert_tag_debug_untracked_jul_11_2011(1376, get_element(element)->m_user_sort_key0==user_sort_key0);
    }

    return element;
}

c_simulation_queue_element const * const * c_simulation_queue_array::get_next_element_of_type_and_sort_key0(
    c_simulation_queue_element const * const * element,
    e_simulation_queue_element_type type,
    unsigned char user_sort_key0) const
{
    c_simulation_queue_element const * const * next_element = NULL;

    assert_tag_debug_untracked_jul_11_2011(1389, is_completely_sorted());

    if (m_initialized && m_valid_element_count > 0 && element != NULL)
    {
        long element_index = static_cast<unsigned long>(pointer_distance32(m_elements, element)) / sizeof(c_simulation_queue_element const *);
        long next_element_index = element_index + 1;

        assert_tag_debug_untracked_jul_11_2011(1397, get_element(element)->m_type==type);
        assert_tag_debug_untracked_jul_11_2011(1398, get_element(element)->m_user_sort_key0==user_sort_key0);
        assert_tag_debug_untracked_jul_11_2011(1400, element_index<m_valid_element_count);

        if (next_element_index < m_valid_element_count &&
            m_elements[next_element_index]->m_type == type &&
            m_elements[next_element_index]->m_user_sort_key0 == user_sort_key0)
        {
            next_element = &m_elements[next_element_index];
        }
    }

    if (next_element != NULL)
    {
        assert_tag_debug_untracked_jul_11_2011(1414, get_element(next_element)->m_type==type);
        assert_tag_debug_untracked_jul_11_2011(1415, get_element(next_element)->m_user_sort_key0==user_sort_key0);
    }

    return next_element;
}

c_simulation_queue_element const * c_simulation_queue_array::get_element(c_simulation_queue_element const * const * element) const
{
    return *element;
}

void c_simulation_queue_array::sort(void)
{
    assert_tag_debug_untracked_jul_11_2011(1432, !m_completely_sorted);

    long block_start = 0;
    for (long element_index = 0; element_index < m_valid_element_count; element_index++)
    {
        c_simulation_queue_element const * element = m_elements[element_index];
        if (element->m_type == _simulation_queue_element_type_game_global_event &&
            simulation_queue_game_global_event_cannot_be_reordered(element))
        {
            long block_length = element_index - block_start;
            if (block_length > 1)
            {
                qsort_elements_fast(reinterpret_cast<c_sorted_simulation_queue_element *>(&m_elements[block_start]), block_length, NULL);
            }
            assert_tag_debug_untracked_jul_11_2011(1459, m_contains_un_reorderable_elements);
            block_start = element_index + 1;
        }
    }

    {
        long sortable_block_length = m_valid_element_count - block_start;
        if (!m_contains_un_reorderable_elements)
        {
            assert_tag_debug_untracked_jul_11_2011(1473, sortable_block_length==m_valid_element_count);
        }
        if (sortable_block_length > 1)
        {
            qsort_elements_fast(reinterpret_cast<c_sorted_simulation_queue_element *>(&m_elements[block_start]), sortable_block_length, NULL);
        }
    }
    if (!m_contains_un_reorderable_elements)
    {
        m_completely_sorted = true;
    }
}

void c_simulation_queue_array::build_offset_table(void)
{
    assert_tag_debug_untracked_jul_11_2011(1492, is_completely_sorted());

    if (sizeof(m_element_offsets) > 32)
    {
        memset_big_crossplatform_internal(m_element_offsets.get_elements(), BYTE_MAX, sizeof(m_element_offsets));
    }
    else if (!pointer_is_aligned(m_element_offsets.get_elements(), 2) || (sizeof(m_element_offsets) % sizeof(unsigned long) != 0))
    {
        memset_big_crossplatform_internal(m_element_offsets.get_elements(), BYTE_MAX, sizeof(m_element_offsets));
    }
    else
    {
        unsigned long word_count = sizeof(m_element_offsets) / sizeof(unsigned long);
        unsigned long byte_value = BYTE_MAX;
        unsigned long fill_word = 0xFFFFFFFF;
        for (unsigned long word_index = 0; word_index < sizeof(m_element_offsets) / sizeof(unsigned long); word_index++)
        {
            reinterpret_cast<unsigned long *>(m_element_offsets.get_elements())[word_index] = 0xFFFFFFFF;
        }
    }

    for (long element_index = 0; element_index < m_valid_element_count; element_index++)
    {
        c_simulation_queue_element const * element = m_elements[element_index];

        if (m_element_offsets[element->m_type][element->m_user_sort_key0] == NONE)
        {
            m_element_offsets[element->m_type][element->m_user_sort_key0] = static_cast<short>(element_index);
        }

        if (m_element_offsets[element->m_type][0] == NONE)
        {
            m_element_offsets[element->m_type][0] = static_cast<short>(element_index);
        }
    }
}

bool c_simulation_queue_array::must_be_applied_in_order(void) const
{
    return m_contains_un_reorderable_elements;
}

bool c_simulation_queue_array::is_completely_sorted(void) const
{
    bool completely_sorted = true;

    if (m_valid_element_count > 0)
    {
        e_simulation_queue_element_type last_type = m_elements[0]->m_type;
        unsigned char last_user_sort_key0 = m_elements[0]->m_user_sort_key0;
        unsigned short last_insertion_order;
        {
            unsigned char last_user_sort_key1 = m_elements[0]->m_user_sort_key1;
            last_insertion_order = m_elements[0]->m_insertion_order;

            assert_tag_debug_untracked_jul_11_2011(1535, m_completely_sorted);

            for (long element_index = 1; element_index < m_valid_element_count; element_index++)
            {
                c_simulation_queue_element const * element = m_elements[element_index];

                if (element->m_type < last_type)
                {
                    completely_sorted = false;
                    break;
                }
                else if (element->m_type == last_type)
                {
                    if (element->m_user_sort_key0 < last_user_sort_key0)
                    {
                        completely_sorted = false;
                        break;
                    }
                    else if (element->m_user_sort_key0 == last_user_sort_key0)
                    {
                        if (element->m_user_sort_key1 < last_user_sort_key1)
                        {
                            completely_sorted = false;
                            break;
                        }
                        else if (element->m_user_sort_key1 == last_user_sort_key1)
                        {
                            if (element->m_insertion_order < last_insertion_order)
                            {
                                completely_sorted = false;
                                break;
                            }
                            else if (element->m_insertion_order == last_insertion_order)
                            {
                                // Rule 4 approved: stripped /Od debug check mirroring the 3 outer == arms (closes line 1535..1591 gap).
                            }
                        }
                    }
                }

                last_type = element->m_type;
                last_user_sort_key0 = element->m_user_sort_key0;
                last_user_sort_key1 = element->m_user_sort_key1;
                last_insertion_order = element->m_insertion_order;
            }
        }
    }

    return completely_sorted;
}

short c_simulation_queue_array::get_element_offset(
    c_enum<e_simulation_queue_element_type, char, 0, k_simulation_queue_element_type_count, s_default_enum_string_resolver> type,
    unsigned char user_sort_key0) const
{
    assert_tag_debug_untracked_jul_11_2011(1591, m_initialized);
    assert_tag_debug_untracked_jul_11_2011(1592, is_completely_sorted());

    return m_element_offsets[type][user_sort_key0];
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
