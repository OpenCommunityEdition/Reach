/* ---------- headers */

#include "omaha\gpu_particle\contrail_gpu.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\effects\effect_definitions.h"
#include "omaha\math\real_math.h"
#include "omaha\rasterizer\rasterizer_profile.h"
#include "omaha\rasterizer\rasterizer_states.h"
#include "omaha\render_methods\render_method_submit.h"
#include "omaha\sky_atm\atmosphere.h"
#include "omaha\tag_files\tag_groups.h"

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\gpu_particle\\contrail_gpu.cpp"

/* ---------- constants */

/* ---------- definitions */

extern s_render_time g_render_time;
extern long render_debug_effect_toggle_contrail_mode;
extern bool render_debug_pix_events;
extern bool g_rasterizer_pix_begin_named_event_enabled;
extern unsigned long g_rasterizer_pix_color;
extern char const * tag_get_name(long tag_index);
extern char const * tag_name_strip_path(char const * name);

inline void c_rasterizer_shaders::end_vertex_shader_constant(void)
{
    c_rasterizer::get_device()->GpuEndVertexShaderConstantF4();
}

inline char const * c_contrail_system::get_name(void) const
{
    return tag_get_name(static_cast<long>(m_definition_index));
}

inline c_contrail_system * c_contrail_system::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_contrail_system, datum_index);
}

inline c_contrail_location * c_contrail_location::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_contrail_location, datum_index);
}

inline c_contrail * c_contrail::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_contrail, datum_index);
}

inline c_contrail_definition const * c_contrail::get_definition(void) const
{
    c_contrail_system_definition const * system_definition = get_parent_location()->get_parent_system()->get_definition();
    return system_definition->get_contrail_definition(m_definition_block_index);
}

template<typename t_owner>
c_render_section_scope<t_owner>::c_render_section_scope(t_owner const * owner)
{
    if (render_debug_pix_events)
    {
        PIXBeginNamedEvent(g_rasterizer_profile_pix_colors[0], owner->get_profile_name());
    }
}

template<typename t_owner>
c_render_section_scope<t_owner>::~c_render_section_scope(void)
{
    if (render_debug_pix_events)
    {
        PIXEndNamedEvent();
    }
}

template<typename t_datum>
void data_dump(s_data_array const * data, char const * prefix, e_event_level level);

template<typename t_datum>
void data_dump(s_data_array const * data, char const * prefix, e_event_level level, bool force_dump);

/* ---------- globals */

bool const c_contrail_gpu::s_spawn_vertex_shader_constant_list::x_in_place[k_count] = { false };
bool const c_contrail_gpu::s_update_vertex_shader_constant_list::x_in_place[k_count] = { false, false, true, true, true };
bool const c_contrail_gpu::s_render_vertex_shader_constant_list::x_in_place[k_count] = { false, false };

long const c_contrail_gpu::s_spawn_vertex_shader_constant_list::x_names[k_count] = { 0x001A0000 };
long const c_contrail_gpu::s_update_vertex_shader_constant_list::x_names[k_count] = { 0x001A0000, 0x001A0001, 0x001A0002, 0x001A0003, 0x001A0004 };
long const c_contrail_gpu::s_render_vertex_shader_constant_list::x_names[k_count] = { 0x001A0001, 0x001A000B };

e_effect_holdback_type const c_contrail_gpu::x_holdback_type = _effect_holdback_type_contrail;
e_effect_holdback_type const c_contrail_gpu::x_queue_holdback_type = _effect_holdback_type_contrail_queue;
e_effect_holdback_type const c_contrail_gpu::s_row::x_holdback_type = _effect_holdback_type_contrail_profile_row;

unsigned long c_contrail_gpu::x_overall_profile_count;
unsigned long c_contrail_gpu::x_spawning_profile_count;
bool c_contrail_gpu::x_queued_buffer_locked;
bool c_contrail_gpu::x_debug_synchronous;

__declspec(thread) s_data_array * c_contrail_gpu::x_data_array;
__declspec(thread) s_data_array * c_contrail_gpu::s_row::x_data_array;
__declspec(thread) void * c_contrail_gpu::x_gamestate_storage;

t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_contrail_gpu::__tls_set_x_data_array_manager> c_contrail_gpu::x_data_array_manager;
t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_contrail_gpu::s_row::__tls_set_x_data_array_manager> c_contrail_gpu::s_row::x_data_array_manager;
t_restricted_allocation_manager<k_game_state_render_region, NULL, NULL, &c_contrail_gpu::__tls_set_x_gamestate_storage_manager> c_contrail_gpu::x_gamestate_storage_manager;

s_gpu_buffer<_vertex_buffer_declaration_contrail_storage, 16, 160> c_contrail_gpu::x_overall_storage;
c_contrail_gpu::s_queued_buffer_system c_contrail_gpu::x_queued_buffer_system;
c_contrail_gpu::s_layout c_contrail_gpu::x_layout;
s_gpu_shader_pair<c_contrail_gpu::s_spawn_vertex_shader_constant_list, s_gpu_empty_constant_list> c_contrail_gpu::x_spawn_shader_pair(c_rasterizer_globals::_shader_contrail_spawn, static_cast<e_vertex_type>(11));
s_gpu_shader_pair<c_contrail_gpu::s_update_vertex_shader_constant_list, s_gpu_empty_constant_list> c_contrail_gpu::x_update_shader_pair(c_rasterizer_globals::_shader_contrail_update, static_cast<e_vertex_type>(11));
s_gpu_global_vertex_shader<c_contrail_gpu::s_render_vertex_shader_constant_list> c_contrail_gpu::x_render_vertex_shader(static_cast<e_vertex_type>(11));

/* ---------- public code */

unsigned long c_contrail_gpu::s_pc_proxy::s_overall_storage::get_buffer_size(void)
{
    return 163840;
}

unsigned long c_contrail_gpu::s_pc_proxy::s_overall_storage::get_buffer_alignment_bits(void)
{
    return 7;
}

void c_contrail_gpu::shell_initialize(void)
{
    initialize_layout();
}

void c_contrail_gpu::initialize_for_game(void)
{
    vassert_tag_debug_untracked_jul_11_2011(115, x_data_array == NULL, "c_contrail_gpu::initialize_for_game - already initialized");
    vassert_tag_debug_untracked_jul_11_2011(116, s_row::x_data_array == NULL, "c_contrail_gpu::initialize_for_game - already initialized");
    x_data_array = data_new("c_contrail_gpu", k_max_allowed, sizeof(c_contrail_gpu), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 119, &x_data_array_manager);
    x_data_array = data_new("c_contrail_gpu::s_row", s_row::k_max_allowed, sizeof(s_row), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 120, &s_row::x_data_array_manager);

    x_gamestate_storage = x_gamestate_storage_manager.reserve_memory(
        "c_particle_emitter_gpu",
        "x_gamestate_storage",
        (x_overall_storage.get_buffer_size() + ((1UL << x_overall_storage.get_buffer_alignment_bits()) - 1UL)) & ~((1UL << x_overall_storage.get_buffer_alignment_bits()) - 1UL),
        static_cast<long>(x_overall_storage.get_buffer_alignment_bits()));

    initialize_data_buffers();
    vassert_tag_debug_untracked_jul_11_2011(132, s_pc_proxy::s_overall_storage::get_buffer_alignment_bits() == x_overall_storage.get_buffer_alignment_bits(), "s_pc_proxy::s_overall_storage::get_buffer_alignment_bits()== s_gamestate_proxy::x_overall_storage.get_buffer_alignment_bits()");
    vassert_tag_debug_untracked_jul_11_2011(133, s_pc_proxy::s_overall_storage::get_buffer_size() == x_overall_storage.get_buffer_size(), "s_pc_proxy::s_overall_storage::get_buffer_size()== s_gamestate_proxy::x_overall_storage.get_buffer_size()");
}

void c_contrail_gpu::initialize_for_map(void)
{
    initialize_shaders();
    x_queued_buffer_system.reset_active();
    assert_tag_debug_untracked_jul_11_2011(142, !x_queued_buffer_locked);
    vassert_tag_debug_untracked_jul_11_2011(144, x_data_array != NULL, "c_contrail_gpu::initialize_for_map - not initialized");
    vassert_tag_debug_untracked_jul_11_2011(145, s_row::x_data_array != NULL, "c_contrail_gpu::initialize_for_map - not initialized");
    data_make_valid(x_data_array);
    data_make_valid(s_row::x_data_array);
}

void c_contrail_gpu::dispose_from_map(void)
{
    vassert_tag_debug_untracked_jul_11_2011(153, s_row::x_data_array != NULL, "c_contrail_gpu::dispose_from_map - not initialized");
    vassert_tag_debug_untracked_jul_11_2011(154, x_data_array != NULL, "c_contrail_gpu::dispose_from_map - not initialized");
    data_make_invalid(s_row::x_data_array);
    data_make_invalid(x_data_array);
    x_queued_buffer_system.reset_active();
    assert_tag_debug_untracked_jul_11_2011(160, !x_queued_buffer_locked);
    dispose_shaders();
}

void c_contrail_gpu::dispose_from_game(void)
{
    vassert_tag_debug_untracked_jul_11_2011(167, s_row::x_data_array != NULL, "c_contrail_gpu::dispose_from_game - not initialized");
    vassert_tag_debug_untracked_jul_11_2011(168, x_data_array != NULL, "c_contrail_gpu::dispose_from_game - not initialized");
    s_row::x_data_array = NULL;
    x_data_array = NULL;
}

void c_contrail_gpu::reset(void)
{
    dispose_shaders();
    initialize_shaders();
}

long c_contrail_gpu::create(unsigned char priority, long contrail_index)
{
    vassert_tag_debug_untracked_jul_11_2011(187, static_cast<unsigned long>(x_data_array->actual_count + 1) <= static_cast<unsigned long>(static_cast<s_effect_component_holdbacks::s_holdback *>(tag_block_get_element_with_size(&static_cast<s_effect_component_holdbacks *>(tag_block_get_element_with_size(&effect_globals->holdbacks, x_holdback_type, sizeof(s_effect_component_holdbacks)))->priorities, priority, sizeof(s_effect_component_holdbacks::s_holdback)))->available_count), "(((x_data_array->actual_count + 1<= (((s_effect_component_holdbacks::s_holdback *)tag_block_get_element_with_size(&((((s_effect_component_holdbacks *)tag_block_get_element_with_size(&(effect_globals)->m_component_holdbacks, (x_holdback_type), sizeof(s_effect_component_holdbacks)))))->m_holdbacks, ((priority)), sizeof(s_effect_component_holdbacks::s_holdback))))->m_budget)))");
    long datum_index = datum_new(x_data_array);
    vassert_tag_debug_untracked_jul_11_2011(190, datum_index != NONE, "datum_index!= NONE");
    c_contrail_gpu * contrail_gpu = get(datum_index);
    contrail_gpu->m_contrail_index = contrail_index;
    contrail_gpu->m_row_head = NONE;
    contrail_gpu->m_profile_count = 0;
    contrail_gpu->m_flags = 0;
    return datum_index;
}

c_contrail_gpu * c_contrail_gpu::get(long datum_index)
{
    return DATUM_GET(x_data_array, c_contrail_gpu, datum_index);
}

void c_contrail_gpu::destroy(long datum_index)
{
    if (datum_index == NONE)
    {
        return;
    }
    c_contrail_gpu * contrail_gpu = get(datum_index);
    s_row::destroy(contrail_gpu->m_row_head, true);
    contrail_gpu->m_row_head = NONE;
    contrail_gpu->m_profile_count = 0;
    contrail_gpu->m_flags = 0;
    datum_delete(x_data_array, datum_index);
}

char const * c_contrail_gpu::get_name(void) const
{
    return c_contrail::get(m_contrail_index)->get_name();
}

char const * c_contrail_gpu::get_profile_name(void) const
{
    return tag_name_strip_path(get_name());
}

char const * c_contrail_gpu::s_row::get_name(void)
{
    return "I don't have a name";
}

long c_contrail_gpu::s_row::get_last_allocated(void) const
{
    return k_profiles_per_row * m_row + m_used_count - 1;
}

long c_contrail_gpu::s_row::get_used_start(void) const
{
    return k_profiles_per_row * m_row;
}

long c_contrail_gpu::s_row::get_used_count(void) const
{
    return m_used_count;
}

c_contrail_gpu::s_row * c_contrail_gpu::s_row::get(long datum_index)
{
    return DATUM_GET(x_data_array, s_row, datum_index);
}

c_contrail_gpu::s_row * c_contrail_gpu::s_row::try_get(long datum_index)
{
    return static_cast<s_row *>(datum_try_and_get(x_data_array, datum_index));
}

long c_contrail_gpu::s_row::create(unsigned char priority, long next_index)
{
    long datum_index = NONE;
    static bool x_last_allocation_succeeded[k_effect_priority_max];

    if (static_cast<unsigned long>(x_data_array->actual_count + 1) <= static_cast<unsigned long>(static_cast<s_effect_component_holdbacks::s_holdback *>(tag_block_get_element_with_size(&static_cast<s_effect_component_holdbacks *>(tag_block_get_element_with_size(&effect_globals->holdbacks, x_holdback_type, sizeof(s_effect_component_holdbacks)))->priorities, priority, sizeof(s_effect_component_holdbacks::s_holdback)))->available_count))
    {
        datum_index = datum_new(x_data_array);
        vassert_tag_debug_untracked_jul_11_2011(237, datum_index != NONE, "datum_index!= NONE");
        s_row * row = get(datum_index);
        row->m_row = static_cast<unsigned short>(DATUM_INDEX_TO_ABSOLUTE_INDEX(datum_index));
        row->m_used_count = 0;
        row->m_prev = NONE;
        row->m_next = next_index;
        row->m_lifespan = 0.0f;
        s_row * next = try_get(next_index);
        if (next != NULL)
        {
            next->m_prev = datum_index;
        }
        x_last_allocation_succeeded[priority] = true;
    }
    else
    {
        e_event_level event_level = x_last_allocation_succeeded[priority] ? _event_warning : _event_message;
        x_last_allocation_succeeded[priority] = false;
        generate_event(event_level, "effects:contrails:Failed to allocate enough profiles, priority '%s' in c_contrail_gpu::s_row::create", effect_globals_get_priority_name(priority));
        data_dump<s_row>(x_data_array, "effects:contrails: ", event_level);
    }
    return datum_index;
}

void c_contrail_gpu::s_row::destroy(long row_index, bool recursive)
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
            generate_event(_event_critical, "effects:gpu: Contrail row array corruption!");
        }
        prev->m_next = row->m_next;
    }
    if (row->m_next != NONE)
    {
        s_row * next = get(row->m_next);
        if (next == NULL)
        {
            generate_event(_event_critical, "effects:gpu: Contrail row array corruption!");
        }
        next->m_prev = row->m_prev;
    }
    if (recursive)
    {
        destroy(row->m_next, true);
    }
    datum_delete(x_data_array, row_index);
}

void c_contrail_gpu::s_row::__tls_set_x_data_array_manager(void * new_address)
{
    data_set_new_base_address(&x_data_array, static_cast<s_data_array *>(new_address));
}

void c_contrail_gpu::__tls_set_x_data_array_manager(void * new_address)
{
    data_set_new_base_address(&x_data_array, static_cast<s_data_array *>(new_address));
}

void c_contrail_gpu::__tls_set_x_gamestate_storage_manager(void * new_address)
{
    if (new_address != x_gamestate_storage && new_address != NULL)
    {
        x_gamestate_storage = new_address;
        initialize_gamestate_data_buffers();
    }
}

c_contrail_gpu::s_layout::s_layout(void) :
    m_pos_storage(_rasterizer_vertex_attribute_position, 0),
    m_vel_storage(_rasterizer_vertex_attribute_position, 1),
    m_rnd_storage(_rasterizer_vertex_attribute_position, 2),
    m_misc_storage_4x16f(_rasterizer_vertex_attribute_texcoord, 0),
    m_misc_storage_4x16un(_rasterizer_vertex_attribute_texcoord, 2),
    m_misc_storage_2x16f(_rasterizer_vertex_attribute_texcoord, 3),
    m_col_storage(_rasterizer_vertex_attribute_color, 0),
    m_col2_storage(_rasterizer_vertex_attribute_color, 1)
{
    _m_generic_storage[_state_pos] = &m_pos_storage;
    _m_generic_storage[_state_vel] = &m_vel_storage;
    _m_generic_storage[_state_rnd] = &m_rnd_storage;
    _m_generic_storage[_state_misc_4x16f] = &m_misc_storage_4x16f;
    _m_generic_storage[_state_misc_4x16un] = &m_misc_storage_4x16un;
    _m_generic_storage[_state_misc_2x16f] = &m_misc_storage_2x16f;
    _m_generic_storage[_state_col] = &m_col_storage;
    _m_generic_storage[_state_col2] = &m_col2_storage;
}

void c_contrail_gpu::initialize_layout(void)
{
    x_layout.initialize(static_cast<e_vertex_type>(11), &x_overall_storage);
    x_queued_buffer_system.initialize_layout(static_cast<e_vertex_type>(11));
    assert_tag_debug_untracked_jul_11_2011(320, !x_queued_buffer_locked);
}

void c_contrail_gpu::initialize_data_buffers(void)
{
    x_queued_buffer_system.initialize_data_buffers();
    assert_tag_debug_untracked_jul_11_2011(337, !x_queued_buffer_locked);
}

void c_contrail_gpu::initialize_gamestate_data_buffers(void)
{
    assert_tag_debug_untracked_jul_11_2011(344, x_gamestate_storage);
    x_overall_storage.create_in_place(x_gamestate_storage);
    x_layout.initialize_data_buffers(&x_overall_storage);
}

void c_contrail_gpu::initialize_shaders(void)
{
    x_spawn_shader_pair.initialize();
    x_update_shader_pair.initialize();
}

void c_contrail_gpu::dispose_shaders(void)
{
    x_spawn_shader_pair.dispose();
    x_update_shader_pair.dispose();
    x_render_vertex_shader.dispose();
}

bool c_contrail_gpu::get_prev_profile_temporary(void) const
{
    return (m_flags & 1) != 0;
}

void c_contrail_gpu::set_prev_profile_temporary(bool value)
{
    unsigned short temp;
    unsigned short flags;
    if (value)
    {
        flags = static_cast<unsigned short>(m_flags | 1);
        m_flags = flags;
        temp = flags;
    }
    else
    {
        unsigned short temp2 = static_cast<unsigned short>(m_flags & ~1);
        m_flags = temp2;
        temp = temp2;
    }
    (void)temp;
}

unsigned long c_contrail_gpu::allocate_profile(unsigned char priority, c_contrail_profile const * profile)
{
    s_row * row = NULL;
    if (m_row_head != NONE)
    {
        row = s_row::get(m_row_head);
    }
    if (!get_prev_profile_temporary())
    {
        if (row == NULL || row->m_used_count >= k_profiles_per_row)
        {
            long new_row_head = s_row::create(priority, m_row_head);
            if (new_row_head != NONE)
            {
                m_row_head = new_row_head;
                row = s_row::get(m_row_head);
            }
            else
            {
                return static_cast<unsigned long>(NONE);
            }
        }
        ++row->m_used_count;
        ++m_profile_count;
    }
    vassert_tag_debug_untracked_jul_11_2011(397, row != NULL, "row");
    row->m_lifespan = MAX(row->m_lifespan, (1.0f - profile->get_age()) * profile->get_lifespan());
    return static_cast<unsigned long>(row->get_last_allocated());
}

void c_contrail_gpu::queue_profile(unsigned char priority, c_contrail_profile const * profile, bool temporary)
{
    long profile_count = x_queued_buffer_system.get_active_count(s_queued_buffer_system::_status_queueing);
    if (static_cast<unsigned long>(profile_count + 1) > static_cast<unsigned long>(static_cast<s_effect_component_holdbacks::s_holdback *>(tag_block_get_element_with_size(&static_cast<s_effect_component_holdbacks *>(tag_block_get_element_with_size(&effect_globals->holdbacks, x_queue_holdback_type, sizeof(s_effect_component_holdbacks)))->priorities, priority, sizeof(s_effect_component_holdbacks::s_holdback)))->available_count))
    {
        return;
    }
    if (m_profile_count >= k_max_profiles_per_instance)
    {
        return;
    }
    unsigned long allocated_address = allocate_profile(priority, profile);
    if (allocated_address == NONE)
    {
        return;
    }
    set_prev_profile_temporary(temporary);
    __vector4 pos = { profile->get_position()->x, profile->get_position()->y, profile->get_position()->z, 0.0f };
    __vector4 vel = { profile->get_velocity()->i, profile->get_velocity()->j, profile->get_velocity()->k, profile->get_initial_alpha() };
    unsigned __int64 const & rnd = *reinterpret_cast<unsigned __int64 const *>(profile->get_random_seed_ref());
    __vector4 misc_2x16f = { profile->get_cumulative_length(), profile->get_lifespan(), 0.0f, 0.0f };
    argb_color const & initial_color = profile->get_initial_color();
    __vector4 col2 = { initial_color.red, initial_color.green, initial_color.blue, initial_color.alpha };
    unsigned long x = allocated_address % k_profiles_per_row;
    unsigned long y = allocated_address / k_profiles_per_row;
    vassert_tag_debug_untracked_jul_11_2011(499, x_queued_buffer_locked, "x_queued_buffer_locked");
    s_layout * profile_layout = x_queued_buffer_system.get_active_state_layout(s_queued_buffer_system::_status_queueing);
    profile_layout->m_pos_storage.set_value(static_cast<unsigned long>(profile_count), 0, pos);
    profile_layout->m_vel_storage.set_value(static_cast<unsigned long>(profile_count), 0, vel);
    profile_layout->m_rnd_storage.set_value(static_cast<unsigned long>(profile_count), 0, rnd);
    profile_layout->m_misc_storage_2x16f.set_value(static_cast<unsigned long>(profile_count), 0, misc_2x16f);
    profile_layout->m_col2_storage.set_value(static_cast<unsigned long>(profile_count), 0, col2);
    __vector4 address = { static_cast<float>(x), static_cast<float>(y), 0.0f, 0.0f };
    x_queued_buffer_system.get_active_address_layout(s_queued_buffer_system::_status_queueing)->m_address_storage.set_value(static_cast<unsigned long>(profile_count), 0, address);
    x_queued_buffer_system.increment_active_count(s_queued_buffer_system::_status_queueing);
}

void c_contrail_gpu::lock_queue_buffer(void)
{
    assert_tag_debug_untracked_jul_11_2011(529, !x_queued_buffer_locked);
    x_queued_buffer_system.lock_active_buffer(s_queued_buffer_system::_status_queueing);
    x_queued_buffer_locked = true;
}

void c_contrail_gpu::unlock_queue_buffer(void)
{
    assert_tag_debug_untracked_jul_11_2011(537, x_queued_buffer_locked);
    x_queued_buffer_system.unlock_active_buffer(s_queued_buffer_system::_status_queueing);
    x_queued_buffer_locked = false;
}

void c_contrail_gpu::spawn_all(void)
{
    x_spawning_profile_count = 0;
    x_overall_profile_count = 0;
    vassert_tag_debug_untracked_jul_11_2011(709, !x_queued_buffer_system.active_buffer_locked(s_queued_buffer_system::_status_queueing), "!x_queued_buffer_system.active_buffer_locked(x_queued_buffer_system._status_queueing)");
    assert_tag_debug_untracked_jul_11_2011(711, !x_queued_buffer_locked);
    if (x_queued_buffer_system.get_active_count(s_queued_buffer_system::_status_queueing) > 0)
    {
        static bool enable_spawn = true;
        if (!enable_spawn)
        {
            return;
        }
        {
            c_profile_render_section_scope scope("contrail_spawn", _rasterizer_profile_element_effects);
            c_rasterizer_shaders::set_gprs_allocation(static_cast<e_gpr_allocation>(4));
            c_surface::set(0, static_cast<e_surface>(0));
            c_rasterizer_states::set_color_write_enable(0, 0);
            c_surface::set(1, static_cast<e_surface>(0));
            c_surface::set(2, static_cast<e_surface>(0));
            c_rasterizer_shaders::set_vertex_shader_constant(32, 1, &g_hidden_from_compiler);
            x_queued_buffer_system.swap();
            c_rasterizer_shaders::set_vertex_stream(&x_queued_buffer_system.get_active_state_buffer(s_queued_buffer_system::_status_spawning)->m_buffer);
            c_rasterizer_shaders::set_vertex_stream(&x_queued_buffer_system.get_active_address_buffer(s_queued_buffer_system::_status_spawning)->m_buffer);
            x_spawn_shader_pair.set_shader_pair();
            c_rasterizer_shaders::begin_export(0, &x_overall_storage.m_buffer);
            x_layout.set_memexport(x_spawn_shader_pair.m_vertex_shader.get_constant_table());
            long spawn_count = x_queued_buffer_system.get_active_count(s_queued_buffer_system::_status_spawning);
            c_rasterizer::draw_primitive(static_cast<e_primitive_type>(0), 0, spawn_count);
            c_rasterizer_shaders::end_export(0, &x_overall_storage.m_buffer);
            x_spawning_profile_count = static_cast<unsigned long>(x_queued_buffer_system.get_active_count(s_queued_buffer_system::_status_spawning));
            c_rasterizer_shaders::clear_vertex_stream(&x_queued_buffer_system.get_active_state_buffer(s_queued_buffer_system::_status_spawning)->m_buffer);
            c_rasterizer_shaders::clear_vertex_stream(&x_queued_buffer_system.get_active_address_buffer(s_queued_buffer_system::_status_spawning)->m_buffer);
            x_spawn_shader_pair.unset_shader_pair();
            if (x_debug_synchronous)
            {
                c_rasterizer::wait_for_gpu_idle();
            }
            else
            {
                c_rasterizer::insert_fence();
            }
        }
    }
}

void c_contrail_gpu::frame_advance_all(float delta_time)
{
    static bool enable_contrail_update = true;
    if (!enable_contrail_update)
    {
        return;
    }
    if (!data_is_empty(x_data_array))
    {
        c_profile_render_section_scope scope("contrail_frame_advance", _rasterizer_profile_element_effects);
        c_surface::set(0, static_cast<e_surface>(0));
        c_rasterizer_states::set_color_write_enable(0, 0);
        c_surface::set(1, static_cast<e_surface>(0));
        c_surface::set(2, static_cast<e_surface>(0));
        c_rasterizer_shaders::set_vertex_stream(&x_overall_storage.m_buffer);
        x_update_shader_pair.set_shader_pair();
        c_rasterizer_shaders::begin_export(0, &x_overall_storage.m_buffer);
        x_layout.set_memexport(x_update_shader_pair.m_vertex_shader.get_constant_table());
        c_contrail_states contrail_states;
        c_data_iterator<c_contrail_gpu> iterator;
        iterator.begin(x_data_array);
        while (iterator.next())
        {
            c_contrail_gpu * contrail = iterator.get_datum();
            contrail->frame_advance(delta_time, &contrail_states);
        }
        c_rasterizer_shaders::end_export(0, &x_overall_storage.m_buffer);
        x_update_shader_pair.unset_shader_pair();
        c_rasterizer::insert_fence();
    }
}

void c_contrail_gpu::frame_advance(float delta_time, c_contrail_states * contrail_states)
{
    static bool enable_contrail_update = true;
    if (!enable_contrail_update)
    {
        return;
    }
    if (m_row_head == NONE)
    {
        return;
    }
    {
        c_contrail const * contrail = c_contrail::get(m_contrail_index);
        c_render_section_scope<c_contrail_gpu> scope(this);
        c_rasterizer_shaders::set_vertex_shader_constant(33, 1, reinterpret_cast<vector4d const *>(&delta_time));
        c_rasterizer_shaders::set_vertex_shader_constant(32, 1, &g_hidden_from_compiler);
        contrail_states->set_contrail_system(contrail->get_parent_location()->get_parent_system());
        contrail_states->set_contrail_location(contrail->get_parent_location());
        contrail_states->set_contrail(contrail);
        set_shader_functions(x_update_shader_pair.m_vertex_shader.get_constant_table());
        set_shader_state(x_update_shader_pair.m_vertex_shader.get_constant_table(), contrail_states);
        s_row * row = NULL;
        long row_index = m_row_head;
        while ((row = s_row::try_get(row_index)) != NULL)
        {
            row->m_lifespan -= delta_time;
            if (row->m_lifespan < 0.0f)
            {
                m_profile_count -= row->m_used_count;
                if (row_index == m_row_head)
                {
                    m_row_head = row->m_next;
                    set_prev_profile_temporary(false);
                }
                long next_index = row->m_next;
                s_row::destroy(row_index, false);
                row_index = next_index;
                continue;
            }
            if (row->get_used_count() != 0)
            {
                c_rasterizer::draw_primitive(static_cast<e_primitive_type>(0), row->get_used_start(), row->get_used_count());
                if (x_debug_synchronous)
                {
                    c_rasterizer::wait_for_gpu_idle();
                }
            }
            x_overall_profile_count += row->get_used_count();
            row_index = row->m_next;
        }
    }
}

template<typename t_constant_list>
void c_contrail_gpu::set_shader_functions(s_gpu_constant_table<t_constant_list> const * constant_table) const
{
    c_contrail const * contrail = c_contrail::get(m_contrail_index);
    if (contrail == NULL)
    {
        generate_event(_event_critical, "effects:gpu: Got NULL c_contrail in c_contrail_gpu::set_shader_functions");
    }
    c_contrail_definition const * definition = contrail->get_definition();
    if (definition == NULL)
    {
        generate_event(_event_critical, "effects:gpu: Got NULL c_contrail_definition in c_contrail_gpu::set_shader_functions");
    }
    constant_table->set_struct_partial(static_cast<typename t_constant_list::e_index>(2), definition->get_gpu_function_count(), definition->get_gpu_function_data());
    constant_table->set_struct_partial(static_cast<typename t_constant_list::e_index>(3), definition->get_gpu_color_count(), definition->get_gpu_color_data());
    constant_table->set_struct_partial(static_cast<typename t_constant_list::e_index>(4), definition->get_gpu_property_count(), definition->get_gpu_property_data());
}

template<typename t_constant_list>
void c_contrail_gpu::set_shader_state(s_gpu_constant_table<t_constant_list> const * constant_table, c_contrail_states const * contrail_states) const
{
    c_contrail const * contrail = c_contrail::get(m_contrail_index);
    if (contrail == NULL)
    {
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_contrail in c_contrail_gpu::set_shader_state");
        }
    }
    c_contrail_definition const * const contrail_definition = contrail->get_definition();
    if (contrail_definition == NULL)
    {
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_contrail_definition in c_contrail_gpu::set_shader_state");
        }
    }
    c_contrail_location const * location = contrail->get_parent_location();
    if (location == NULL)
    {
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_contrail_location in c_contrail_gpu::set_shader_state");
        }
    }

    struct __declspec(align(16)) s_gpu_single_state
    {
        float m_value;
    };

    struct s_fade
    {
        float m_origin_fade;
        float m_origin_cutoff;
        float m_edge_fade;
        float m_edge_cutoff;
    };

    struct __declspec(align(16)) s_overall_state
    {
        float m_profile_type;
        __declspec(align(16)) float m_ngon_sides;
        __declspec(align(16)) float m_appearance_flags;
        __declspec(align(16)) float m_num_profiles;
        __declspec(align(16)) vector2d m_uv_tiling_rate;
        __declspec(align(16)) vector2d m_uv_scroll_rate;
        __declspec(align(16)) real_point2d m_uv_offset;
        __declspec(align(16)) float m_game_time;
        __declspec(align(16)) real_point3d m_origin;
        __declspec(align(16)) s_fade m_fade;
        s_gpu_single_state m_inputs[c_contrail_states::k_total_count];
    };

    s_overall_state all_state =
    {
        static_cast<float>(contrail_definition->get_profile_type()),
        static_cast<float>(contrail_definition->get_ngon_sides()),
        static_cast<float>(contrail_definition->get_appearance_flags()),
        static_cast<float>(m_profile_count),
        *contrail_definition->get_uv_tiling_rate(),
        *contrail_definition->get_uv_scroll_rate(),
        *contrail->get_uv_offset(),
        g_render_time.get_game_time_seconds_repeat_arbitrary(0x830000),
        *location->get_origin(),
        {
            1.0f / contrail_definition->get_origin_fade_range(),
            contrail_definition->get_origin_fade_cutoff(),
            1.0f / ((k_pi / 180.0f) * contrail_definition->get_edge_fade_range()),
            (k_pi / 180.0f) * contrail_definition->get_edge_fade_cutoff(),
        },
        { { 0.0f } },
    };

    for (long state_index = 0; state_index < c_contrail_states::k_total_count; ++state_index)
    {
        if (((1 << state_index) & contrail_definition->get_used_states() & c_contrail_states::k_independent_of_profile_states) != 0)
        {
            all_state.m_inputs[state_index].m_value = contrail_states->get_state_value(state_index);
        }
    }
    constant_table->set_struct(t_constant_list::_index_state, &all_state);
}

template<typename t_constant_list>
void c_contrail_gpu::set_shader_strip(s_gpu_constant_table<t_constant_list> const * constant_table) const
{
    struct s_strip
    {
        enum
        {
            k_max_rows_per_strip = 8,
        };

        struct s_aligned_float
        {
            __declspec(align(16)) float m_value;
        };

        s_aligned_float m_row[k_max_rows_per_strip];
    };

    s_strip strip = { { { 0.0f } } };
    long total_row_count = 0;

    {
        s_row const * row = NULL;
        long row_index = m_row_head;
        while ((row = s_row::try_get(row_index)) != NULL && total_row_count < s_strip::k_max_rows_per_strip)
        {
            ++total_row_count;
            row_index = row->m_next;
        }
        if (total_row_count >= s_strip::k_max_rows_per_strip && row != NULL)
        {
            generate_event(_event_warning, "effects:gpu: Contrail '%s' exceeded max profiles per strip (%d).  Some profiles will not be drawn.\n", get_name(), k_max_profiles_per_instance);
        }
    }

    {
        long row_datum_index;
        {
            s_row const * row;
            {
                long row_index = 0;
                row = NULL;
                row_datum_index = m_row_head;
                while ((row = s_row::try_get(row_datum_index)) != NULL)
                {
                    strip.m_row[total_row_count - row_index - 1].m_value = static_cast<float>(row->m_row);
                    ++row_index;
                    row_datum_index = row->m_next;
                }
            }
        }
    }
    constant_table->set_struct(t_constant_list::_index_strip, &strip);
}

void c_contrail_gpu::render(c_contrail_states const * contrail_states) const
{
    static bool enable_contrail_render = true;
    if (!enable_contrail_render)
    {
        return;
    }
    if (m_row_head == NONE)
    {
        return;
    }
    if (m_profile_count <= 1)
    {
        return;
    }
    {
        c_contrail const * contrail = c_contrail::get(m_contrail_index);
        if (contrail == NULL)
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_contrail in c_contrail_gpu::render");
        }
        c_contrail_definition const * const def = contrail->get_definition();
        if (def == NULL)
        {
            generate_event(_event_critical, "effects:gpu: Got NULL c_contrail_definition in c_contrail_gpu::render");
        }
        c_render_section_scope<c_contrail_gpu> scope(this);
        c_rasterizer_shaders::set_vertex_stream(&x_overall_storage.m_buffer);
        c_rasterizer_shaders::set_vertex_shader_constant(32, 1, &g_hidden_from_compiler);

        long primitive_count = 2 * m_profile_count - 2;
        long vertices_per_strip = 2 * m_profile_count;
        unsigned long strip_count = 0;
        switch (def->get_profile_type())
        {
        case c_contrail_definition::_profile_ribbon:
            strip_count = 1;
            break;
        case c_contrail_definition::_profile_cross:
            strip_count = 2;
            break;
        case c_contrail_definition::_profile_ngon:
            strip_count = def->get_ngon_sides();
            break;
        default:
            vassert_tag_debug_untracked_jul_11_2011(984, false, "unreachable");
            break;
        }

        c_atmosphere_fog_interface::enable_atmosphere(_atmosphere_constants_type_none, def->get_fogged());
        e_cull_mode old_cull_mode;
        if (def->get_double_sided())
        {
            old_cull_mode = c_rasterizer_states::get_cull_mode();
            c_rasterizer_states::set_cull_mode(static_cast<e_cull_mode>(0));
        }

        c_render_method_shader_contrail const * render_method = def->get_shader();
        if (!x_render_vertex_shader.is_initialized())
        {
            x_render_vertex_shader.initialize(reinterpret_cast<s_tag_reference const *>(render_method));
        }
        set_shader_state(x_render_vertex_shader.get_constant_table(), contrail_states);
        set_shader_strip(x_render_vertex_shader.get_constant_table());
        render_method_submit_valid(true);
        if (render_method_submit(contrail->get_parent_location()->get_parent_system()->get_definition_tag_index(), render_method, static_cast<e_vertex_type>(11), static_cast<e_transfer_vector_vertex_types>(0), _entry_point_default))
        {
            if (render_debug_effect_toggle_contrail_mode == 1 || render_debug_effect_toggle_contrail_mode == 2)
            {
                for (long strip_index = 0; strip_index < strip_count; ++strip_index)
                {
                    c_rasterizer::draw_primitive(static_cast<e_primitive_type>(5), strip_index * vertices_per_strip, primitive_count);
                }
            }
            if (render_debug_effect_toggle_contrail_mode == 2 || render_debug_effect_toggle_contrail_mode == 3)
            {
                c_rasterizer_states::set_fill_mode(static_cast<e_fill_mode>(37));
                for (long strip_index = 0; strip_index < strip_count; ++strip_index)
                {
                    c_rasterizer_shaders::set_explicit_pixel_shader(157, _entry_point_default);
                    vector4d wireframe_color = { 0.0f, 1.0f, 0.0f, 1.0f };
                    c_rasterizer_shaders::set_pixel_shader_constant(58, 1, &wireframe_color);
                    c_rasterizer::draw_primitive(static_cast<e_primitive_type>(5), strip_index * vertices_per_strip, primitive_count);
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
            generate_event(_event_error, "effects:gpu: Failure of render_method_submit from c_contrail_gpu::render");
        }
        if (def->get_double_sided())
        {
            c_rasterizer_states::set_cull_mode(old_cull_mode);
        }
        render_method_submit_valid(false);
    }
}

template<typename t_datum>
void data_dump(s_data_array const * data, char const * prefix, e_event_level level)
{
    data_dump<t_datum>(data, prefix, level, false);
}

template<typename t_datum>
void data_dump(s_data_array const * data, char const * prefix, e_event_level level, bool force_dump)
{
    static bool done_already = false;
    if (!done_already || force_dump)
    {
        done_already = true;
        generate_event(level, "%s Starting dump of s_data_array '%s'", prefix, data->name.get_string());
        long element_index = 0;
        c_data_iterator<t_datum> iterator;
        iterator.begin(const_cast<s_data_array *>(data));
        for (; iterator.next(); ++element_index)
        {
            generate_event(level, "%s Array '%s', Element %d '%s'", prefix, data->name.get_string(), element_index, iterator.get_datum()->get_name());
        }
        generate_event(level, "%s Ending dump of s_data_array '%s'", prefix, data->name.get_string());
    }
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
