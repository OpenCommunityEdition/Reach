#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_group_layout.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_group_layout.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\memory\byte_swapping.h"
#include "omaha\memory\persist.h"
#include "omaha\memory\wrapped_arrays.h"
#include "omaha\tag_files\tag_field_locator.h"
#include "omaha\tag_files\tag_group_layout_layout.h"
#include "omaha\tag_files\tag_group_layout_reader.h"
#include "omaha\tag_files\tag_group_layout_writer.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_struct_fixup.h"
#include "omaha\toolbox\chunk_persist_stream_helpers.h"
#include "omaha\toolbox\chunk_persist_streams.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

template<>
long const c_byte_swap_traits<s_tag_persist_layout_header_prechunk>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_layout_header_prechunk>::g_bs_definition_internal =
{
    "s_tag_persist_layout_header_prechunk",
    sizeof(s_tag_persist_layout_header_prechunk),
    c_byte_swap_traits<s_tag_persist_layout_header_prechunk>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    34,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_layout_header_preinterop>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_layout_header_preinterop>::g_bs_definition_internal =
{
    "s_tag_persist_layout_header_preinterop",
    sizeof(s_tag_persist_layout_header_preinterop),
    c_byte_swap_traits<s_tag_persist_layout_header_preinterop>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    49,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_layout_header_v3>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_layout_header_v3>::g_bs_definition_internal =
{
    "s_tag_persist_layout_header_v3",
    sizeof(s_tag_persist_layout_header_v3),
    c_byte_swap_traits<s_tag_persist_layout_header_v3>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    67,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_string_character_index>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_string_character_index>::g_bs_definition_internal =
{
    "s_tag_persist_string_character_index",
    sizeof(s_tag_persist_string_character_index),
    c_byte_swap_traits<s_tag_persist_string_character_index>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    86,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_string_index>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_string_index>::g_bs_definition_internal =
{
    "s_tag_persist_string_index",
    sizeof(s_tag_persist_string_index),
    c_byte_swap_traits<s_tag_persist_string_index>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    93,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_string_list>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_string_list>::g_bs_definition_internal =
{
    "s_tag_persist_string_list",
    sizeof(s_tag_persist_string_list),
    c_byte_swap_traits<s_tag_persist_string_list>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    100,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_field_type>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _1byte,
    3,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_field_type>::g_bs_definition_internal =
{
    "s_tag_persist_field_type",
    sizeof(s_tag_persist_field_type),
    c_byte_swap_traits<s_tag_persist_field_type>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    109,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_field>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_field>::g_bs_definition_internal =
{
    "s_tag_persist_field",
    sizeof(s_tag_persist_field),
    c_byte_swap_traits<s_tag_persist_field>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    119,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persistent_identifier>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persistent_identifier>::g_bs_definition_internal =
{
    "s_tag_persistent_identifier",
    sizeof(s_tag_persistent_identifier),
    c_byte_swap_traits<s_tag_persistent_identifier>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    128,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_aggregate_prechunk>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _extern_bs_code,
    reinterpret_cast<long>(&c_byte_swap_traits<s_tag_persistent_identifier>::g_bs_definition_internal),
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_aggregate_prechunk>::g_bs_definition_internal =
{
    "s_tag_persist_aggregate_prechunk",
    sizeof(s_tag_persist_aggregate_prechunk),
    c_byte_swap_traits<s_tag_persist_aggregate_prechunk>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    138,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_struct_definition>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _extern_bs_code,
    reinterpret_cast<long>(&c_byte_swap_traits<s_tag_persistent_identifier>::g_bs_definition_internal),
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_struct_definition>::g_bs_definition_internal =
{
    "s_tag_persist_struct_definition",
    sizeof(s_tag_persist_struct_definition),
    c_byte_swap_traits<s_tag_persist_struct_definition>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    148,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_array_definition>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_array_definition>::g_bs_definition_internal =
{
    "s_tag_persist_array_definition",
    sizeof(s_tag_persist_array_definition),
    c_byte_swap_traits<s_tag_persist_array_definition>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    157,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_block_definition>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_block_definition>::g_bs_definition_internal =
{
    "s_tag_persist_block_definition",
    sizeof(s_tag_persist_block_definition),
    c_byte_swap_traits<s_tag_persist_block_definition>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    166,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_resource_definition>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_resource_definition>::g_bs_definition_internal =
{
    "s_tag_persist_resource_definition",
    sizeof(s_tag_persist_resource_definition),
    c_byte_swap_traits<s_tag_persist_resource_definition>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    175,
    'bysw',
    false,
};

template<>
long const c_byte_swap_traits<s_tag_persist_interop_definition>::g_bs_codes_internal[] =
{
    _begin_bs_array,
    1,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _4byte,
    _end_bs_array,
};

template<>
byte_swap_definition c_byte_swap_traits<s_tag_persist_interop_definition>::g_bs_definition_internal =
{
    "s_tag_persist_interop_definition",
    sizeof(s_tag_persist_interop_definition),
    c_byte_swap_traits<s_tag_persist_interop_definition>::g_bs_codes_internal,
    __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__,
    184,
    'bysw',
    false,
};

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_layout_header_prechunk>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_layout_header_prechunk>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_layout_header_preinterop>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_layout_header_preinterop>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_layout_header_v3>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_layout_header_v3>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_string_character_index>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_string_character_index>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_string_index>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_string_index>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_string_list>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_string_list>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_field_type>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_field_type>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_field>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_field>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persistent_identifier>::g_bs_definition =
    c_byte_swap_traits<s_tag_persistent_identifier>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_aggregate_prechunk>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_aggregate_prechunk>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_struct_definition>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_struct_definition>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_array_definition>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_array_definition>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_block_definition>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_block_definition>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_resource_definition>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_resource_definition>::get_bs_definition();

template<>
byte_swap_definition * c_byte_swap_traits<s_tag_persist_interop_definition>::g_bs_definition =
    c_byte_swap_traits<s_tag_persist_interop_definition>::get_bs_definition();

/* ---------- public code */

bool store_tag_persist_layout(unsigned long group_tag, c_persist_stream * stream)
{
    return store_tag_block_persist_layout(tag_group_get(group_tag)->header_block_definition, stream);
}

bool calculate_layout_sizes(c_tag_layout_rebuilder * rebuilder, e_tag_persist_layout_version layout_version)
{
    c_simple_archiver_visitor visitor(rebuilder);
    bool success = traverse_tag_persist_layout(&visitor, _tag_persist_layout_traversal_calculate_sizes, layout_version);
    return success;
}

bool initialize_layout_storage(c_tag_layout_rebuilder * rebuilder, e_tag_persist_layout_version layout_version)
{
    c_simple_archiver_visitor visitor(rebuilder);
    bool success = traverse_tag_persist_layout(&visitor, _tag_persist_layout_traversal_initialize_storage, layout_version);
    return success;
}

bool load_pre_chunk_layout(c_tag_layout_rebuilder * rebuilder, c_persist_stream * stream, e_tag_persist_layout_version layout_version)
{
    assert_tag_debug_untracked_jul_11_2011(258, layout_version==_tag_persist_layout_version_prechunk);

    c_pre_chunk_layout_load_visitor visitor(rebuilder, stream);
    bool success = traverse_tag_persist_layout(&visitor, _tag_persist_layout_traversal_load, _tag_persist_layout_version_prechunk);
    return success;
}

c_pre_chunk_layout_load_visitor::c_pre_chunk_layout_load_visitor(c_tag_layout_rebuilder * rebuilder, c_persist_stream * stream) :
    m_rebuilder(rebuilder),
    m_stream(stream)
{
}

bool c_pre_chunk_layout_load_visitor::traverse_leaf(c_persist_archiver const * archiver)
{
    s_persist_chunk_header chunk_header;
    chunk_header.chunk_tag = archiver->get_chunk_tag();
    chunk_header.chunk_version = archiver->get_chunk_version();
    chunk_header.chunk_size = 0;
    return archiver->restore(&chunk_header, m_rebuilder, m_stream);
}

bool c_pre_chunk_layout_load_visitor::traverse_node(c_persist_archiver const * archiver)
{
    return true;
}

bool c_pre_chunk_layout_load_visitor::traverse(c_persist_archiver const * archiver)
{
    return archiver->traverse(this);
}

bool c_simple_archiver_visitor::traverse_leaf(c_persist_archiver const * archiver)
{
    return archiver->visit(m_object);
}

bool c_simple_archiver_visitor::traverse_node(c_persist_archiver const * archiver)
{
    return archiver->visit(m_object);
}

bool c_simple_archiver_visitor::traverse(c_persist_archiver const * archiver)
{
    return archiver->traverse(this);
}

bool c_simple_restore_archiver_visitor::traverse_leaf(c_persist_archiver const * archiver)
{
    halt_tag_debug_untracked_jul_11_2011(274, "halt()");
    return false;
}

bool c_simple_restore_archiver_visitor::traverse_node(c_persist_archiver const * archiver)
{
    halt_tag_debug_untracked_jul_11_2011(280, "halt()");
    return false;
}

bool c_simple_restore_archiver_visitor::traverse(c_persist_archiver const * archiver)
{
    return visit(archiver);
}

bool load_chunked_layout(c_tag_layout_rebuilder * rebuilder, c_persist_stream * stream, e_tag_persist_layout_version layout_version)
{
    assert_tag_debug_untracked_jul_11_2011(316, layout_version>_tag_persist_layout_version_prechunk);

    c_simple_restore_archiver_visitor load_visitor(rebuilder, stream);
    bool success = traverse_tag_persist_layout(&load_visitor, _tag_persist_layout_traversal_load, layout_version);
    return success;
}

s_tag_persist_layout_rebuild_result::s_tag_persist_layout_rebuild_result(void)
{
    storage = NULL;
}

bool build_tag_persist_layout_from_stream(c_persist_stream * stream, c_allocation_interface * allocator, s_tag_persist_layout_rebuild_result * result)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(335, result);

    if (build_tag_persist_layout_from_stream_dont_verify(stream, allocator, result))
    {
        verify_tag_persist_layout(result, allocator);
        success = true;
    }

    return success;
}

void verify_tag_persist_layout(s_tag_persist_layout_rebuild_result * result, c_allocation_interface * allocator)
{
    assert_tag_debug_untracked_jul_11_2011(350, result);
    assert_tag_debug_untracked_jul_11_2011(351, result->definition);

    build_byte_swap_codes_for_block_definition(result->definition, allocator);
    verify_block_field_definitions(result->definition, NULL);
}

c_tag_persist_layout_versioned_header::c_tag_persist_layout_versioned_header(e_tag_persist_layout_version version) :
    m_version(version)
{
}

s_tag_persist_layout_header_prechunk const * c_tag_persist_layout_versioned_header::get_header_prechunk(void) const
{
    assert_tag_debug_untracked_jul_11_2011(368, m_version==_tag_persist_layout_version_prechunk);
    return &m_header_prechunk;
}

s_tag_persist_layout_header_prechunk * c_tag_persist_layout_versioned_header::get_header_prechunk_mutable(void)
{
    assert_tag_debug_untracked_jul_11_2011(375, m_version==_tag_persist_layout_version_prechunk);
    return &m_header_prechunk;
}

s_tag_persist_layout_header_preinterop const * c_tag_persist_layout_versioned_header::get_header_preinterop(void) const
{
    assert_tag_debug_untracked_jul_11_2011(382, m_version==_tag_persist_layout_version_preinterop);
    return &m_header_preinterop;
}

s_tag_persist_layout_header_preinterop * c_tag_persist_layout_versioned_header::get_header_preinterop_mutable(void)
{
    assert_tag_debug_untracked_jul_11_2011(389, m_version==_tag_persist_layout_version_preinterop);
    return &m_header_preinterop;
}

s_tag_persist_layout_header_v3 const * c_tag_persist_layout_versioned_header::get_header_v3(void) const
{
    assert_tag_debug_untracked_jul_11_2011(396, m_version==_tag_persist_layout_version_v3);
    return &m_header_v3;
}

s_tag_persist_layout_header_v3 * c_tag_persist_layout_versioned_header::get_header_v3_mutable(void)
{
    assert_tag_debug_untracked_jul_11_2011(403, m_version==_tag_persist_layout_version_v3);
    return &m_header_v3;
}

bool c_tag_persist_layout_versioned_header::read_header(c_persist_stream * stream)
{
    bool success = false;

    switch (m_version)
    {
    case _tag_persist_layout_version_prechunk:
        success = stream->read_typed(get_header_prechunk_mutable(), 1);
        break;
    case _tag_persist_layout_version_preinterop:
        success = stream->read_typed(get_header_preinterop_mutable(), 1);
        break;
    case _tag_persist_layout_version_v3:
        success = stream->read_typed(get_header_v3_mutable(), 1);
        break;
    default:
        generate_event(_event_error, "tags:layout: reading in unsupported layout version '%d!'", m_version);
        break;
    }

    return success;
}

bool build_tag_persist_layout_from_stream_dont_verify(c_persist_stream * stream, c_allocation_interface * allocator, s_tag_persist_layout_rebuild_result * result)
{
    bool success = false;
    e_tag_persist_layout_version layout_version;
    assert_tag_debug_untracked_jul_11_2011(439, result);

    if (stream->read_typed(reinterpret_cast<long *>(&layout_version), 1))
    {
        c_tag_persist_layout_versioned_header header(layout_version);

        if (header.read_header(stream))
        {
            c_tag_layout_rebuilder rebuilder(layout_version, &header);

            success = calculate_layout_sizes(&rebuilder, layout_version);
            if (success)
            {
                unsigned long permanent_size = rebuilder.get_permanent_storage_size();
                unsigned long temporary_size = rebuilder.get_temporary_storage_size();
                void * permanent_storage = allocator->allocate(permanent_size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 456, "permanent tag layout", NULL, NULL);
                void * temporary_storage = allocator->allocate(temporary_size, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 457, "tag layout scratch", NULL, NULL);
                c_wrapped_array<unsigned char> permanent_buffer(static_cast<unsigned char *>(permanent_storage), permanent_size);
                c_wrapped_array<unsigned char> temporary_buffer(static_cast<unsigned char *>(temporary_storage), temporary_size);

                rebuilder.initialize_storage(temporary_buffer, permanent_buffer);

                success = initialize_layout_storage(&rebuilder, layout_version);
                if (success)
                {
                    if (layout_version == _tag_persist_layout_version_prechunk)
                    {
                        success = load_pre_chunk_layout(&rebuilder, stream, layout_version);
                    }
                    else
                    {
                        success = load_chunked_layout(&rebuilder, stream, layout_version);
                    }
                }

                allocator->deallocate(temporary_storage, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 478);

                if (success)
                {
                    result->storage = permanent_storage;
                    result->storage_size = permanent_size;
                    result->definition = rebuilder.get_root_block_definition();
                    result->struct_definitions = rebuilder.get_struct_definitions();
                    result->fields = rebuilder.get_all_fields();
                    result->layout_checksum = rebuilder.calculate_layout_checksum();
                    rebuilder.get_character_storage(&result->character_storage);
                }
                else
                {
                    allocator->deallocate(permanent_storage, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 492);
                }
            }
        }
    }

    return success;
}

void dispose_tag_persist_layout(c_allocation_interface * allocator, s_tag_persist_layout_rebuild_result * result)
{
    assert_tag_debug_untracked_jul_11_2011(505, allocator);
    assert_tag_debug_untracked_jul_11_2011(506, result);

    if (result->storage)
    {
        for (long struct_index = 0, count = result->struct_definitions.count(); struct_index < count; struct_index++)
        {
            destroy_byte_swap_codes_for_struct_definition_nonrecursive(&result->struct_definitions[struct_index], allocator);
        }

        allocator->deallocate(result->storage, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 515);
    }
}

/* ---------- private code */

bool c_simple_restore_archiver_visitor::visit(c_persist_archiver const * archiver)
{
    bool success = false;
    c_persist_stream * ancestor_stream = m_stream->get_ancestor_stream();
    c_persist_chunk_iterator chunk_iterator(ancestor_stream, m_stream);

    if (chunk_iterator.next())
    {
        success = restore_chunk_with_archiver(archiver, m_object, &chunk_iterator);
    }

    return success;
}
