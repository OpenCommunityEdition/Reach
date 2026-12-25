#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_entity_encoding.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_entity_encoding.h"

#include <string.h>

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\memory\base\base_memory_windows.h"
#include "foundation\baselib\memory\platform\platform_memory.h"
#include "networkinglib\simulation_profiler.h"
#include "omaha\cseries\cseries.h"
#include "omaha\memory\bitstream.h"
#include "omaha\simulation\simulation_type_collection.h"

#define csmemcpy_fast(dest, src, size) \
    do { \
        assert_tag_debug_untracked_jul_11_2011(__LINE__, ((size)&MASK(2)) == 0); \
        if ((size) > 100) { \
            memcpy_big_crossplatform_internal(dest, src, size); \
        } else { \
            assert_tag_debug_untracked_jul_11_2011(__LINE__, pointer_is_aligned(dest, 2)); \
            assert_tag_debug_untracked_jul_11_2011(__LINE__, pointer_is_aligned(src, 2)); \
            if (!pointer_is_aligned(dest, 2) || !pointer_is_aligned(src, 2) || (((size)&MASK(2)) != 0)) { \
                do { \
                    static volatile long x_event_category_index = -1; \
                    s_event_properties properties = { _event_error, 0, x_event_category_index }; \
                    if (event_query(&properties)) { \
                        long event_id = event_process(&properties, "memory: memcpy_fast (or a variant) has been called with at least one unaligned parameter (%s, %d, 0x%x, 0x%x, 0x%x).  Falling back on memcpy.", __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, __LINE__, dest, src, size); \
                        if (properties.category_index == -1) { \
                            event_store_category(event_id, &x_event_category_index); \
                        } \
                    } \
                } while (0); \
                if ((size) > 100) { \
                    memcpy_big_crossplatform_internal(dest, src, size); \
                } else { \
                    memcpy(dest, src, size); \
                } \
                break; \
            } \
            { \
                unsigned long const dword_count = (size) >> 2; \
                for (unsigned long dword_index = 0; dword_index < dword_count; dword_index++) { \
                    ((unsigned long *)(dest))[dword_index] = ((unsigned long const *)(src))[dword_index]; \
                } \
            } \
        } \
    } while (0)

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

bool c_entity_update_encode_helper::start_encoding_update_simpler(
    c_bitstream * bitstream,
    long required_leave_space_bits,
    long user_reserved_bits,
    long update_component_first_index,
    long update_component_count,
    t_simulation_entity_update_mask update_mask,
    long component_block_delimiter)
{
    long const component_block_delimiters[] = { component_block_delimiter };
    return start_encoding_update(bitstream, required_leave_space_bits, user_reserved_bits, update_component_first_index, update_component_count, update_mask, component_block_delimiters, NUMBEROF(component_block_delimiters));
}

bool c_entity_update_encode_helper::start_encoding_update_simplest(
    c_bitstream * bitstream,
    long required_leave_space_bits,
    long user_reserved_bits,
    long update_component_first_index,
    long update_component_count,
    t_simulation_entity_update_mask update_mask)
{
    return start_encoding_update(bitstream, required_leave_space_bits, user_reserved_bits, update_component_first_index, update_component_count, update_mask, NULL, 0);
}

void c_entity_update_encode_helper::finish_encoding_update(t_simulation_entity_update_mask * update_mask_written)
{
    assert_tag_debug_untracked_jul_11_2011(52, m_bitstream!=NULL);
    assert_tag_debug_untracked_jul_11_2011(53, m_current_update_component_index==NONE);
    assert_tag_debug_untracked_jul_11_2011(54, m_able_to_write_update);
    assert_tag_debug_untracked_jul_11_2011(56, update_mask_written);
    assert_tag_debug_untracked_jul_11_2011(59, m_current_leave_space_bits>=m_required_leave_space_bits);
    assert_tag_debug_untracked_jul_11_2011(60, m_bitstream->get_space_left_in_bits()>=m_current_leave_space_bits);
    assert_tag_debug_untracked_jul_11_2011(64, (m_update_written_mask|m_update_skipped_mask|m_update_cancelled_mask|m_update_overflowed_mask)==m_update_mask);
    assert_tag_debug_untracked_jul_11_2011(68, (*update_mask_written & m_update_written_mask).is_clear());
    assert_tag_debug_untracked_jul_11_2011(69, !update_mask_written->test_range(m_update_component_first_index, m_update_component_first_index+m_update_component_count-1));
    *update_mask_written |= m_update_written_mask;
    m_bitstream = NULL;
}

void c_entity_update_encode_helper::notify_of_bits_written_outside_of_components(long bits_written)
{
    assert_tag_debug_untracked_jul_11_2011(82, m_current_update_component_index==NONE);
    assert_tag_debug_untracked_jul_11_2011(83, m_user_reserved_bits>=bits_written);
    m_current_leave_space_bits -= bits_written;
    m_user_reserved_bits -= bits_written;
}

void c_entity_update_encode_helper::cancel_component(void)
{
    assert_tag_debug_untracked_jul_11_2011(96, m_bitstream!=NULL);
    assert_tag_debug_untracked_jul_11_2011(97, m_current_update_component_index>=m_update_component_first_index);
    assert_tag_debug_untracked_jul_11_2011(98, m_current_update_component_index<m_update_component_first_index+m_update_component_count);
    assert_tag_debug_untracked_jul_11_2011(101, m_update_written_mask.test(m_current_update_component_index));
    assert_tag_debug_untracked_jul_11_2011(102, !m_update_cancelled_mask.test(m_current_update_component_index));
    m_update_cancelled_mask.set(m_current_update_component_index, true);
}

void c_entity_update_encode_helper::handle_component_block_delimiter(long update_component_index)
{
    t_simulation_entity_update_mask component_block_update_mask;
    long component_count_in_block;

    assert_tag_debug_untracked_jul_11_2011(115, m_component_block_delimiters_count>0);
    assert_tag_debug_untracked_jul_11_2011(116, m_update_component_next_frequency_shift_index<m_component_block_delimiters_count);
    assert_tag_debug_untracked_jul_11_2011(117, update_component_index==m_component_block_delimiters[m_update_component_next_frequency_shift_index]);

    component_block_update_mask = m_update_mask;
    if (m_component_block_delimiters[m_update_component_next_frequency_shift_index] > m_update_component_first_index)
    {
        component_block_update_mask.set_range(m_update_component_first_index, m_component_block_delimiters[m_update_component_next_frequency_shift_index] - 1, false);
    }

    if (m_update_component_next_frequency_shift_index < m_component_block_delimiters_count - 1)
    {
        component_block_update_mask.set_range(m_component_block_delimiters[m_update_component_next_frequency_shift_index + 1], m_update_component_first_index + m_update_component_count - 1, false);
        component_count_in_block = m_component_block_delimiters[m_update_component_next_frequency_shift_index + 1] - m_component_block_delimiters[m_update_component_next_frequency_shift_index];
    }
    else
    {
        component_count_in_block = m_update_component_count - (m_component_block_delimiters[m_update_component_next_frequency_shift_index] - m_update_component_first_index);
    }

    if (component_block_update_mask.is_clear())
    {
        m_skipping_component_block = true;
    }
    else
    {
        long new_leave_space_bits = m_current_leave_space_bits + component_count_in_block;
        if (m_bitstream->get_space_left_in_bits() < new_leave_space_bits)
        {
            m_skipping_component_block = true;
        }
        else
        {
            m_skipping_component_block = false;
            m_current_leave_space_bits = new_leave_space_bits;
        }
    }

    m_bitstream->write_bool("any-block-update-bits-set", !m_skipping_component_block);
    m_current_leave_space_bits--;
    m_update_component_next_frequency_shift_index++;
}

bool c_entity_update_encode_helper::start_component_not_skipping_block(long update_component_index, char const * update_component_name)
{
    bool result = false;
    bool component_written = m_update_mask.test(update_component_index);

    m_current_update_component_name = update_component_name;
    assert_tag_debug_untracked_jul_11_2011(175, !m_update_considered_mask.test(m_current_update_component_index));
    m_update_considered_mask.set(update_component_index, true);

    if (component_written)
    {
        m_bitstream->push_position();
        m_update_written_mask.set(update_component_index, true);
        result = true;
    }

    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, BYTE_MAX);
    m_bitstream->write_bool(m_current_update_component_name, component_written);
    simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, static_cast<unsigned char>(update_component_index));

    return result;
}

void c_entity_update_encode_helper::finish_component_not_skipping_block(void)
{
    bool component_rolled_back = false;

    assert_tag_debug_untracked_jul_11_2011(207, m_current_update_component_name);
    if (m_update_written_mask.test(m_current_update_component_index))
    {
        bool roll_back_component = false;
        if (m_update_cancelled_mask.test(m_current_update_component_index))
        {
            roll_back_component = true;
        }
        else if (m_bitstream->get_space_left_in_bits() < m_current_leave_space_bits)
        {
            m_update_overflowed_mask.set(m_current_update_component_index, true);
            roll_back_component = true;
        }

        if (roll_back_component)
        {
            m_update_written_mask.set(m_current_update_component_index, false);
            component_rolled_back = true;
            m_bitstream->pop_position(true);
        }
        else
        {
            m_bitstream->pop_position(false);
        }
    }

    if (component_rolled_back)
    {
        simulation_profiler_recorder_record_set_attribute(_simulation_profiler_attribute_2, BYTE_MAX);
        m_bitstream->write_bool(m_current_update_component_name, false);
    }

    m_current_leave_space_bits--;
    assert_tag_debug_untracked_jul_11_2011(258, m_current_leave_space_bits>=m_required_leave_space_bits);
}

void c_entity_update_decode_helper::start_decoding_update(
    c_bitstream * bitstream,
    long update_component_first_index,
    long update_component_count,
    long const * component_block_delimiters,
    long component_block_delimiters_count)
{
    assert_tag_debug_untracked_jul_11_2011(268, bitstream);
    assert_tag_debug_untracked_jul_11_2011(269, update_component_first_index>=0);
    assert_tag_debug_untracked_jul_11_2011(270, update_component_count>0);
    assert_tag_debug_untracked_jul_11_2011(271, update_component_first_index+update_component_count<=k_simulation_entity_maximum_update_flag_count);
    assert_tag_debug_untracked_jul_11_2011(273, m_bitstream==NULL);

    m_bitstream = bitstream;
    m_component_block_delimiters_count = 0;
    if (component_block_delimiters != NULL)
    {
        m_component_block_delimiters_count = component_block_delimiters_count;
        assert_tag_debug_untracked_jul_11_2011(285, m_component_block_delimiters_count<=10);
        m_component_block_delimiters_count = PIN(m_component_block_delimiters_count, 0, k_simulation_entity_maximum_component_block_delimiters);
        if (m_component_block_delimiters_count > 0)
        {
#line 293
            csmemcpy_fast(m_component_block_delimiters, component_block_delimiters, sizeof(long)*m_component_block_delimiters_count);
            for (long frequency_shift_index_index = 1; frequency_shift_index_index < m_component_block_delimiters_count; frequency_shift_index_index++)
            {
                assert_tag_debug_untracked_jul_11_2011(302, m_component_block_delimiters[frequency_shift_index_index]> m_component_block_delimiters[frequency_shift_index_index-1]);
            }
        }
    }

    m_update_component_next_frequency_shift_index = 0;
    m_update_component_first_index = update_component_first_index;
    m_skipping_component_block = false;
    m_update_component_count = update_component_count;
    m_update_mask_read.clear();
    m_last_update_component_index = NONE;
}

void c_entity_update_decode_helper::start_decoding_update_simpler(
    c_bitstream * bitstream,
    long update_component_first_index,
    long update_component_count,
    long component_block_delimiter)
{
    long const component_block_delimiters[] = { component_block_delimiter };
    start_decoding_update(bitstream, update_component_first_index, update_component_count, component_block_delimiters, NUMBEROF(component_block_delimiters));
}

void c_entity_update_decode_helper::start_decoding_update_simplest(
    c_bitstream * bitstream,
    long update_component_first_index,
    long update_component_count)
{
    start_decoding_update(bitstream, update_component_first_index, update_component_count, NULL, 0);
}

void c_entity_update_decode_helper::finish_decoding_update(t_simulation_entity_update_mask * update_mask_read)
{
    assert_tag_debug_untracked_jul_11_2011(341, m_bitstream!=NULL);
    assert_tag_debug_untracked_jul_11_2011(342, update_mask_read);
    *update_mask_read |= m_update_mask_read;
    m_bitstream = NULL;
}

void c_entity_update_decode_helper::skip_component(long update_component_index)
{
    read_validate_and_setup(update_component_index);
    read_handle_block_delimiters(update_component_index);
}

t_simulation_entity_update_mask c_entity_update_decode_helper::get_current_update_mask_read(void)
{
    assert_tag_debug_untracked_jul_11_2011(361, m_bitstream!=NULL);
    return m_update_mask_read;
}

/* ---------- private code */
