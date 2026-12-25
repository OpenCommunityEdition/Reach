/* ---------- headers */

#include "omaha\sound\sound_playback_controller.h"

#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "core\corelib\cseries\cseries_string.h"
#include "foundation\baselib\datatypes\data_array.h"
#include "omaha\cache\restricted_memory_regions.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\runtime_state.h"
#include "omaha\game\player_mapping.h"
#include "omaha\math\random_math.h"
#include "omaha\math\real_math.h"
#include "omaha\render\render_debug.h"
#include "omaha\sound\game_sound.h"
#include "omaha\sound\game_sound_definitions.h"
#include "omaha\sound\sound_manager.h"
#include "omaha\sound\sound_manager_platform_playback.h"

#include <limits.h>
#include <string.h>

#pragma push_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
#undef __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__
#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\sound\\sound_playback_controller.cpp"

/* ---------- constants */

enum
{
    k_maximum_number_of_sound_playback_controllers = 64,
};

/* ---------- definitions */

/* ---------- prototypes */

static long sound_playback_controller_find_existing(long controller_identifier);
void __tls_set_g_sound_playback_controller_data_allocator(void * address);

/* ---------- globals */

__declspec(thread) s_data_array * g_sound_playback_controller_data = NULL;
c_sound_playback_controller * g_default_playback_controller = NULL;
t_restricted_allocation_manager<8, 0, 0, &__tls_set_g_sound_playback_controller_data_allocator> g_sound_playback_controller_data_allocator;

/* ---------- private variables */

static float const oo_speed_of_sound = (1.0f / k_speed_of_sound) * 1000.0f;

/* ---------- public code */

void __tls_set_g_sound_playback_controller_data_allocator(void * address)
{
    data_set_new_base_address(&g_sound_playback_controller_data, static_cast<s_data_array *>(address));
}

c_sound_playback_controller * sound_playback_controller_get(long index)
{
    c_sound_playback_controller * controller = g_default_playback_controller;
    if (index != NONE)
    {
        controller = DATUM_GET(g_sound_playback_controller_data, c_sound_playback_controller, index);
    }
    return controller;
}

c_sound_playback_controller * sound_playback_controller_try_and_get(long index)
{
    c_sound_playback_controller * controller = g_default_playback_controller;
    if (index != NONE)
    {
        controller = static_cast<c_sound_playback_controller *>(datum_try_and_get(g_sound_playback_controller_data, index));
    }
    return controller;
}

long sound_playback_controller_find_add_reference(long controller_identifier)
{
    long controller_index = NONE;
    if (sound_is_active() && controller_identifier != NONE)
    {
        controller_index = sound_playback_controller_find_existing(controller_identifier);
        if (controller_index != NONE)
        {
            c_sound_playback_controller * controller = sound_playback_controller_get(controller_index);
            char new_reference_count = controller->add_reference();
            assert_tag_debug_untracked_jul_11_2011(83, new_reference_count>1);
        }
    }
    return controller_index;
}

long sound_playback_controller_find_or_create(long controller_identifier)
{
    long controller_index = NONE;
    if (sound_is_active() && controller_identifier != NONE)
    {
        controller_index = sound_playback_controller_find_existing(controller_identifier);
        if (controller_index == NONE)
        {
            controller_index = datum_new(g_sound_playback_controller_data);
        }
        if (controller_index != NONE)
        {
            c_sound_playback_controller * controller = sound_playback_controller_get(controller_index);
            char new_reference_count = controller->add_reference();
            if (new_reference_count == 1)
            {
                controller->initialize(controller_identifier, generate_random_seed(), TEST_BIT(sound_manager_get_flip_flop(), 0));
            }
        }
    }
    return controller_index;
}

long sound_playback_controller_get_identifier(long controller_index)
{
    c_sound_playback_controller const * controller = sound_playback_controller_get(controller_index);
    return controller->get_identifier();
}

bool sound_playback_controllers_initialize(void)
{
    assert_tag_debug_untracked_jul_11_2011(130, !g_sound_playback_controller_data);
    assert_tag_debug_untracked_jul_11_2011(131, !g_default_playback_controller);

    g_sound_playback_controller_data = data_new("sound playback controllers", k_maximum_number_of_sound_playback_controllers, sizeof(c_sound_playback_controller), 0, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 133, &g_sound_playback_controller_data_allocator);
    g_default_playback_controller = static_cast<c_sound_playback_controller *>(runtime_state_malloc_verbose(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 134, "default sound playback controller", NULL, sizeof(c_sound_playback_controller)));
    if (g_sound_playback_controller_data != NULL && g_default_playback_controller != NULL)
    {
        data_make_valid(g_sound_playback_controller_data);
        g_default_playback_controller->initialize(NONE, generate_random_seed(), TEST_BIT(sound_manager_get_flip_flop(), 0));
    }
    return g_sound_playback_controller_data != NULL && g_default_playback_controller != NULL;
}

void sound_playback_controllers_dispose_from_old_map(void)
{
    if (g_sound_playback_controller_data != NULL)
    {
        data_delete_all(g_sound_playback_controller_data);
    }
}

void sound_playback_controllers_dispose(void)
{
    if (g_sound_playback_controller_data != NULL)
    {
        g_sound_playback_controller_data = NULL;
    }
    if (g_default_playback_controller != NULL)
    {
        g_default_playback_controller = NULL;
    }
}

void sound_playback_controller_refresh(long controller_identifier, s_sound_source const * controller_source)
{
    if (sound_is_active() && controller_identifier != NONE)
    {
        long controller_index = sound_playback_controller_find_existing(controller_identifier);
        if (controller_index != NONE)
        {
            c_sound_playback_controller * controller = sound_playback_controller_try_and_get(controller_index);
            if (controller != NULL)
            {
                controller->update_controller_source(controller_source, TEST_BIT(sound_manager_get_flip_flop(), 0));
            }
        }
    }
}

void sound_playback_controller_release_reference(long controller_index)
{
    if (controller_index != NONE)
    {
        c_sound_playback_controller * controller = sound_playback_controller_get(controller_index);
        char reference_count = controller->release_reference();
        if (reference_count == 0)
        {
            datum_delete(g_sound_playback_controller_data, controller_index);
        }
    }
}

void sound_playback_controllers_update(void)
{
    for (long controller_index = data_next_index(g_sound_playback_controller_data, NONE);
        controller_index != NONE;
        controller_index = data_next_index(g_sound_playback_controller_data, controller_index))
    {
        c_sound_playback_controller * controller = sound_playback_controller_get(controller_index);
        controller->update();
    }
}

void sound_playback_controllers_synch_playback(bool restart_from_pause)
{
    for (long controller_index = data_next_index(g_sound_playback_controller_data, NONE);
        controller_index != NONE;
        controller_index = data_next_index(g_sound_playback_controller_data, controller_index))
    {
        c_sound_playback_controller * controller = sound_playback_controller_get(controller_index);
        bool start_synchronized_sounds = restart_from_pause
            ? controller->can_restart_synchronized_sound()
            : controller->can_start_synchronized_sounds();
        if (start_synchronized_sounds)
        {
            platform_sound_synch_playback(controller_index);
            if (!restart_from_pause)
            {
                controller->on_synch_playback();
            }
        }
    }
}

void render_debug_sound_playback_controllers(void)
{
    char debug_text[1024] = "|n|n|n|n|n|n|n|n";
    for (long controller_index = data_next_index(g_sound_playback_controller_data, NONE);
        controller_index != NONE;
        controller_index = data_next_index(g_sound_playback_controller_data, controller_index))
    {
        c_sound_playback_controller * controller = sound_playback_controller_get(controller_index);
        if (!controller->matches_identifier(NONE))
        {
            csnzappendf(debug_text, NUMBEROF(debug_text), "%x: %x|n", controller_index, controller->get_random_seed());
        }
    }
    render_debug_string(debug_text);
}

unsigned long c_sound_playback_controller::get_random_seed(void)
{
    if (m_controller_identifier == NONE)
    {
        update();
    }
    return m_random_seed;
}

void c_sound_playback_controller::update(void)
{
    _random(&m_random_seed, NULL, __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 284);
}

long c_sound_playback_controller::get_identifier(void) const
{
    return m_controller_identifier;
}

bool c_sound_playback_controller::matches_identifier(long controller_identifier) const
{
    return m_controller_identifier == controller_identifier;
}

char c_sound_playback_controller::add_reference(void)
{
    vassert_tag_debug_untracked_jul_11_2011(300, m_reference_count < CHAR_MAX, "looping sound controller reference count overflow");
    m_reference_count += 1;
    return m_reference_count;
}

char c_sound_playback_controller::release_reference(void)
{
    vassert_tag_debug_untracked_jul_11_2011(308, m_reference_count > 0, "looping sound controller reference count underflow");
    m_reference_count -= 1;
    if (m_reference_count == 0)
    {
        m_ever_synchronized = false;
    }
    return m_reference_count;
}

void c_sound_playback_controller::initialize(long controller_identifier, unsigned long starting_seed, bool flip_flop)
{
    m_controller_identifier = controller_identifier;
    m_random_seed = starting_seed;
    m_flip_flop = !flip_flop;
    m_ready_count = 0;
    m_synchronized_yet = true;
    m_ever_synchronized = false;
    memset(m_doppler_shift, 0, sizeof(m_doppler_shift));
}

void c_sound_playback_controller::update_controller_source(s_sound_source const * source, bool flip_flop)
{
    if (m_controller_identifier != NONE && m_flip_flop != flip_flop)
    {
        if (source->spatialization_mode == _sound_spatialization_mode_absolute)
        {
            for (e_output_user_index listener_index = player_mapping_first_active_output_user();
                listener_index != k_output_user_none;
                listener_index = player_mapping_next_active_output_user(listener_index))
            {
                m_doppler_shift[listener_index] = calculate_doppler_shift_cents(listener_index, &source->location);
            }
        }
        else
        {
            memset(m_doppler_shift, 0, sizeof(m_doppler_shift));
        }
        m_flip_flop = flip_flop;
    }
}

float c_sound_playback_controller::get_doppler_shift(e_output_user_index listener_index) const
{
    assert_tag_debug_untracked_jul_11_2011(366, listener_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(367, VALID_INDEX(listener_index, k_number_of_sound_manager_listeners));

    return m_controller_identifier != NONE ? m_doppler_shift[listener_index] : 0.0f;
}

bool c_sound_playback_controller::started_synchronized_sounds(void) const
{
    return m_synchronized_yet;
}

bool c_sound_playback_controller::ever_started_synchronized_sounds(void) const
{
    return m_ever_synchronized;
}

bool c_sound_playback_controller::can_start_synchronized_sounds(void) const
{
    return !m_synchronized_yet && m_controller_identifier != NONE && m_ready_count == 0;
}

bool c_sound_playback_controller::can_restart_synchronized_sound(void) const
{
    return m_synchronized_yet && m_controller_identifier != NONE && m_ready_count == 0;
}

char c_sound_playback_controller::synchronized_sound_ready(char synchronized_marker)
{
    if (m_controller_identifier != NONE)
    {
        if (synchronized_marker == NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(398, m_ready_count>0);
            synchronized_marker = m_ready_count;
            m_ready_count -= 1;
            m_synchronized_yet = false;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(405, synchronized_marker>m_ready_count);
        }
    }
    return synchronized_marker;
}

void c_sound_playback_controller::add_synch_count(long additional_sounds)
{
    if (m_controller_identifier != NONE)
    {
        vassert_tag_debug_untracked_jul_11_2011(416, m_ready_count + additional_sounds <= CHAR_MAX, "can't synchronize more than 127 tracks at once");
        m_ready_count += additional_sounds;
    }
}

void c_sound_playback_controller::on_synch_playback(void)
{
    m_synchronized_yet = true;
    m_ever_synchronized = true;
}

/* ---------- private code */

static long sound_playback_controller_find_existing(long controller_identifier)
{
    long controller_index = NONE;
    if (sound_is_active() && controller_identifier != NONE)
    {
        for (controller_index = data_next_index(g_sound_playback_controller_data, NONE);
            controller_index != NONE;
            controller_index = data_next_index(g_sound_playback_controller_data, controller_index))
        {
            c_sound_playback_controller const * controller = sound_playback_controller_get(controller_index);
            if (controller->matches_identifier(controller_identifier))
            {
                break;
            }
        }
    }
    return controller_index;
}

#pragma pop_macro("__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__")
