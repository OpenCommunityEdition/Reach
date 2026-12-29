/* ---------- headers */

#include "omaha\gpu_particle\beam_gpu.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\hs\hs_globals_external.h"
#include "omaha\memory\data_debug.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\rasterizer\rasterizer_surfaces.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\sky_atm\atmosphere.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\gpu_particle\\beam_gpu.cpp"

/* ---------- constants */

bool const c_beam_gpu::s_update_vertex_shader_constant_list::x_in_place[k_count] =
{
    false,
    false,
    false,
    true,
    true,
    true,
    false,
};

long const c_beam_gpu::s_update_vertex_shader_constant_list::x_names[k_count] =
{
    0x001A0000,
    0x001A000B,
    0x001A0001,
    0x001A0002,
    0x001A0003,
    0x001A0004,
    0x001A000C,
};

bool const c_beam_gpu::s_render_vertex_shader_constant_list::x_in_place[k_count] =
{
    false,
    false,
};

long const c_beam_gpu::s_render_vertex_shader_constant_list::x_names[k_count] =
{
    0x001A000B,
    0x001A0001,
};

e_effect_holdback_type const c_beam_gpu::x_holdback_type = _effect_holdback_type_beam;
e_effect_holdback_type const c_beam_gpu::s_row::x_holdback_type = _effect_holdback_type_beam_profile_row;

/* ---------- definitions */

/* ---------- prototypes */

/* ---------- globals */

unsigned long c_beam_gpu::x_overall_profile_count;
bool c_beam_gpu::x_debug_synchronous;
t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_beam_gpu::__tls_set_x_data_array_manager> c_beam_gpu::x_data_array_manager;
t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_beam_gpu::s_row::__tls_set_x_data_array_manager> c_beam_gpu::s_row::x_data_array_manager;
t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_beam_gpu::__tls_set_x_gamestate_storage_manager> c_beam_gpu::x_gamestate_storage_manager;
s_gpu_buffer<_vertex_buffer_declaration_beam_storage, 16, 160> c_beam_gpu::x_overall_storage;
c_beam_gpu::s_layout c_beam_gpu::x_layout;
s_gpu_shader_pair<c_beam_gpu::s_update_vertex_shader_constant_list, s_gpu_empty_constant_list> c_beam_gpu::x_update_shader_pair(c_rasterizer_globals::_shader_beam_update, _vertex_type_beam);
s_gpu_global_vertex_shader<c_beam_gpu::s_render_vertex_shader_constant_list> c_beam_gpu::x_render_vertex_shader(_vertex_type_beam);
__declspec(thread) s_data_array * c_beam_gpu::x_data_array;
__declspec(thread) s_data_array * c_beam_gpu::s_row::x_data_array;
__declspec(thread) void * c_beam_gpu::x_gamestate_storage;

/* ---------- public code */

void c_beam_gpu::shell_initialize(void)
{
    initialize_layout();
}

void c_beam_gpu::initialize_for_game(void)
{
    vassert_tag_debug_untracked_jul_11_2011(103, x_data_array == NULL, "c_beam_gpu::initialize_for_game - already initialized");
    vassert_tag_debug_untracked_jul_11_2011(104, s_row::x_data_array == NULL, "c_beam_gpu::initialize_for_game - already initialized");
    x_data_array = data_new("c_beam_gpu", k_max_allowed, sizeof(c_beam_gpu), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 106, &x_data_array_manager);
    x_data_array = data_new("c_beam_gpu::s_row", s_row::k_max_allowed, sizeof(s_row), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 107, &s_row::x_data_array_manager);
    x_gamestate_storage = x_gamestate_storage_manager.reserve_memory(
        "c_particle_emitter_gpu",
        "x_gamestate_storage",
        (x_overall_storage.get_buffer_size() + ((1UL << x_overall_storage.get_buffer_alignment_bits()) - 1)) & ~((1UL << x_overall_storage.get_buffer_alignment_bits()) - 1),
        x_overall_storage.get_buffer_alignment_bits());
    initialize_data_buffers();
    assert_tag_debug_untracked_jul_11_2011(119, s_pc_proxy::s_overall_storage::get_buffer_alignment_bits()== s_gamestate_proxy::x_overall_storage.get_buffer_alignment_bits());
    assert_tag_debug_untracked_jul_11_2011(120, s_pc_proxy::s_overall_storage::get_buffer_size()== s_gamestate_proxy::x_overall_storage.get_buffer_size());
}

void c_beam_gpu::initialize_for_map(void)
{
    initialize_shaders();
    vassert_tag_debug_untracked_jul_11_2011(128, x_data_array != NULL, "c_beam_gpu::initialize_for_map - not initialized");
    vassert_tag_debug_untracked_jul_11_2011(129, s_row::x_data_array != NULL, "c_beam_gpu::initialize_for_map - not initialized");
    data_make_valid(x_data_array);
    data_make_valid(s_row::x_data_array);
}

void c_beam_gpu::dispose_from_map(void)
{
    vassert_tag_debug_untracked_jul_11_2011(137, s_row::x_data_array != NULL, "c_beam_gpu::dispose_from_map - not initialized");
    vassert_tag_debug_untracked_jul_11_2011(138, x_data_array != NULL, "c_beam_gpu::dispose_from_map - not initialized");
    data_make_invalid(s_row::x_data_array);
    data_make_invalid(x_data_array);
    dispose_shaders();
}

void c_beam_gpu::dispose_from_game(void)
{
    vassert_tag_debug_untracked_jul_11_2011(148, s_row::x_data_array != NULL, "c_beam_gpu::dispose_from_game - not initialized");
    vassert_tag_debug_untracked_jul_11_2011(149, x_data_array != NULL, "c_beam_gpu::dispose_from_game - not initialized");
    s_row::x_data_array = NULL;
    x_data_array = NULL;
}

void c_beam_gpu::reset(void)
{
    dispose_shaders();
    initialize_shaders();
}

long c_beam_gpu::create(unsigned char priority, long beam_index)
{
    static bool x_last_allocation_succeeded[k_effect_priority_max];

    vassert_tag_debug_untracked_jul_11_2011(170,
        static_cast<unsigned long>(x_data_array->actual_count + 1) <=
        static_cast<s_effect_component_holdbacks::s_holdback const *>(
            tag_block_get_element_with_size(
                &static_cast<s_effect_component_holdbacks const *>(
                    tag_block_get_element_with_size(&effect_globals->holdbacks, x_holdback_type, sizeof(s_effect_component_holdbacks)))->priorities,
                priority,
                sizeof(s_effect_component_holdbacks::s_holdback)))->available_count,
        "(((x_data_array->actual_count + 1<= (((s_effect_component_holdbacks::s_holdback *)tag_block_get_element_with_size(&((((s_effect_component_holdbacks *)tag_block_get_element_with_size(&(effect_globals)->m_component_holdbacks, (x_holdback_type), sizeof(s_effect_component_holdbacks)))))->m_holdbacks, ((priority)), sizeof(s_effect_component_holdbacks::s_holdback))))->m_budget)))");

    long datum_index = datum_new(x_data_array);
    assert_tag_debug_untracked_jul_11_2011(173, datum_index!= NONE);

    c_beam_gpu * beam_gpu = get(datum_index);
    beam_gpu->m_beam_index = beam_index;

    c_beam const * beam = c_beam::get(beam_gpu->m_beam_index);
    if (beam == NULL)
    {
        generate_event(_event_critical, "effects:gpu: Got NULL c_beam in c_beam_gpu::create");
    }
    c_beam_definition const * beam_definition = beam->get_definition();
    if (beam_definition == NULL)
    {
        generate_event(_event_critical, "effects:gpu: Got NULL c_beam_definition in c_beam_gpu::create");
    }

    beam_gpu->m_row_head = NONE;
    beam_gpu->m_flags = 0;

    long max_profile_count = (beam_definition->get_max_profile_count() > k_max_profiles_per_instance)
        ? k_max_profiles_per_instance
        : static_cast<long>(beam_definition->get_max_profile_count());
    for (unsigned long profile_count = 0; profile_count < static_cast<unsigned long>(max_profile_count); profile_count += k_profiles_per_row)
    {
        long new_row_head = s_row::create(priority, beam_gpu->m_row_head);
        if (new_row_head != NONE)
        {
            beam_gpu->m_row_head = new_row_head;
        }
        else
        {
            e_event_level event_level = x_last_allocation_succeeded[priority] ? _event_warning : _event_message;
            x_last_allocation_succeeded[priority] = false;
            generate_event(event_level, "effects:beams:Failed to allocate enough profiles for '%s', priority '%s' in c_beam_gpu::create", beam->get_name(), effect_globals_get_priority_name(priority));
            data_dump<c_beam_gpu>(x_data_array, "effects:beams:", event_level);
            destroy(datum_index);
            return NONE;
        }
    }
    x_last_allocation_succeeded[priority] = true;
    return datum_index;
}

void c_beam_gpu::destroy(long datum_index)
{
    if (datum_index == NONE)
    {
        return;
    }
    c_beam_gpu * beam_gpu = get(datum_index);
    s_row::destroy(beam_gpu->m_row_head, true);
    beam_gpu->m_row_head = NONE;
    beam_gpu->m_flags = 0;
    datum_delete(x_data_array, datum_index);
}

char const * c_beam_gpu::get_name(void) const
{
    return c_beam::get(m_beam_index)->get_name();
}

char const * c_beam_gpu::get_profile_name(void) const
{
    return tag_name_strip_path(get_name());
}

long c_beam_gpu::s_row::create(unsigned char priority, long next_index)
{
    static bool x_last_allocation_succeeded[k_effect_priority_max];

    long datum_index = NONE;
    if (static_cast<unsigned long>(x_data_array->actual_count + 1) <=
        static_cast<unsigned long>(static_cast<s_effect_component_holdbacks::s_holdback const *>(
            tag_block_get_element_with_size(
                &static_cast<s_effect_component_holdbacks const *>(
                    tag_block_get_element_with_size(&effect_globals->holdbacks, x_holdback_type, sizeof(s_effect_component_holdbacks)))->priorities,
                priority,
                sizeof(s_effect_component_holdbacks::s_holdback)))->available_count))
    {
        datum_index = datum_new(x_data_array);
        assert_tag_debug_untracked_jul_11_2011(247, datum_index!= NONE);

        s_row * row = get(datum_index);
        row->m_row = static_cast<unsigned short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index));
        row->m_prev = NONE;
        row->m_next = next_index;
        s_row * next = try_get(next_index);
        if (next != NULL)
        {
            next->m_prev = datum_index;
        }
        x_last_allocation_succeeded[priority] = true;
    }
    return datum_index;
}

void c_beam_gpu::s_row::destroy(long row_index, bool recursive)
{
    if (row_index == NONE)
    {
        return;
    }
    s_row const * row = get(row_index);
    if (row->m_prev != NONE)
    {
        s_row * prev = get(row->m_prev);
        if (prev == NULL)
        {
            static char const k_beam_row_array_corruption[] = "effects:gpu: Beam row array corruption!";
            generate_event(_event_critical, k_beam_row_array_corruption);
        }
        prev->m_next = row->m_next;
    }
    if (row->m_next != NONE)
    {
        s_row * next = get(row->m_next);
        if (next == NULL)
        {
            static char const k_beam_row_array_corruption[] = "effects:gpu: Beam row array corruption!";
            generate_event(_event_critical, k_beam_row_array_corruption);
        }
        next->m_prev = row->m_prev;
    }
    if (recursive)
    {
        destroy(row->m_next, true);
    }
    datum_delete(x_data_array, row_index);
}

void c_beam_gpu::initialize_layout(void)
{
    x_layout.initialize(_vertex_type_beam, &x_overall_storage);
}

void c_beam_gpu::initialize_data_buffers(void)
{
}

void c_beam_gpu::initialize_gamestate_data_buffers(void)
{
    assert_tag_debug_untracked_jul_11_2011(345, x_gamestate_storage);
    x_overall_storage.create_in_place(x_gamestate_storage);
    x_layout.initialize_data_buffers(&x_overall_storage);
}

void c_beam_gpu::initialize_shaders(void)
{
    x_update_shader_pair.initialize();
}

void c_beam_gpu::dispose_shaders(void)
{
    x_update_shader_pair.dispose();
    x_render_vertex_shader.dispose();
}

void c_beam_gpu::frame_advance_all(float delta_time)
{
    static bool enable_beam_update = true;
    if (!enable_beam_update)
    {
        return;
    }
    if (!data_is_empty(x_data_array))
    {
        c_profile_render_section_scope profile_render_section_scope("beam_frame_advance", _rasterizer_profile_element_effects);
        c_surface::set(0, static_cast<e_surface>(0));
        c_rasterizer_states::set_color_write_enable(0, 0);
        c_surface::set(1, static_cast<e_surface>(0));
        c_surface::set(2, static_cast<e_surface>(0));
        c_rasterizer_shaders::set_vertex_stream(&x_overall_storage.m_buffer);
        x_update_shader_pair.set_shader_pair();
        c_rasterizer_shaders::begin_export(0, &x_overall_storage.m_buffer);
        x_layout.set_memexport(x_update_shader_pair.m_vertex_shader.get_constant_table());

        c_beam_states beam_states;
        c_data_iterator<c_beam_gpu> iterator;
        iterator.begin(x_data_array);
        while (iterator.next())
        {
            c_beam_gpu * beam_gpu = iterator.get_datum();
            beam_gpu->frame_advance(delta_time, &beam_states);
        }
        c_rasterizer_shaders::end_export(0, &x_overall_storage.m_buffer);
        x_update_shader_pair.unset_shader_pair();
        c_rasterizer::insert_fence();
    }
}

void c_beam_gpu::frame_advance(float delta_time, c_beam_states * beam_states)
{
    static bool enable_beam_update = true;
    if (!enable_beam_update)
    {
        return;
    }
    if (m_row_head == NONE)
    {
        return;
    }
    {
        c_beam const * beam = c_beam::get(m_beam_index);
        c_render_section_scope<c_beam_gpu> profile_render_section_scope(this);

        long profile_count = (((beam->get_profile_count() > k_max_profiles_per_instance) ? k_max_profiles_per_instance : beam->get_profile_count()) > 2)
            ? ((beam->get_profile_count() > k_max_profiles_per_instance) ? k_max_profiles_per_instance : beam->get_profile_count())
            : 2;

        beam_states->set_beam_system(beam->get_parent_location()->get_parent_system());
        beam_states->set_beam_location(beam->get_parent_location());
        beam_states->set_beam(beam);

        x_update_shader_pair.m_vertex_shader.get_constant_table()->set_struct(s_update_vertex_shader_constant_list::_hidden_from_compiler, &g_hidden_from_compiler);
        set_shader_functions(x_update_shader_pair.m_vertex_shader.get_constant_table());
        set_shader_state(x_update_shader_pair.m_vertex_shader.get_constant_table(), beam_states, profile_count);
        set_shader_strip(x_update_shader_pair.m_vertex_shader.get_constant_table());

        c_rasterizer::draw_primitive(_primitive_type_point_list, 0, profile_count);
        if (x_debug_synchronous)
        {
            c_rasterizer::wait_for_gpu_idle();
        }
        x_overall_profile_count += static_cast<unsigned long>(profile_count);
    }
}

void c_beam_gpu::render(c_beam_states const * beam_states) const
{
    static bool enable_beam_render = true;
    if (!enable_beam_render)
    {
        return;
    }
    if (m_row_head == NONE)
    {
        return;
    }
    {
        c_beam const * beam = c_beam::get(m_beam_index);
        if (beam == NULL)
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_beam in c_beam_gpu::render");
        }
        c_beam_definition const * beam_definition = beam->get_definition();
        if (beam_definition == NULL)
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_beam_definition in c_beam_gpu::render");
        }
        c_render_section_scope<c_beam_gpu> profile_render_section_scope(this);

        c_rasterizer_shaders::set_vertex_stream(&x_overall_storage.m_buffer);

        long profile_count = (((beam->get_profile_count() > k_max_profiles_per_instance) ? k_max_profiles_per_instance : beam->get_profile_count()) > 2)
            ? ((beam->get_profile_count() > k_max_profiles_per_instance) ? k_max_profiles_per_instance : beam->get_profile_count())
            : 2;

        long primitive_count = 2 * profile_count - 2;
        long vertices_per_strip = 2 * profile_count;
        unsigned long strip_count = 0;
        switch (beam_definition->get_profile_type())
        {
        case c_beam_definition::_profile_ribbon:
            strip_count = 1;
            break;
        case c_beam_definition::_profile_cross:
            strip_count = 2;
            break;
        case c_beam_definition::_profile_ngon:
            strip_count = beam_definition->get_ngon_sides();
            break;
        default:
            halt_tag_debug_untracked_jul_11_2011(681, "unreachable");
            break;
        }

        c_atmosphere_fog_interface::enable_atmosphere(_atmosphere_constants_type_none, beam_definition->get_fogged());

        e_cull_mode old_cull_mode;
        if (beam_definition->get_double_sided())
        {
            old_cull_mode = c_rasterizer_states::get_cull_mode();
            c_rasterizer_states::set_cull_mode(_cull_mode_off);
        }

        c_render_method_shader_beam const * render_method = beam_definition->get_shader();
        if (!x_render_vertex_shader.is_initialized())
        {
            x_render_vertex_shader.initialize(&render_method->definition);
        }

        set_shader_state(x_render_vertex_shader.get_constant_table(), beam_states, profile_count);
        set_shader_strip(x_render_vertex_shader.get_constant_table());

        render_method_submit_valid(true);
        if (render_method_submit(beam->get_parent_location()->get_parent_system()->get_definition_tag_index(), render_method, _vertex_type_beam, _transfer_vertex_none, _entry_point_default))
        {
            if (render_debug_effect_toggle_beam_mode == 1 || render_debug_effect_toggle_beam_mode == 2)
            {
                for (long strip_index = 0; static_cast<unsigned long>(strip_index) < strip_count; ++strip_index)
                {
                    c_rasterizer::draw_primitive(_primitive_type_triangle_strip, strip_index * vertices_per_strip, primitive_count);
                }
            }
            if (render_debug_effect_toggle_beam_mode == 2 || render_debug_effect_toggle_beam_mode == 3)
            {
                c_rasterizer_states::set_fill_mode(static_cast<e_fill_mode>(37));
                for (long strip_index = 0; static_cast<unsigned long>(strip_index) < strip_count; ++strip_index)
                {
                    c_rasterizer_shaders::set_explicit_pixel_shader(c_rasterizer_globals::_shader_debug_beam, _entry_point_default);
                    vector4d color = { 0.0f, 1.0f, 0.0f, 1.0f };
                    c_rasterizer_shaders::set_pixel_shader_constant(58, 1, &color);
                    c_rasterizer::draw_primitive(_primitive_type_triangle_strip, strip_index * vertices_per_strip, primitive_count);
                }
                c_rasterizer_states::set_fill_mode(static_cast<e_fill_mode>(0));
            }
            if (x_debug_synchronous)
            {
                c_rasterizer::wait_for_gpu_idle();
            }
        }
        else
        {
            generate_event(_event_error, "effects:gpu: Failure of render_method_submit from c_beam_gpu::render");
        }
        if (beam_definition->get_double_sided())
        {
            c_rasterizer_states::set_cull_mode(old_cull_mode);
        }
        render_method_submit_valid(false);
    }
}

/* ---------- private code */

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
