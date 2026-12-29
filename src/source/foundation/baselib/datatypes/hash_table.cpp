/* ---------- headers */

#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\foundation\\baselib\\datatypes\\hash_table.cpp"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string_debug.h"
#include "foundation\baselib\datatypes\hash.h"
#include "foundation\baselib\datatypes\hash_table.h"
#include "foundation\baselib\datatypes\static_string.h"

/* ---------- constants */

/* ---------- definitions */

struct s_hash_table_bucket
{
    void const * key;
    unsigned long hash_value;
    s_hash_table_bucket * next;
};

struct s_hash_table_internals
{
    s_static_string<32> name;
    long bucket_count;
    long maximum_elements;
    unsigned int user_data_size;
    unsigned long (* hash_function)(void const *);
    bool (* compare_function)(void const *, void const *);
    c_allocation_interface * allocation;
    void const * base_address;
    s_hash_table_bucket * free_list;
};

/* ---------- prototypes */

extern "C"
{
    void * csmemcpy(void * destination, void const * source, size_t size);
    void * csmemset(void * buffer, int c, size_t size);
}

extern void * offset_pointer(void * pointer, long offset);
extern void const * offset_pointer(void const * pointer, long offset);
extern long pointer_distance(void const * p0, void const * p1);

s_hash_table_bucket ** get_buckets(s_hash_table_internals * hash_table);
s_hash_table_bucket * get_free_list_elements(s_hash_table_internals * hash_table);
s_hash_table_bucket const * get_free_list_elements_const(s_hash_table_internals const * hash_table);
void * get_user_data(s_hash_table_bucket * bucket);
void const * get_user_data_const(s_hash_table_bucket const * bucket);
void hash_table_verify(s_hash_table_internals const * hash_table);
void hash_table_rebase(s_hash_table_internals * hash_table, bool rebase_keys);
bool hash_table_set_data(s_hash_table_internals * hash_table, void const * key, void const * in_user_data);
void hash_table_set_functions(
    s_hash_table_internals * hash_table,
    unsigned long (* const hash_function)(void const *),
    bool (* const compare_function)(void const *, void const *));
bool valid_bucket_pointer(s_hash_table_internals const * table, s_hash_table_bucket const * bucket);
void rebase_pointer(s_hash_table_internals * table, s_hash_table_bucket ** pointer);
s_hash_table_bucket const * hash_table_find_internal(s_hash_table_internals const * table, void const * key);

/* ---------- globals */

/* ---------- public code */

unsigned int hash_table_allocation_size(unsigned int user_data_size, long bucket_count, long maximum_elements)
{
    return sizeof(s_hash_table_internals)
        + bucket_count * sizeof(s_hash_table_bucket *)
        + maximum_elements * (sizeof(s_hash_table_bucket) + user_data_size);
}

s_hash_table_internals * hash_table_create(
    char const * name,
    unsigned int user_data_size,
    long bucket_count,
    long maximum_elements,
    unsigned long (* const hash_function)(void const *),
    bool (* const compare_function)(void const *, void const *),
    char const * file,
    long line,
    c_allocation_interface * allocation)
{
    unsigned int allocation_size = hash_table_allocation_size(user_data_size, bucket_count, maximum_elements);
    s_hash_table_internals * hash_table = NULL;

    assert_tag_debug_untracked_jul_11_2011(85, bucket_count>0);
    assert_tag_debug_untracked_jul_11_2011(86, maximum_elements>0);
    assert_tag_debug_untracked_jul_11_2011(87, hash_function);
    assert_tag_debug_untracked_jul_11_2011(88, compare_function);
    assert_tag_debug_untracked_jul_11_2011(89, allocation);

    s_hash_table_internals * allocated_table = static_cast<s_hash_table_internals *>(
        allocation->allocate(allocation_size, file, line, "hash_table", NULL, name));
    if (allocated_table != NULL)
    {
        hash_table = allocated_table;
        csmemset(hash_table, 0, sizeof(s_hash_table_internals));
        hash_table->name.set(name);
        hash_table->bucket_count = bucket_count;
        hash_table->maximum_elements = maximum_elements;
        hash_table->user_data_size = user_data_size;
        hash_table->hash_function = hash_function;
        hash_table->compare_function = compare_function;
        hash_table->allocation = allocation;
        hash_table->base_address = hash_table;
        hash_table_reset(hash_table);
    }

    return hash_table;
}

void hash_table_dispose(s_hash_table_internals * hash_table, char const * file, long line)
{
    hash_table_verify(hash_table);
    c_allocation_interface * allocation = hash_table->allocation;
    assert_tag_debug_untracked_jul_11_2011(124, allocation!=NULL);
    allocation->deallocate(hash_table, file, line);
}

void hash_table_reset(s_hash_table_internals * hash_table)
{
    unsigned int bucket_heads_size = hash_table->bucket_count * sizeof(s_hash_table_bucket *);
    unsigned int bucket_size = sizeof(s_hash_table_bucket) + hash_table->user_data_size;
    unsigned int total_size = bucket_heads_size + hash_table->maximum_elements * bucket_size;
    s_hash_table_bucket ** heads = get_buckets(hash_table);
    csmemset(heads, 0, total_size);

    long elements_count = hash_table->maximum_elements;
    s_hash_table_bucket * free_list_start = get_free_list_elements(hash_table);
    hash_table->free_list = NULL;
    for (long index = 0; index < elements_count; index++)
    {
        s_hash_table_bucket * next_element_to_add = static_cast<s_hash_table_bucket *>(
            offset_pointer(free_list_start, index * bucket_size));
        assert_tag_debug_untracked_jul_11_2011(156, valid_bucket_pointer(hash_table, next_element_to_add));
        next_element_to_add->next = hash_table->free_list;
        hash_table->free_list = next_element_to_add;
    }

    hash_table_verify(hash_table);
}

s_hash_table_bucket ** get_buckets(s_hash_table_internals * hash_table)
{
    return reinterpret_cast<s_hash_table_bucket **>(hash_table + 1);
}

s_hash_table_bucket * get_free_list_elements(s_hash_table_internals * hash_table)
{
    return static_cast<s_hash_table_bucket *>(
        offset_pointer(hash_table, sizeof(s_hash_table_internals) + hash_table->bucket_count * sizeof(s_hash_table_bucket *)));
}

void hash_table_verify(s_hash_table_internals const * hash_table)
{
    assert_tag_debug_untracked_jul_11_2011(174, hash_table);
    assert_tag_debug_untracked_jul_11_2011(175, hash_table->bucket_count>0);
    assert_tag_debug_untracked_jul_11_2011(176, hash_table->maximum_elements>0);
    assert_tag_debug_untracked_jul_11_2011(177, hash_table->user_data_size>0);
    assert_tag_debug_untracked_jul_11_2011(178, hash_table->hash_function);
    assert_tag_debug_untracked_jul_11_2011(179, hash_table->compare_function);
    assert_tag_debug_untracked_jul_11_2011(180, hash_table->allocation);
    assert_tag_debug_untracked_jul_11_2011(181, hash_table->base_address==static_cast<const void *>(hash_table));

    s_hash_table_bucket const * const * buckets = get_buckets(const_cast<s_hash_table_internals *>(hash_table));
    s_hash_table_bucket const * free_list_elements = get_free_list_elements_const(hash_table);
    (void)free_list_elements;

    for (long bucket_index = 0; bucket_index < hash_table->bucket_count; bucket_index++)
    {
        for (s_hash_table_bucket const * current_bucket = buckets[bucket_index]; current_bucket != NULL; current_bucket = current_bucket->next)
        {
            assert_tag_debug_untracked_jul_11_2011(190, valid_bucket_pointer(hash_table, current_bucket));
        }
    }

    for (s_hash_table_bucket const * current_bucket = hash_table->free_list; current_bucket != NULL; current_bucket = current_bucket->next)
    {
        assert_tag_debug_untracked_jul_11_2011(196, valid_bucket_pointer(hash_table, current_bucket));
    }
}

s_hash_table_bucket const * get_free_list_elements_const(s_hash_table_internals const * hash_table)
{
    return static_cast<s_hash_table_bucket const *>(
        offset_pointer(static_cast<void const *>(hash_table), sizeof(s_hash_table_internals) + hash_table->bucket_count * sizeof(s_hash_table_bucket *)));
}

void hash_table_rebase(s_hash_table_internals * hash_table, bool rebase_keys)
{
    if (hash_table->user_data_size > 0)
    {
        unsigned long bucket_size = sizeof(s_hash_table_bucket) + hash_table->user_data_size;
        s_hash_table_bucket ** buckets = get_buckets(hash_table);
        s_hash_table_bucket * free_list_elements = get_free_list_elements(hash_table);

        for (long bucket_index = 0; bucket_index < hash_table->bucket_count; bucket_index++)
        {
            rebase_pointer(hash_table, &buckets[bucket_index]);
        }

        rebase_pointer(hash_table, &hash_table->free_list);

        for (long element_index = 0; element_index < hash_table->maximum_elements; element_index++)
        {
            s_hash_table_bucket * current_bucket = static_cast<s_hash_table_bucket *>(
                offset_pointer(free_list_elements, element_index * bucket_size));
            rebase_pointer(hash_table, &current_bucket->next);
        }

        if (rebase_keys)
        {
            for (long bucket_index = 0; bucket_index < hash_table->bucket_count; bucket_index++)
            {
                for (s_hash_table_bucket * current_bucket = buckets[bucket_index]; current_bucket != NULL; current_bucket = current_bucket->next)
                {
                    long key_offset = pointer_distance(hash_table->base_address, current_bucket->key);
                    assert_tag_debug_untracked_jul_11_2011(241, current_bucket->key!=NULL);
                    current_bucket->key = offset_pointer(hash_table, key_offset);
                }
            }
        }

        hash_table->base_address = hash_table;
        hash_table_verify(hash_table);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(256, hash_table->base_address==NULL);
    }
}

bool hash_table_add(s_hash_table_internals * hash_table, void const * key, void const * in_user_data)
{
    bool added = false;

    assert_tag_debug_untracked_jul_11_2011(268, hash_table_find_internal(hash_table, key)==NULL);
    assert_tag_debug_untracked_jul_11_2011(269, in_user_data);

    if (hash_table->free_list != NULL)
    {
        unsigned long hash_value = hash_table->hash_function(key);
        long target_bucket_index = hash_value % hash_table->bucket_count;
        s_hash_table_bucket ** buckets = get_buckets(hash_table);
        s_hash_table_bucket * new_element = hash_table->free_list;
        hash_table->free_list = new_element->next;

        assert_tag_debug_untracked_jul_11_2011(284, valid_bucket_pointer(hash_table, new_element));
        assert_tag_debug_untracked_jul_11_2011(285, valid_bucket_pointer(hash_table, hash_table->free_list));

        new_element->key = key;
        new_element->hash_value = hash_value;
        csmemcpy(get_user_data(new_element), in_user_data, hash_table->user_data_size);

        assert_tag_debug_untracked_jul_11_2011(293, VALID_INDEX(target_bucket_index, hash_table->bucket_count));
        s_hash_table_bucket * existing_bucket = buckets[target_bucket_index];
        new_element->next = existing_bucket;
        buckets[target_bucket_index] = new_element;
        added = true;
    }

    return added;
}

void * get_user_data(s_hash_table_bucket * bucket)
{
    return bucket + 1;
}

bool hash_table_remove(s_hash_table_internals * hash_table, void const * key)
{
    bool success = false;
    unsigned long hash_value = hash_table->hash_function(key);
    long target_bucket_index = hash_value % hash_table->bucket_count;
    s_hash_table_bucket ** buckets = get_buckets(hash_table);
    s_hash_table_bucket * previous_bucket = NULL;

    assert_tag_debug_untracked_jul_11_2011(315, VALID_INDEX(target_bucket_index, hash_table->bucket_count));
    for (s_hash_table_bucket * current_bucket = buckets[target_bucket_index]; current_bucket != NULL; current_bucket = current_bucket->next)
    {
        assert_tag_debug_untracked_jul_11_2011(319, valid_bucket_pointer(hash_table, current_bucket));
        if (hash_table->compare_function(key, current_bucket->key))
        {
            assert_tag_debug_untracked_jul_11_2011(323, hash_table_find_internal(hash_table, key)==current_bucket);
            if (previous_bucket == NULL)
            {
                buckets[target_bucket_index] = current_bucket->next;
            }
            else
            {
                previous_bucket->next = current_bucket->next;
            }
            current_bucket->next = hash_table->free_list;
            hash_table->free_list = current_bucket;
            success = true;
            break;
        }
        previous_bucket = current_bucket;
    }

    if (!success)
    {
        assert_tag_debug_untracked_jul_11_2011(348, hash_table_find_internal(hash_table, key)==NULL);
    }

    return success;
}

void const * hash_table_find(s_hash_table_internals const * hash_table, void const * key, void * out_user_data)
{
    void const * result = NULL;
    s_hash_table_bucket const * bucket = hash_table_find_internal(hash_table, key);
    if (bucket != NULL)
    {
        if (out_user_data != NULL)
        {
            csmemcpy(out_user_data, get_user_data_const(bucket), hash_table->user_data_size);
        }
        result = bucket->key;
    }

    return result;
}

void const * get_user_data_const(s_hash_table_bucket const * bucket)
{
    return bucket + 1;
}

bool hash_table_set_data(s_hash_table_internals * hash_table, void const * key, void const * in_user_data)
{
    s_hash_table_bucket * bucket = const_cast<s_hash_table_bucket *>(hash_table_find_internal(hash_table, key));
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(385, in_user_data);
    if (bucket != NULL)
    {
        csmemcpy(get_user_data(bucket), in_user_data, hash_table->user_data_size);
        success = true;
    }

    return success;
}

void hash_table_set_functions(
    s_hash_table_internals * hash_table,
    unsigned long (* const hash_function)(void const *),
    bool (* const compare_function)(void const *, void const *))
{
    assert_tag_debug_untracked_jul_11_2011(401, hash_table);
    hash_table->hash_function = hash_function;
    hash_table->compare_function = compare_function;
}

bool valid_bucket_pointer(s_hash_table_internals const * table, s_hash_table_bucket const * bucket)
{
    bool valid = true;
    assert_tag_debug_untracked_jul_11_2011(415, table);
    if (bucket != NULL)
    {
        unsigned long bucket_size = sizeof(s_hash_table_bucket) + table->user_data_size;
        s_hash_table_bucket const * first_bucket = get_free_list_elements(const_cast<s_hash_table_internals *>(table));
        s_hash_table_bucket const * last_bucket = static_cast<s_hash_table_bucket const *>(
            offset_pointer(first_bucket, bucket_size * (table->maximum_elements - 1)));
        valid = valid && bucket >= first_bucket && bucket <= last_bucket;
        valid = valid && ((pointer_distance(first_bucket, bucket) % bucket_size) == 0);
    }

    return valid;
}

void rebase_pointer(s_hash_table_internals * table, s_hash_table_bucket ** pointer)
{
    if (*pointer != NULL)
    {
        long pointer_offset = pointer_distance(table->base_address, *pointer);
        s_hash_table_bucket * new_pointer = static_cast<s_hash_table_bucket *>(offset_pointer(table, pointer_offset));
        unsigned long bucket_size = sizeof(s_hash_table_bucket) + table->user_data_size;
        s_hash_table_bucket const * first_bucket = get_free_list_elements(table);
        s_hash_table_bucket const * last_bucket = static_cast<s_hash_table_bucket const *>(
            offset_pointer(first_bucket, bucket_size * (table->maximum_elements - 1)));
        long first_bucket_offset = pointer_distance(table, first_bucket);
        long last_bucket_offset = pointer_distance(table, last_bucket);
        assert_tag_debug_untracked_jul_11_2011(448, IN_RANGE_INCLUSIVE(pointer_offset, first_bucket_offset, last_bucket_offset));
        assert_tag_debug_untracked_jul_11_2011(449, ((pointer_offset-first_bucket_offset)%bucket_size)==0);
        assert_tag_debug_untracked_jul_11_2011(451, valid_bucket_pointer(table, new_pointer));
        *pointer = new_pointer;
    }
}

s_hash_table_bucket const * hash_table_find_internal(s_hash_table_internals const * table, void const * key)
{
    s_hash_table_bucket const * result = NULL;
    unsigned long hash_value = table->hash_function(key);
    long target_bucket_index = hash_value % table->bucket_count;
    s_hash_table_bucket const * const * buckets = get_buckets(const_cast<s_hash_table_internals *>(table));
    assert_tag_debug_untracked_jul_11_2011(468, VALID_INDEX(target_bucket_index, table->bucket_count));
    for (s_hash_table_bucket const * current_bucket = buckets[target_bucket_index]; current_bucket != NULL; current_bucket = current_bucket->next)
    {
        assert_tag_debug_untracked_jul_11_2011(472, valid_bucket_pointer(table, current_bucket));
        if (current_bucket->hash_value == hash_value && table->compare_function(key, current_bucket->key))
        {
            assert_tag_debug_untracked_jul_11_2011(478, result==NULL);
            result = current_bucket;
        }
    }

    return result;
}

unsigned long string_hash_table_hash_function(void const * key)
{
    c_hash hash;
    for (char const * c = static_cast<char const *>(key); *c != '\0'; c++)
    {
        hash.add_byte(static_cast<unsigned char>(*c));
    }

    return hash.get_hash();
}

bool string_hash_table_compare_function(void const * key1, void const * key2)
{
    return strcmp(static_cast<char const *>(key1), static_cast<char const *>(key2)) == 0;
}

/* ---------- private code */
