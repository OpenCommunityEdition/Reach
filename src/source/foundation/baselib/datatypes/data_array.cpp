#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\datatypes\\data_array.cpp"

/* ---------- headers */

#include "foundation\baselib\datatypes\data_array.h"
#include "foundation\baselib\datatypes\data_array_internal.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

/* ---------- public code */

s_data_array * data_new(
    char const * name,
    long maximum_count,
    unsigned int size,
    long alignment_bits,
    char const * file,
    long line,
    c_allocation_interface * allocation)
{
    unsigned int allocation_size = data_allocation_size(maximum_count, size, alignment_bits);
    s_data_array * data = static_cast<s_data_array *>(
        allocation->allocate(allocation_size, file, line, "data", NULL, name));
    if (data != NULL)
    {
        data_initialize(data, name, maximum_count, size, alignment_bits, allocation);
        DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_protection_bit, true);
    }
    return data;
}

s_data_array * data_new_disconnected(
    char const * name,
    long maximum_count,
    unsigned int size,
    long alignment_bits,
    char const * file,
    long line,
    c_allocation_interface * allocation)
{
    unsigned int allocation_size = sizeof(s_data_array_internal) + BIT_VECTOR_SIZE_IN_BYTES(maximum_count);
    s_data_array * data = static_cast<s_data_array *>(
        allocation->allocate(allocation_size, file, line, "data", NULL, name));
    if (data != NULL)
    {
        unsigned long * in_use_bit_vector = static_cast<unsigned long *>(offset_pointer(data, sizeof(s_data_array_internal)));
        data_initialize_disconnected(data, name, maximum_count, size, alignment_bits, allocation, in_use_bit_vector);
    }
    return data;
}

void data_dispose(s_data_array * data, char const * file, long line)
{
    c_allocation_interface * allocation = DATA_ARRAY_INTERNAL(data)->allocation;
    assert_tag_debug_untracked_jul_11_2011(141, allocation!=NULL);
    data_verify(data);
    data_unprotect_all(data);
    DATA_SET_MEMORY(data, 0, sizeof(s_data_array_internal));
    if (allocation != NULL)
    {
        allocation->deallocate(data, file, line);
    }
}

unsigned int data_allocation_size(long maximum_count, unsigned int size, long alignment_bits)
{
    assert_tag_debug_untracked_jul_11_2011(159, maximum_count>=0 && maximum_count<=k_uint16_max);
    assert_tag_debug_untracked_jul_11_2011(160, size>=sizeof(s_datum_header));
    assert_tag_debug_untracked_jul_11_2011(161, alignment_bits>=0);
    assert_tag_debug_untracked_jul_11_2011(162, size==align_address(size, alignment_bits));
    unsigned int alignment_padding = alignment_bits != 0 ? (1u << alignment_bits) - 1u : 0u;
    unsigned int total_size =
        sizeof(s_data_array_internal) +
        (maximum_count * size) +
        alignment_padding +
        BIT_VECTOR_SIZE_IN_BYTES(maximum_count);
    return total_size;
}

void data_initialize(
    s_data_array * data,
    char const * name,
    long maximum_count,
    unsigned int size,
    long alignment_bits,
    c_allocation_interface * allocation)
{
    void * datums = align_pointer(DATA_ARRAY_INTERNAL(data) + 1, alignment_bits);
    unsigned long * in_use_bit_vector = static_cast<unsigned long *>(offset_pointer(datums, maximum_count * size));
    data_initialize_disconnected(data, name, maximum_count, size, alignment_bits, allocation, in_use_bit_vector);
    DATA_ARRAY_INTERNAL(data)->data = datums;
    DATA_ARRAY_INTERNAL(data)->offset_to_data = pointer_distance(data, datums);
    DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit, false);
    DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_can_disconnect_bit, false);
    csmemset(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), 0, BIT_VECTOR_SIZE_IN_BYTES(maximum_count));
    data_update_protection(data);
}

void data_initialize_disconnected(
    s_data_array * data,
    char const * name,
    long maximum_count,
    unsigned int size,
    long alignment_bits,
    c_allocation_interface * allocation,
    unsigned long * in_use_bit_vector)
{
    assert_tag_debug_untracked_jul_11_2011(201, data);
    assert_tag_debug_untracked_jul_11_2011(202, name);
    assert_tag_debug_untracked_jul_11_2011(203, maximum_count>=0 && maximum_count<=k_uint16_max);
    assert_tag_debug_untracked_jul_11_2011(204, size>0);
    assert_tag_debug_untracked_jul_11_2011(205, alignment_bits>=0 && alignment_bits<=k_int8_max);
    assert_tag_debug_untracked_jul_11_2011(206, size==align_address(size, alignment_bits));
    assert_tag_debug_untracked_jul_11_2011(207, allocation);
    assert_tag_debug_untracked_jul_11_2011(208, in_use_bit_vector);
    csmemset(data, 0, sizeof(s_data_array_internal));
    DATA_ARRAY_INTERNAL(data)->name.set(name);
    DATA_ARRAY_INTERNAL(data)->maximum_count = maximum_count;
    DATA_ARRAY_INTERNAL(data)->size = size;
    DATA_ARRAY_INTERNAL(data)->alignment_bits = static_cast<char>(alignment_bits);
    DATA_ARRAY_INTERNAL(data)->signature = k_data_array_signature;
    DATA_ARRAY_INTERNAL(data)->data = NULL;
    DATA_ARRAY_INTERNAL(data)->offset_to_data = 0;
    DATA_ARRAY_INTERNAL(data)->valid = false;
    DATA_ARRAY_INTERNAL(data)->in_use_bit_vector = in_use_bit_vector;
    DATA_ARRAY_INTERNAL(data)->offset_to_bit_vector = pointer_distance(data, in_use_bit_vector);
    DATA_ARRAY_INTERNAL(data)->allocation = allocation;
    DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit, true);
    DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_can_disconnect_bit, true);
    DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_verify_data_pattern_bit, true);
}

void data_connect(s_data_array * data, long maximum_count, void * datums)
{
    long index;
    bool in_use;
    s_datum_header * header;
    vassert_tag_debug_untracked_jul_11_2011(236, TEST_BIT(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit), "TEST_BIT(data->flags, _data_array_disconnected_bit)");
    vassert_tag_debug_untracked_jul_11_2011(237, datums==align_pointer(datums, DATA_ARRAY_INTERNAL(data)->alignment_bits), "datums==align_pointer(datums, data->alignment_bits)");
    vassert_tag_debug_untracked_jul_11_2011(238, DATA_ARRAY_INTERNAL(data)->offset_to_bit_vector!=0, "data->offset_to_bit_vector!=0");
    vassert_tag_debug_untracked_jul_11_2011(239, DATA_ARRAY_INTERNAL(data)->in_use_bit_vector!=0, "data->in_use_bit_vector!=0");
    {
        unsigned int _word_count;
        unsigned long byte_value;
        unsigned long word_value;
        unsigned int word_index;

        DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit, false);
        DATA_ARRAY_INTERNAL(data)->maximum_count = maximum_count;
        DATA_ARRAY_INTERNAL(data)->offset_to_data = pointer_distance(data, datums);
        DATA_ARRAY_INTERNAL(data)->data = datums;
        DATA_ARRAY_INTERNAL(data)->valid = true;
        DATA_ARRAY_INTERNAL(data)->active_count = 0;
        DATA_ARRAY_INTERNAL(data)->actual_count = 0;
        DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index = DATA_ARRAY_INTERNAL(data)->maximum_count;
        DATA_ARRAY_INTERNAL(data)->next_identifier = data_make_first_identifier(data);
        DATA_ARRAY_INTERNAL(data)->isolated_next_identifier = static_cast<short>(~DATA_ARRAY_INTERNAL(data)->next_identifier | 0x8000);
        data_unprotect_all(data);
        for (index = 0; index < DATA_ARRAY_INTERNAL(data)->maximum_count; index++)
        {
            header = static_cast<s_datum_header *>(
                offset_pointer(DATA_ARRAY_GET_DATA(data), index * DATA_ARRAY_INTERNAL(data)->size));
            in_use = header->identifier != 0;
            if (data_should_verify_data_pattern(data) && !in_use)
            {
                if (DATA_ARRAY_INTERNAL(data)->size > 32)
                {
                    memset_big_crossplatform_internal(header, k_free_datum_fill_byte, DATA_ARRAY_INTERNAL(data)->size);
                }
                else if (!pointer_is_aligned(header, 2) || ((DATA_ARRAY_INTERNAL(data)->size & 3) != 0))
                {
                    memset_big_crossplatform_internal(header, k_free_datum_fill_byte, DATA_ARRAY_INTERNAL(data)->size);
                }
                else
                {
                    _word_count = DATA_ARRAY_INTERNAL(data)->size >> 2;
                    // The original fill records the byte and word at stack offsets 92 and 96,
                    // then loads the word as an immediate for each iteration.
                    byte_value = k_free_datum_fill_byte;
                    word_value = k_free_datum_fill_word;
                    for (word_index = 0; word_index < _word_count; word_index++)
                    {
                        reinterpret_cast<unsigned long *>(header)[word_index] = k_free_datum_fill_word;
                    }
                }
                header->identifier = 0;
            }
            DATA_BIT_VECTOR_SET(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), index, in_use);
            if (in_use)
            {
                DATA_ARRAY_INTERNAL(data)->active_count = index + 1;
                DATA_ARRAY_INTERNAL(data)->actual_count++;
            }
            else if (index < DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index)
            {
                DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index = index;
            }
        }
    }
    data_update_protection(data);
}

void data_disconnect(s_data_array * data)
{
    vassert_tag_debug_untracked_jul_11_2011(298, !TEST_BIT(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit), "!TEST_BIT(data->flags, _data_array_disconnected_bit)");
    vassert_tag_debug_untracked_jul_11_2011(299, TEST_BIT(DATA_ARRAY_INTERNAL(data)->flags, _data_array_can_disconnect_bit), "TEST_BIT(data->flags, _data_array_can_disconnect_bit)");
    data_unprotect_all(data);
    DATA_ARRAY_SET_FLAG(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit, true);
    DATA_ARRAY_INTERNAL(data)->data = NULL;
    DATA_ARRAY_INTERNAL(data)->offset_to_data = 0;
    DATA_ARRAY_INTERNAL(data)->valid = false;
}

void data_make_valid(s_data_array * data)
{
    DATA_ARRAY_INTERNAL(data)->valid = true;
    data_delete_all(data);
    data_verify(data);
}

void data_make_invalid(s_data_array * data)
{
    data_verify(data);
    DATA_ARRAY_INTERNAL(data)->valid = false;
}

void data_copy(s_data_array const * source, s_data_array * destination)
{
    unsigned int datum_size = DATA_ARRAY_INTERNAL_CONST(source)->size;
    assert_tag_debug_untracked_jul_11_2011(334, source && destination);
    vassert_tag_debug_untracked_jul_11_2011(335, DATA_ARRAY_INTERNAL_CONST(source)->size==DATA_ARRAY_INTERNAL(destination)->size, "source->size==destination->size");
    vassert_tag_debug_untracked_jul_11_2011(336, DATA_ARRAY_INTERNAL_CONST(source)->maximum_count==DATA_ARRAY_INTERNAL(destination)->maximum_count, "source->maximum_count==destination->maximum_count");
    for (long index = data_next_absolute_index(source, NONE);
        index != NONE;
        index = data_next_absolute_index(source, index))
    {
        s_datum_header * source_datum = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(source), index * DATA_ARRAY_INTERNAL_CONST(source)->size));
        s_datum_header * destination_datum = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(destination), index * DATA_ARRAY_INTERNAL(destination)->size));
        if (!DATUM_IS_FREE(destination_datum))
        {
            datum_delete(destination, BUILD_DATUM_INDEX(destination_datum->identifier, index));
        }
        if (!DATUM_IS_FREE(source_datum))
        {
            datum_new_at_index(destination, BUILD_DATUM_INDEX(source_datum->identifier, index));
            assert_tag_debug_untracked_jul_11_2011(353, destination_datum->identifier==source_datum->identifier);
            csmemcpy(destination_datum, source_datum, datum_size);
        }
    }
}

void data_delete_all(s_data_array * data)
{
    vassert_tag_debug_untracked_jul_11_2011(363, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    vassert_tag_debug_untracked_jul_11_2011(364, DATA_ARRAY_INTERNAL(data)->offset_to_bit_vector, "data->offset_to_bit_vector");
    data_unprotect_all(data);
    DATA_ARRAY_INTERNAL(data)->active_count = 0;
    DATA_ARRAY_INTERNAL(data)->actual_count = 0;
    DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index = 0;
    DATA_ARRAY_INTERNAL(data)->next_identifier = data_make_first_identifier(data);
    DATA_ARRAY_INTERNAL(data)->isolated_next_identifier = static_cast<short>(~DATA_ARRAY_INTERNAL(data)->next_identifier | 0x8000);
    vassert_tag_debug_untracked_jul_11_2011(375, DATA_ARRAY_INTERNAL(data)->next_identifier<0, "data->next_identifier<0");
    vassert_tag_debug_untracked_jul_11_2011(376, DATA_ARRAY_INTERNAL(data)->isolated_next_identifier<0, "data->isolated_next_identifier<0");
    if (data_should_verify_data_pattern(data))
    {
        DATA_SET_MEMORY(DATA_ARRAY_GET_DATA(data), k_free_datum_fill_byte, DATA_ARRAY_INTERNAL(data)->maximum_count * DATA_ARRAY_INTERNAL(data)->size);
    }
    for (long index = 0; index < DATA_ARRAY_INTERNAL(data)->maximum_count; index++)
    {
        static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), index * DATA_ARRAY_INTERNAL(data)->size))->identifier = 0;
    }
    csmemset(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), 0, BIT_VECTOR_SIZE_IN_BYTES(DATA_ARRAY_INTERNAL(data)->maximum_count));
    data_verify(data);
    data_update_protection(data);
}

long datum_new(s_data_array * data)
{
    long index = NONE;
    long absolute_index = NONE;
    vassert_tag_debug_untracked_jul_11_2011(402, !TEST_BIT(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit), "!TEST_BIT(data->flags, _data_array_disconnected_bit)");
    vassert_tag_debug_untracked_jul_11_2011(403, DATA_ARRAY_INTERNAL(data)->offset_to_data!=NULL, "data->offset_to_data!=NULL");
    vassert_tag_debug_untracked_jul_11_2011(404, DATA_ARRAY_INTERNAL(data)->data!=NULL, "data->data!=NULL");
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(407, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    {
        unsigned long * bit_vector = DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data);
        long watermark = DATA_ARRAY_INTERNAL(data)->active_count;
        for (long current_index = DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index; current_index < watermark; current_index++)
        {
            if (!DATA_BIT_VECTOR_TEST(bit_vector, current_index))
            {
                absolute_index = current_index;
                break;
            }
        }
        if (absolute_index == NONE && watermark < DATA_ARRAY_INTERNAL(data)->maximum_count)
        {
            absolute_index = watermark;
        }
    }
    if (absolute_index != NONE)
    {
        s_datum_header * header = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
        DATA_BIT_VECTOR_SET(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), absolute_index, true);
        DATA_ARRAY_INTERNAL(data)->actual_count++;
        DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index = absolute_index + 1;
        if (DATA_ARRAY_INTERNAL(data)->active_count <= absolute_index)
        {
            DATA_ARRAY_INTERNAL(data)->active_count = absolute_index + 1;
            data_update_protection(data);
        }
        assert_tag_debug_untracked_jul_11_2011(445, DATUM_IS_FREE(header));
        datum_initialize(data, header, &DATA_ARRAY_INTERNAL(data)->next_identifier);
        index = BUILD_DATUM_INDEX(header->identifier, absolute_index);
    }
    if (index != NONE)
    {
        void * result = datum_get(data, index);
        (void)result;
    }
    return index;
}

bool datum_available_at_index(s_data_array const * data, long requested_index)
{
    long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(requested_index);
    short identifier = static_cast<short>(DATUM_INDEX_TO_IDENTIFIER(requested_index));
    bool available = false;
    assert_tag_debug_untracked_jul_11_2011(471, identifier!=0);
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(474, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    if (VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL_CONST(data)->maximum_count))
    {
        s_datum_header * header = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL_CONST(data)->size));
        available = DATUM_IS_FREE(header);
    }
    return available;
}

long datum_new_at_index(s_data_array * data, long requested_index)
{
    long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(requested_index);
    short identifier = static_cast<short>(DATUM_INDEX_TO_IDENTIFIER(requested_index));
    long index = NONE;
    assert_tag_debug_untracked_jul_11_2011(497, identifier!=0);
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(500, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    if (VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->maximum_count))
    {
        s_datum_header * header = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
        if (DATUM_IS_FREE(header))
        {
            DATA_BIT_VECTOR_SET(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), absolute_index, true);
            DATA_ARRAY_INTERNAL(data)->actual_count++;
            if (absolute_index >= DATA_ARRAY_INTERNAL(data)->active_count)
            {
                DATA_ARRAY_INTERNAL(data)->active_count = absolute_index + 1;
                data_update_protection(data);
            }
            datum_initialize(data, header, &DATA_ARRAY_INTERNAL(data)->next_identifier);
            header->identifier = identifier;
            index = BUILD_DATUM_INDEX(header->identifier, absolute_index);
        }
    }
    assert_tag_debug_untracked_jul_11_2011(523, index==NONE || index==requested_index);
    return index;
}

long datum_new_at_absolute_index(s_data_array * data, long absolute_index)
{
    long index = NONE;
    assert_tag_debug_untracked_jul_11_2011(536, DATUM_INDEX_TO_ABSOLUTE_INDEX(absolute_index)==absolute_index);
    assert_tag_debug_untracked_jul_11_2011(537, DATUM_INDEX_TO_IDENTIFIER(absolute_index)==0);
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(540, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    if (VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->maximum_count))
    {
        s_datum_header * header = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
        if (DATUM_IS_FREE(header))
        {
            DATA_BIT_VECTOR_SET(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), absolute_index, true);
            DATA_ARRAY_INTERNAL(data)->actual_count++;
            if (absolute_index >= DATA_ARRAY_INTERNAL(data)->active_count)
            {
                DATA_ARRAY_INTERNAL(data)->active_count = absolute_index + 1;
                data_update_protection(data);
            }
            datum_initialize(data, header, &DATA_ARRAY_INTERNAL(data)->next_identifier);
            index = BUILD_DATUM_INDEX(header->identifier, absolute_index);
        }
    }
    assert_tag_debug_untracked_jul_11_2011(561, index==NONE || DATUM_INDEX_TO_ABSOLUTE_INDEX(index)==absolute_index);
    return index;
}

long datum_new_in_range(s_data_array * data, long minimum_index, long count_indices, e_datum_salt salt_type)
{
    long index = NONE;
    long absolute_index = NONE;
    vassert_tag_debug_untracked_jul_11_2011(576, !TEST_BIT(DATA_ARRAY_INTERNAL(data)->flags, _data_array_disconnected_bit), "!TEST_BIT(data->flags, _data_array_disconnected_bit)");
    vassert_tag_debug_untracked_jul_11_2011(577, DATA_ARRAY_INTERNAL(data)->offset_to_data != NULL, "data->offset_to_data != NULL");
    assert_tag_debug_untracked_jul_11_2011(578, VALID_INDEX(salt_type, k_datum_salt_count));
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(581, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    vassert_tag_debug_untracked_jul_11_2011(582, minimum_index+count_indices<=DATA_ARRAY_INTERNAL(data)->maximum_count, "minimum_index+count_indices<=data->maximum_count");
    {
        long maximum_index = minimum_index + count_indices < DATA_ARRAY_INTERNAL(data)->active_count
            ? minimum_index + count_indices
            : DATA_ARRAY_INTERNAL(data)->active_count;
        unsigned long * in_use_bit_vector = DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data);
        long current_index;
        for (current_index = minimum_index; current_index < maximum_index; current_index++)
        {
            if (!DATA_BIT_VECTOR_TEST(in_use_bit_vector, current_index))
            {
                absolute_index = current_index;
                break;
            }
        }
        if (absolute_index == NONE && current_index < minimum_index + count_indices)
        {
            absolute_index = current_index;
        }
    }
    if (absolute_index != NONE)
    {
        s_datum_header * header = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
        DATA_BIT_VECTOR_SET(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), absolute_index, true);
        DATA_ARRAY_INTERNAL(data)->actual_count++;
        if (DATA_ARRAY_INTERNAL(data)->active_count <= absolute_index)
        {
            DATA_ARRAY_INTERNAL(data)->active_count = absolute_index + 1;
            data_update_protection(data);
        }
        assert_tag_debug_untracked_jul_11_2011(619, DATUM_IS_FREE(header));
        datum_initialize(
            data,
            header,
            salt_type == _datum_salt_isolated
                ? &DATA_ARRAY_INTERNAL(data)->isolated_next_identifier
                : &DATA_ARRAY_INTERNAL(data)->next_identifier);
        index = BUILD_DATUM_INDEX(header->identifier, absolute_index);
    }
    if (index != NONE)
    {
        void * result = datum_get(data, index);
        (void)result;
    }
    return index;
}

void datum_clear(void * datum, unsigned int size)
{
    DATA_SET_MEMORY(offset_pointer(datum, sizeof(s_datum_header)), 0, size - sizeof(s_datum_header));
}

void datum_delete(s_data_array * data, long datum_index)
{
    s_datum_header * header = static_cast<s_datum_header *>(datum_get(data, datum_index));
    long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
    if (data_should_verify_data_pattern(data))
    {
        DATA_SET_MEMORY(header, k_free_datum_fill_byte, DATA_ARRAY_INTERNAL(data)->size);
    }
    DATA_BIT_VECTOR_SET(DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data), absolute_index, false);
    header->identifier = 0;
    if (absolute_index < DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index)
    {
        DATA_ARRAY_INTERNAL(data)->first_possibly_free_absolute_index = absolute_index;
    }
    if (absolute_index + 1 == DATA_ARRAY_INTERNAL(data)->active_count)
    {
        do
        {
            header = static_cast<s_datum_header *>(offset_pointer(header, -static_cast<long>(DATA_ARRAY_INTERNAL(data)->size)));
            DATA_ARRAY_INTERNAL(data)->active_count--;
        }
        while (DATA_ARRAY_INTERNAL(data)->active_count > 0 && header->identifier == 0);
        data_update_protection(data);
    }
    DATA_ARRAY_INTERNAL(data)->actual_count--;
}

void * datum_get(s_data_array * data, long datum_index)
{
    long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
    s_datum_header * header = static_cast<s_datum_header *>(
        offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
    assert_tag_debug_untracked_jul_11_2011(693, data);
    vassert_tag_debug_untracked_jul_11_2011(694, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    vassert_tag_debug_untracked_jul_11_2011(
        696,
        datum_index != NONE,
        c_assert_string("tried to access %s index NONE", DATA_ARRAY_INTERNAL(data)->name.get_string()));
    vassert_tag_debug_untracked_jul_11_2011(
        697,
        DATUM_INDEX_TO_IDENTIFIER(datum_index) != 0,
        c_assert_string("tried to access %s using datum_get() with an absolute index #%d", DATA_ARRAY_INTERNAL(data)->name.get_string(), datum_index));
    vassert_tag_debug_untracked_jul_11_2011(
        698,
        VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->active_count),
        c_assert_string("%s index #%d (0x%x) is out of range (%d)", DATA_ARRAY_INTERNAL(data)->name.get_string(), absolute_index, datum_index, DATA_ARRAY_INTERNAL(data)->active_count));
    vassert_tag_debug_untracked_jul_11_2011(
        699,
        header->identifier != 0,
        c_assert_string("%s index #%d (0x%x) is unused", DATA_ARRAY_INTERNAL(data)->name.get_string(), absolute_index, datum_index));
    vassert_tag_debug_untracked_jul_11_2011(
        701,
        header->identifier == DATUM_INDEX_TO_IDENTIFIER(datum_index),
        c_assert_string(
            "%s index #%d (0x%x) is changed, should be 0x%x",
            DATA_ARRAY_INTERNAL(data)->name.get_string(),
            absolute_index,
            datum_index,
            BUILD_DATUM_INDEX(header->identifier, absolute_index)));
    vassert_tag_debug_untracked_jul_11_2011(702, DATA_ARRAY_INTERNAL(data)->alignment_bits==0 || header==align_pointer(header, DATA_ARRAY_INTERNAL(data)->alignment_bits), "data->alignment_bits==0 || header==align_pointer(header, data->alignment_bits)");
    return header;
}

void * datum_get_absolute(s_data_array * data, long absolute_index)
{
    s_datum_header * header = static_cast<s_datum_header *>(
        offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
    assert_tag_debug_untracked_jul_11_2011(783, data);
    vassert_tag_debug_untracked_jul_11_2011(784, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    vassert_tag_debug_untracked_jul_11_2011(
        786,
        absolute_index != NONE,
        c_assert_string("tried to access %s index NONE", DATA_ARRAY_INTERNAL(data)->name.get_string()));
    vassert_tag_debug_untracked_jul_11_2011(
        787,
        DATUM_INDEX_TO_IDENTIFIER(absolute_index) == 0,
        c_assert_string("tried to access %s using datum_get_absolute() with a non absolute index #%d", DATA_ARRAY_INTERNAL(data)->name.get_string(), absolute_index));
    vassert_tag_debug_untracked_jul_11_2011(
        788,
        VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->active_count),
        c_assert_string("%s absolute index #%d is out of range (%d)", DATA_ARRAY_INTERNAL(data)->name.get_string(), absolute_index, DATA_ARRAY_INTERNAL(data)->active_count));
    vassert_tag_debug_untracked_jul_11_2011(
        789,
        header->identifier != 0,
        c_assert_string("%s absolute index #%d is unused", DATA_ARRAY_INTERNAL(data)->name.get_string(), absolute_index));
    vassert_tag_debug_untracked_jul_11_2011(790, DATA_ARRAY_INTERNAL(data)->alignment_bits==0 || header==align_pointer(header, DATA_ARRAY_INTERNAL(data)->alignment_bits), "data->alignment_bits==0 || header==align_pointer(header, data->alignment_bits)");
    return header;
}

void * datum_try_and_get(s_data_array * data, long datum_index)
{
    void * result = NULL;
    assert_tag_debug_untracked_jul_11_2011(803, data);
    vassert_tag_debug_untracked_jul_11_2011(804, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    if (datum_index != NONE)
    {
        long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
        short identifier = static_cast<short>(DATUM_INDEX_TO_IDENTIFIER(datum_index));
        vassert_tag_debug_untracked_jul_11_2011(
            811,
            identifier != 0,
            c_assert_string("tried to access %s using datum_try_and_get() with an absolute index #%d", DATA_ARRAY_INTERNAL(data)->name.get_string(), datum_index));
        vassert_tag_debug_untracked_jul_11_2011(
            813,
            VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->maximum_count),
            c_assert_string("tried to access %s using datum_try_and_get() with an index 0x%08X outside maximum range [0, %d)", DATA_ARRAY_INTERNAL(data)->name.get_string(), datum_index, DATA_ARRAY_INTERNAL(data)->maximum_count));
        if (absolute_index < DATA_ARRAY_INTERNAL(data)->active_count)
        {
            s_datum_header * header = static_cast<s_datum_header *>(
                offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
            if (header->identifier != 0 && header->identifier == identifier)
            {
                result = header;
            }
        }
    }
    vassert_tag_debug_untracked_jul_11_2011(827, result==align_pointer(result, DATA_ARRAY_INTERNAL(data)->alignment_bits), "result==align_pointer(result, data->alignment_bits)");
    return result;
}

void * datum_try_and_get_unsafe(s_data_array * data, long datum_index)
{
    void * result = NULL;
    assert_tag_debug_untracked_jul_11_2011(842, data);
    vassert_tag_debug_untracked_jul_11_2011(843, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    if (datum_index != NONE)
    {
        long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index);
        short identifier = static_cast<short>(DATUM_INDEX_TO_IDENTIFIER(datum_index));
        if (VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->active_count))
        {
            s_datum_header * header = static_cast<s_datum_header *>(
                offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
            if (header->identifier != 0 && header->identifier == identifier)
            {
                result = header;
            }
        }
    }
    vassert_tag_debug_untracked_jul_11_2011(862, result==align_pointer(result, DATA_ARRAY_INTERNAL(data)->alignment_bits), "result==align_pointer(result, data->alignment_bits)");
    return result;
}

void * datum_try_and_get_absolute(s_data_array * data, long absolute_index)
{
    void * result = NULL;
    assert_tag_debug_untracked_jul_11_2011(873, data);
    vassert_tag_debug_untracked_jul_11_2011(874, DATA_ARRAY_INTERNAL(data)->valid, "data->valid");
    if (absolute_index != NONE)
    {
        vassert_tag_debug_untracked_jul_11_2011(
            879,
            DATUM_INDEX_TO_IDENTIFIER(absolute_index) == 0,
            c_assert_string(
                "tried to access %s using datum_try_and_get_absolute() with a non absolute index #%d (0x%x)",
                DATA_ARRAY_INTERNAL(data)->name.get_string(),
                DATUM_INDEX_TO_ABSOLUTE_INDEX(absolute_index),
                absolute_index));
        vassert_tag_debug_untracked_jul_11_2011(
            881,
            VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->maximum_count),
            c_assert_string(
                "tried to access %s using datum_try_and_get_absolute() with an absolute index 0x%04X outside maximum range [0, %d)",
                DATA_ARRAY_INTERNAL(data)->name.get_string(),
                absolute_index,
                DATA_ARRAY_INTERNAL(data)->maximum_count));
        if (VALID_INDEX(absolute_index, DATA_ARRAY_INTERNAL(data)->active_count))
        {
            s_datum_header * header = static_cast<s_datum_header *>(
                offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL(data)->size));
            if (header->identifier != 0)
            {
                result = header;
            }
        }
    }
    vassert_tag_debug_untracked_jul_11_2011(894, result==align_pointer(result, DATA_ARRAY_INTERNAL(data)->alignment_bits), "result==align_pointer(result, data->alignment_bits)");
    return result;
}

long datum_absolute_index_to_index(s_data_array const * data, long absolute_index)
{
    long index = NONE;
    if (absolute_index != NONE)
    {
        s_datum_header * header = static_cast<s_datum_header *>(
            datum_get_absolute(const_cast<s_data_array *>(data), absolute_index));
        index = BUILD_DATUM_INDEX(header->identifier, absolute_index);
    }
    return index;
}

void data_iterator_begin(s_data_iterator * iterator, s_data_array const * data)
{
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(920, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    iterator->data = data;
    iterator->absolute_index = NONE;
    iterator->index = NONE;
    iterator->signature = reinterpret_cast<unsigned long>(data) ^ k_data_iterator_signature;
}

void const * data_iterator_next(s_data_iterator * iterator)
{
    s_data_array_internal const * data = reinterpret_cast<s_data_array_internal const *>(iterator->data);
    assert_tag_debug_untracked_jul_11_2011(938, data);
    assert_tag_debug_untracked_jul_11_2011(939, data->valid);
    vassert_tag_debug_untracked_jul_11_2011(
        943,
        iterator->signature == (reinterpret_cast<unsigned long>(data) ^ k_data_iterator_signature),
        "uninitialized iterator passed to iterator_next()");
    data_verify(reinterpret_cast<s_data_array const *>(data));
    long absolute_index = data_next_absolute_index(reinterpret_cast<s_data_array const *>(data), iterator->absolute_index + 1);
    void const * result;
    if (absolute_index != NONE)
    {
        s_datum_header * header = static_cast<s_datum_header *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * data->size));
        iterator->absolute_index = absolute_index;
        iterator->index = BUILD_DATUM_INDEX(header->identifier, absolute_index);
        result = header;
    }
    else
    {
        iterator->absolute_index = iterator->data->maximum_count;
        iterator->index = NONE;
        result = NULL;
    }
    assert_tag_debug_untracked_jul_11_2011(964, (result==NULL && iterator->index==NONE) || (result!=NULL && iterator->index!=NONE));
    return result;
}

long data_next_index(s_data_array const * data, long datum_index)
{
    long absolute_index = DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index + 1);
    long next_absolute_index = data_next_absolute_index(data, absolute_index);
    return datum_absolute_index_to_index(data, next_absolute_index);
}

long data_last_index(s_data_array const * data)
{
    long index = NONE;
    vassert_tag_debug_untracked_jul_11_2011(986, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    long test;
    while ((test = data_next_index(data, index)) != NONE)
    {
        index = test;
    }
    return index;
}

long data_previous_index(s_data_array const * data, long datum_index)
{
    long prev_index = NONE;
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(1004, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    long absolute_index = datum_index == NONE
        ? DATA_ARRAY_INTERNAL_CONST(data)->active_count - 1
        : DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index) - 1;
    if (absolute_index >= 0 && absolute_index < DATA_ARRAY_INTERNAL_CONST(data)->active_count)
    {
        s_datum_header const * header = static_cast<s_datum_header const *>(
            offset_pointer(DATA_ARRAY_GET_DATA(data), absolute_index * DATA_ARRAY_INTERNAL_CONST(data)->size));
        do
        {
            if (header->identifier != 0)
            {
                prev_index = BUILD_DATUM_INDEX(header->identifier, absolute_index);
                break;
            }
            header = static_cast<s_datum_header const *>(offset_pointer(header, -static_cast<long>(DATA_ARRAY_INTERNAL_CONST(data)->size)));
        }
        while (absolute_index-- >= 0);
    }
    return prev_index;
}

void data_verify(s_data_array const * data)
{
    assert_tag_debug_untracked_jul_11_2011(1032, data);
    if (DATA_ARRAY_INTERNAL_CONST(data)->signature == k_data_array_signature &&
        DATA_ARRAY_INTERNAL_CONST(data)->maximum_count >= 0 &&
        DATA_ARRAY_INTERNAL_CONST(data)->active_count >= 0 &&
        DATA_ARRAY_INTERNAL_CONST(data)->active_count <= DATA_ARRAY_INTERNAL_CONST(data)->maximum_count &&
        DATA_ARRAY_INTERNAL_CONST(data)->first_possibly_free_absolute_index >= 0 &&
        DATA_ARRAY_INTERNAL_CONST(data)->first_possibly_free_absolute_index <= DATA_ARRAY_INTERNAL_CONST(data)->maximum_count &&
        DATA_ARRAY_INTERNAL_CONST(data)->actual_count >= 0 &&
        DATA_ARRAY_INTERNAL_CONST(data)->actual_count <= DATA_ARRAY_INTERNAL_CONST(data)->active_count &&
        (TEST_BIT(DATA_ARRAY_INTERNAL_CONST(data)->flags, _data_array_disconnected_bit) || DATA_ARRAY_INTERNAL_CONST(data)->offset_to_data != 0) &&
        DATA_ARRAY_INTERNAL_CONST(data)->offset_to_bit_vector != 0)
    {
    }
    else
    {
        halt_tag_debug_untracked_jul_11_2011(
            1048,
            c_assert_string("%s data array @%p is bad or not allocated", DATA_ARRAY_INTERNAL_CONST(data)->name.get_string(), data));
    }
}

bool data_is_empty(s_data_array const * data)
{
    assert_tag_debug_untracked_jul_11_2011(1056, data);
    vassert_tag_debug_untracked_jul_11_2011(1057, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    return DATA_ARRAY_INTERNAL_CONST(data)->active_count == 0;
}

bool data_is_full(s_data_array const * data)
{
    assert_tag_debug_untracked_jul_11_2011(1064, data);
    vassert_tag_debug_untracked_jul_11_2011(1065, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    return DATA_ARRAY_INTERNAL_CONST(data)->active_count == DATA_ARRAY_INTERNAL_CONST(data)->maximum_count;
}

long data_get_count(s_data_array const * data)
{
    assert_tag_debug_untracked_jul_11_2011(1072, data);
    vassert_tag_debug_untracked_jul_11_2011(1073, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    return DATA_ARRAY_INTERNAL_CONST(data)->actual_count;
}

long data_get_watermark(s_data_array const * data)
{
    assert_tag_debug_untracked_jul_11_2011(1080, data);
    vassert_tag_debug_untracked_jul_11_2011(1081, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    return DATA_ARRAY_INTERNAL_CONST(data)->active_count;
}

void data_unprotect_all(s_data_array const * data)
{
    data_set_protection(data, DATA_ARRAY_INTERNAL_CONST(data)->maximum_count);
}

void data_set_new_base_address(s_data_array ** address, s_data_array * data)
{
    if (data != NULL)
    {
        if (DATA_ARRAY_INTERNAL(data)->offset_to_data != 0)
        {
            void * new_data = offset_pointer(data, DATA_ARRAY_INTERNAL(data)->offset_to_data);
            if (DATA_ARRAY_INTERNAL(data)->data != new_data)
            {
                DATA_ARRAY_INTERNAL(data)->data = new_data;
            }
        }
        else
        {
            DATA_ARRAY_INTERNAL(data)->data = NULL;
        }
        if (DATA_ARRAY_INTERNAL(data)->offset_to_bit_vector != 0)
        {
            void * new_bit_vector = offset_pointer(data, DATA_ARRAY_INTERNAL(data)->offset_to_bit_vector);
            if (DATA_ARRAY_INTERNAL(data)->in_use_bit_vector != new_bit_vector)
            {
                DATA_ARRAY_INTERNAL(data)->in_use_bit_vector = static_cast<unsigned long *>(new_bit_vector);
            }
        }
        else
        {
            DATA_ARRAY_INTERNAL(data)->in_use_bit_vector = NULL;
        }
    }
    *address = data;
}

void data_update_protection(s_data_array const * data)
{
    data_set_protection(data, DATA_ARRAY_INTERNAL_CONST(data)->active_count);
}

short data_make_first_identifier(s_data_array const * data)
{
    short identifier = static_cast<short>(
        static_cast<unsigned char>(DATA_ARRAY_INTERNAL_CONST(data)->name[0]) |
        (static_cast<short>(DATA_ARRAY_INTERNAL_CONST(data)->name[1]) << 8) |
        0x8000);
    return identifier;
}

void datum_initialize(s_data_array * data, s_datum_header * header, short * next_identifier)
{
    vassert_tag_debug_untracked_jul_11_2011(1152, !memory_is_bad_read_pointer(data, sizeof(s_data_array_internal)), "!memory_is_bad_read_pointer(data, sizeof(*data))");
    vassert_tag_debug_untracked_jul_11_2011(1153, !memory_is_bad_read_pointer(header, DATA_ARRAY_INTERNAL(data)->size), "!memory_is_bad_read_pointer(header, data->size)");
    if (data_should_verify_data_pattern(data))
    {
        unsigned char const * datum_bytes = reinterpret_cast<unsigned char const *>(header);
        for (unsigned int byte_index = sizeof(s_datum_header); byte_index < DATA_ARRAY_INTERNAL(data)->size; byte_index++)
        {
            vassert_tag_debug_untracked_jul_11_2011(
                1165,
                datum_bytes[byte_index] == k_free_datum_fill_byte,
                c_assert_string(
                    "%s index #%d byte#%d @%p isn't as free as it should be (something is writing to an unused datum)",
                    DATA_ARRAY_INTERNAL(data)->name.get_string(),
                    pointer_distance(DATA_ARRAY_GET_DATA(data), header) / DATA_ARRAY_INTERNAL(data)->size,
                    byte_index,
                    &datum_bytes[byte_index]));
        }
    }
    DATA_SET_MEMORY(header, 0, DATA_ARRAY_INTERNAL(data)->size);
    {
        short identifier = *next_identifier;
        if (identifier == NONE)
        {
            identifier = k_int16_min;
        }
        header->identifier = identifier;
        assert_tag_debug_untracked_jul_11_2011(1182, header->identifier!=0 && header->identifier!=NONE);
        *next_identifier = identifier + 1;
    }
}

long data_next_absolute_index(s_data_array const * data, long absolute_index)
{
    long result = NONE;
    data_verify(data);
    vassert_tag_debug_untracked_jul_11_2011(1196, DATA_ARRAY_INTERNAL_CONST(data)->valid, "data->valid");
    if (absolute_index >= 0 && absolute_index < DATA_ARRAY_INTERNAL_CONST(data)->active_count)
    {
        unsigned long const * bit_vector = DATA_ARRAY_GET_IN_USE_BIT_VECTOR(data);
        void const * data_base = DATA_ARRAY_GET_DATA(data);
        unsigned int datum_size = DATA_ARRAY_INTERNAL_CONST(data)->size;
        long index = absolute_index;
        do
        {
            prefetch_memory(data_base, index * datum_size);
            if (DATA_BIT_VECTOR_TEST(bit_vector, index))
            {
                result = index;
                break;
            }
            index++;
        }
        while (index < DATA_ARRAY_INTERNAL_CONST(data)->active_count);
    }
    return result;
}

bool data_should_verify_data_pattern(s_data_array const * data)
{
    bool result = (TEST_BIT(DATA_ARRAY_INTERNAL_CONST(data)->flags, _data_array_verify_data_pattern_bit)) != 0;
    return result;
}

void data_set_protection(s_data_array const * data, long unprotected_element_count)
{
    (void)data;
    (void)unprotected_element_count;
}
