#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\tag_files\\tag_copy_paste.cpp"

/* ---------- headers */

#include "omaha\tag_files\tag_copy_paste.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "foundation\baselib\memory\allocation_interface.h"
#include "omaha\cseries\runtime_platform.h"
#include "omaha\memory\static_arrays.h"
#include "omaha\tag_files\tag_field_editors\tag_field_editor_defaults.h"
#include "omaha\tag_files\tag_file_interface.h"
#include "omaha\tag_files\tag_group_layout.h"
#include "omaha\tag_files\tag_group_layout_writer.h"
#include "omaha\tag_files\tag_group_series.h"
#include "omaha\tag_files\tag_groups.h"
#include "omaha\tag_files\tag_resource_manager_simple.h"
#include "omaha\toolbox\chunk_persist_stream_helpers.h"
#include "omaha\toolbox\tag_helpers.h"

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern c_tag_allocator * tag_groups_get_default_allocator(void);
extern bool tag_block_definitions_match(s_tag_block_definition const * first, s_tag_block_definition const * second, bool strict);

bool tag_block_archive(c_tag_block_layout_clipboard * layout_clipboard, c_typed_pointer_holder object, c_persist_stream * stream, e_chunk_archive_action action);
bool tag_block_copy_to_stream(s_tag_block * block, c_persist_stream * stream);
bool tag_block_copy_to_stream_custom(s_tag_block * block, c_persist_stream * stream, s_tag_block_copy_context const * context);
bool tag_block_paste_from_stream_custom(c_persist_stream * stream, s_tag_block * out_pasted_block, s_tag_block_paste_context const * context);

/* ---------- globals */

/* ---------- public code */

c_default_tag_block_layout_clipboard::c_default_tag_block_layout_clipboard(
    c_allocation_interface * allocator,
    s_tag_block_definition const * block_definition) :
    m_allocator(allocator),
    m_block_definition(block_definition)
{
}

unsigned long c_default_tag_block_layout_clipboard::get_chunk_tag(void)
{
    return 'cply';
}

long c_default_tag_block_layout_clipboard::get_chunk_version(void)
{
    return 1;
}

bool c_default_tag_block_layout_clipboard::persist(
    c_persist_stream * stream,
    s_tag_block_definition const * block_definition)
{
    bool success = store_tag_block_persist_layout(block_definition, stream);
    return success;
}

bool c_default_tag_block_layout_clipboard::restore(
    c_persist_stream * stream,
    s_tag_block_definition const * block_definition)
{
    bool success = false;
    s_tag_persist_layout_rebuild_result rebuild_result;
    bool loaded = build_tag_persist_layout_from_stream(stream, m_allocator, &rebuild_result);
    if (loaded)
    {
        success = tag_block_definitions_match(rebuild_result.definition, block_definition, false);
        if (!success)
        {
            generate_event(_event_warning, "tags:copy_paste: mismatch for %s!", block_definition->get_block_name());
        }
        dispose_tag_persist_layout(m_allocator, &rebuild_result);
    }
    return success;
}

c_tag_block_copy_paste_persist_context::c_tag_block_copy_paste_persist_context(
    c_persist_stream * root_data_stream,
    c_tag_field_editor_manager * editor_manager,
    c_tag_allocator * allocator,
    c_allocation_interface * scratch_allocator,
    c_tag_resource_persist_reader * resource_reader,
    c_tag_resource_persist_writer * resource_writer,
    e_runtime_platform_type runtime_platform,
    c_tag_persist_flags flags) :
    m_root_data_stream(root_data_stream),
    m_editor_manager(editor_manager),
    m_allocator(allocator),
    m_scratch_allocator(scratch_allocator),
    m_resource_reader(resource_reader),
    m_resource_writer(resource_writer),
    m_runtime_platform(runtime_platform),
    m_flags(flags)
{
}

c_tag_block_copy_paste_persist_context::operator c_tag_persist_context *(void)
{
    return this;
}

c_persist_stream * c_tag_block_copy_paste_persist_context::get_root_data_stream(void)
{
    return m_root_data_stream;
}

c_tag_field_editor_manager * c_tag_block_copy_paste_persist_context::get_editor_manager(void)
{
    return m_editor_manager;
}

c_tag_allocator * c_tag_block_copy_paste_persist_context::get_allocator(void)
{
    return m_allocator;
}

c_allocation_interface * c_tag_block_copy_paste_persist_context::get_scratch_allocator(void)
{
    return m_scratch_allocator;
}

c_tag_resource_persist_reader * c_tag_block_copy_paste_persist_context::get_resource_reader(void)
{
    return m_resource_reader;
}

c_tag_resource_persist_writer * c_tag_block_copy_paste_persist_context::get_resource_writer(void)
{
    return m_resource_writer;
}

e_runtime_platform_type c_tag_block_copy_paste_persist_context::get_runtime_platform(void)
{
    return m_runtime_platform;
}

bool c_tag_block_copy_paste_persist_context::editing(void)
{
    return m_flags.test(_tag_persist_editing_bit);
}

bool c_tag_block_copy_paste_persist_context::for_checkpoint(void)
{
    return m_flags.test(_tag_persist_for_checkpoint_bit);
}

c_tag_block_edit_context::c_tag_block_edit_context(
    c_tag_field_editor_manager * editor_manager,
    c_allocation_interface * scratch_allocator,
    c_tag_allocator * allocator,
    c_tag_resource_persist_reader * resource_reader,
    e_runtime_platform_type runtime_platform,
    c_tag_persist_flags flags) :
    m_editor_manager(editor_manager),
    m_scratch_allocator(scratch_allocator),
    m_allocator(allocator),
    m_resource_reader(resource_reader),
    m_resource_writer(NULL),
    m_runtime_platform(runtime_platform),
    m_flags(flags)
{
}

c_tag_block_edit_context::c_tag_block_edit_context(
    c_tag_field_editor_manager * editor_manager,
    c_allocation_interface * scratch_allocator,
    c_tag_allocator * allocator,
    c_tag_resource_persist_writer * resource_writer,
    e_runtime_platform_type runtime_platform,
    c_tag_persist_flags flags) :
    m_editor_manager(editor_manager),
    m_scratch_allocator(scratch_allocator),
    m_allocator(allocator),
    m_resource_reader(NULL),
    m_resource_writer(resource_writer),
    m_runtime_platform(runtime_platform),
    m_flags(flags)
{
}

c_allocation_interface * c_tag_block_edit_context::get_allocator(void) const
{
    return m_scratch_allocator;
}

c_tag_block_copy_paste_persist_context c_tag_block_edit_context::get_persist_context(c_persist_stream * stream) const
{
    return c_tag_block_copy_paste_persist_context(
        stream,
        m_editor_manager,
        m_allocator,
        m_scratch_allocator,
        m_resource_reader,
        m_resource_writer,
        m_runtime_platform,
        m_flags);
}

c_tag_block_copier::c_tag_block_copier(
    c_tag_block_layout_clipboard * layout_clipboard,
    c_tag_block_edit_context * edit_context,
    s_tag_block * block) :
    m_layout_clipboard(layout_clipboard),
    m_edit_context(edit_context),
    m_block(block)
{
}

bool c_tag_block_copier::write_layout(c_persist_stream * stream)
{
    return m_layout_clipboard->persist(stream, get_block_definition());
}

bool c_tag_block_copier::write_aggregate(c_persist_stream * stream)
{
    bool success = tag_block_save_into_context(get_block(), m_edit_context->get_persist_context(stream));
    return success;
}

s_tag_block_definition const * c_tag_block_copier::get_block_definition(void) const
{
    return m_block->definition;
}

s_tag_block * c_tag_block_copier::get_block(void)
{
    return m_block;
}

c_tag_block_paster::c_tag_block_paster(
    c_tag_block_layout_clipboard * layout_clipboard,
    c_tag_block_edit_context * edit_context,
    s_tag_block * block) :
    m_layout_clipboard(layout_clipboard),
    m_edit_context(edit_context),
    m_block(block)
{
}

c_tag_block_paster::~c_tag_block_paster(void)
{
}

bool c_tag_block_paster::read_layout(c_persist_stream * stream)
{
    return m_layout_clipboard->restore(stream, get_block()->definition);
}

bool c_tag_block_paster::read_aggregate(c_persist_stream * stream)
{
    bool success = tag_block_load_from_context(get_block(), m_edit_context->get_persist_context(stream));
    return success;
}

s_tag_block * c_tag_block_paster::get_block(void)
{
    return m_block;
}

bool tag_aggregate_copy_to_stream(
    c_basic_buffer<void> data,
    s_tag_struct_definition const * aggregate_definition,
    c_persist_stream * stream)
{
    c_tag_block_from_struct block(data.begin(), aggregate_definition);
    bool success = tag_block_copy_to_stream(&block, stream);
    return success;
}

bool tag_block_copy_to_stream(
    s_tag_block * block,
    c_persist_stream * stream)
{
    c_allocation_interface * allocator = g_heap_allocation;
    c_tag_allocator * tag_allocator = tag_groups_get_default_allocator();
    c_tag_field_editor_manager_default editor_manager;
    c_tag_resource_persist_manager_simple resource_persist_manager;
    c_default_tag_block_layout_clipboard default_layout_clipboard(allocator, block->definition);
    s_tag_block_copy_context context =
    {
        allocator,
        tag_allocator,
        &editor_manager,
        &resource_persist_manager,
        &default_layout_clipboard,
        get_runtime_platform_type(),
        c_tag_persist_flags::make_flag(_tag_persist_editing_bit)
    };
    bool result = tag_block_copy_to_stream_custom(block, stream, &context);
    return result;
}

bool tag_block_copy_to_stream_custom(
    s_tag_block * block,
    c_persist_stream * stream,
    s_tag_block_copy_context const * context)
{
    assert_tag_debug_untracked_jul_11_2011(507, context);
    c_tag_block_edit_context edit_context(
        context->editor_manager,
        context->scratch_allocator,
        context->tag_allocator,
        context->resource_writer,
        context->runtime_platform,
        context->flags);
    c_tag_block_copier copier(context->layout_clipboard, &edit_context, block);
    bool success = tag_block_archive(context->layout_clipboard, &copier, stream, _chunk_archive_action_save);
    return success;
}

bool tag_block_archive(
    c_tag_block_layout_clipboard * layout_clipboard,
    c_typed_pointer_holder object,
    c_persist_stream * stream,
    e_chunk_archive_action action)
{
    s_persist_archiver_holder section_archivers[2] =
    {
        s_persist_archiver_holder::make(
            create_agnostic_chunk_archiver(
                "tag block layout",
                layout_clipboard->get_chunk_tag(),
                layout_clipboard->get_chunk_version(),
                &c_tag_block_copier::write_layout,
                &c_tag_block_paster::read_layout)),
        s_persist_archiver_holder::make(
            create_agnostic_chunk_archiver(
                "tag block data",
                'cptd',
                1,
                &c_tag_block_copier::write_aggregate,
                &c_tag_block_paster::read_aggregate)),
    };
    c_chunk_with_sections_archiver archiver(
        "tag block copy paste archiver",
        'c&pt',
        1,
        section_archivers);
    return save_or_restore_with_archiver(&archiver, object, stream, action);
}

bool tag_aggregate_paste_from_stream(
    s_tag_struct_definition const * aggregate_definition,
    c_persist_stream * stream,
    s_tag_block * in_out_pasted_block)
{
    assert_tag_debug_untracked_jul_11_2011(522, in_out_pasted_block);
    assert_tag_debug_untracked_jul_11_2011(523, in_out_pasted_block->definition);
    vassert_tag_debug_untracked_jul_11_2011(
        524,
        in_out_pasted_block->definition->struct_definition == aggregate_definition,
        "in_out_pasted_block->definition->block_struct_definition==aggregate_definition");
    bool success = tag_block_paste_from_stream(stream, in_out_pasted_block);
    return success;
}

bool tag_block_paste_from_stream(
    c_persist_stream * stream,
    s_tag_block * out_pasted_block)
{
    assert_tag_debug_untracked_jul_11_2011(545, out_pasted_block);
    assert_tag_debug_untracked_jul_11_2011(546, out_pasted_block->definition);
    c_allocation_interface * allocator = g_heap_allocation;
    c_tag_allocator * tag_allocator = tag_groups_get_default_allocator();
    c_tag_field_editor_manager_default editor_manager;
    c_tag_resource_persist_manager_simple resource_persist_manager;
    c_default_tag_block_layout_clipboard default_layout_clipboard(allocator, out_pasted_block->definition);
    s_tag_block_paste_context context =
    {
        allocator,
        tag_allocator,
        &editor_manager,
        &resource_persist_manager,
        &default_layout_clipboard,
        get_runtime_platform_type(),
        c_tag_persist_flags::make_flag(_tag_persist_editing_bit)
    };
    bool result = tag_block_paste_from_stream_custom(stream, out_pasted_block, &context);
    return result;
}

bool tag_block_paste_from_stream_custom(
    c_persist_stream * stream,
    s_tag_block * out_pasted_block,
    s_tag_block_paste_context const * context)
{
    assert_tag_debug_untracked_jul_11_2011(579, context);
    c_tag_block_edit_context edit_context(
        context->editor_manager,
        context->scratch_allocator,
        context->tag_allocator,
        context->resource_reader,
        context->runtime_platform,
        context->flags);
    c_tag_block_paster paster(context->layout_clipboard, &edit_context, out_pasted_block);
    bool success = tag_block_archive(context->layout_clipboard, &paster, stream, _chunk_archive_action_restore);
    return success;
}

/* ---------- private code */
