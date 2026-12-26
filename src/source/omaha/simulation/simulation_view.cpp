#define __FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__ "C:\\SD\\Reach\\Publishing\\Main\\shared\\engine\\source\\omaha\\simulation\\simulation_view.cpp"

/* ---------- headers */

#include "omaha\simulation\simulation_view.h"

#include "baselib\system_time_xenon.h"
#include "core\corelib\cseries\cseries_asserts.h"
#include "core\corelib\cseries\cseries_events.h"
#include "core\corelib\cseries\cseries_macros.h"
#include "foundation\baselib\datatypes\static_array.h"
#include "omaha\cseries\cseries.h"
#include "omaha\cseries\cseries_windows_debug.h"
#include "omaha\game\game.h"
#include "omaha\game\game_options.h"
#include "omaha\game\game_results.h"
#include "omaha\game\game_time.h"
#include "omaha\game\player_control.h"
#include "omaha\game\player_rewards\player_grade_definitions.h"
#include "omaha\game\players.h"
#include "omaha\input\controllers.h"
#include "omaha\math\integer_math.h"
#include "omaha\math\real_math.h"
#include "omaha\memory\bitstream.h"
#include "omaha\networking\delivery\network_channel_manager.h"
#include "omaha\networking\messages\network_messages_simulation.h"
#include "omaha\networking\messages\network_messages_simulation_distributed.h"
#include "omaha\networking\messages\network_messages_simulation_synchronous.h"
#include "omaha\networking\network_configuration.h"
#include "omaha\networking\network_memory.h"
#include "omaha\networking\network_time.h"
#include "omaha\networking\session\network_session_parameter_types.h"
#include "omaha\networking\session\network_session_parameters_matchmaking.h"
#include "omaha\saved_games\determinism_debug\determinism_debug_manager.h"
#include "omaha\simulation\simulation.h"
#include "omaha\simulation\simulation_encoding.h"
#include "omaha\simulation\simulation_entity_database.h"
#include "omaha\simulation\simulation_queue.h"
#include "omaha\simulation\simulation_world.h"
#include "omaha\sound\game_sound.h"
#include "omaha\tag_files\files.h"
#include "omaha\units\units.h"

#include <math.h>
#include <string.h>

/* ---------- constants */

/* ---------- definitions */

/* ---------- prototypes */

extern void write_buffer_to_file(char const * file_name, void const * buffer, long buffer_size);
extern bool cache_file_get_content_signature(long * signature_size, unsigned char const ** signature);
extern bool cache_file_content_signatures_match(long signature_size_a, unsigned char const * signature_a, long signature_size_b, unsigned char const * signature_b, bool full_language_dependent);
extern c_string_builder cache_file_signature_summary(long signature_size, unsigned char const * signature);

/* ---------- globals */

char const * g_simulation_view_reason_strings[k_simulation_view_reason_count] =
{
    "none",
    "disconnected",
    "out-of-sync",
    "failed-to-join",
    "blocking",
    "catchup-fail",
    "ended",
    "mode-error",
    "player-error",
    "replication-entity",
    "replication-event",
    "replication-game-results",
    "no-longer-authority",
    "signature-invalid",
    "game-options-mismatch",
    "synchronous-join-catchup"
};

char const * k_simulation_view_synchronous_catchup_message_source_strings[k_network_message_synchronous_join_catchup_source_count] =
{
    "from client",
    "from host"
};

char const * k_simulation_view_synchronous_catchup_message_type_strings[k_network_message_synchronous_join_catchup_type_count] =
{
    "reset",
    "request_simulation_update_history_range",
    "request_simulation_updates",
    "notify_expected_simulation_updates",
    "response_simulation_update_history_range",
    "simulation_update"
};

char const * k_simulation_view_synchronous_catchup_manager_state_strings[c_simulation_view_synchronous_catchup_manager::k_state_count] =
{
    "idle",
    "_waiting_for_simulation_update_history_range",
    "_sending_simulation_updates",
    "_receiving_simulation_updates"
};

bool g_dump_game_options_on_establish_fail = false;

/* ---------- public code */

void c_simulation_view::initialize_view(
    long view_datum_index,
    e_simulation_view_type view_type,
    c_simulation_distributed_view * distributed_view,
    s_machine_identifier const * remote_machine_identifier,
    long remote_machine_index,
    char const * remote_machine_name)
{
    assert_tag_debug_untracked_jul_11_2011(133, view_datum_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(134, view_type>_simulation_view_type_none && view_type<k_simulation_view_type_count);
    assert_tag_debug_untracked_jul_11_2011(135, remote_machine_identifier);
    assert_tag_debug_untracked_jul_11_2011(136, remote_machine_index>=0 && remote_machine_index<k_network_maximum_machines_per_session);
    assert_tag_debug_untracked_jul_11_2011(138, remote_machine_name);
    assert_tag_debug_untracked_jul_11_2011(141, m_view_type==_simulation_view_type_none);

    m_view_type = view_type;
    m_view_datum_index = view_datum_index;
    m_distributed_view = distributed_view;
    m_machine_identifier = *remote_machine_identifier;
    m_remote_machine_index = remote_machine_index;
    csstrnzcpy(m_machine_name, remote_machine_name, sizeof(m_machine_name));
    m_world = NULL;
    m_world_view_index = NONE;
    m_channel_manager = NULL;
    m_channel_index = NONE;
    m_view_death_reason = _simulation_view_reason_none;
    m_view_establishment_mode = _simulation_view_establishment_mode_none;
    m_view_establishment_identifier = NONE;
    m_last_valid_view_establishment_identifier = NONE;
    m_illegal_view_establishment_identifier = NONE;
    m_remote_establishment_mode = _simulation_view_establishment_mode_none;
    m_remote_establishment_identifier = NONE;
    m_channel = NULL;
    m_channel_connection_identifier = NONE;
    m_simulation_active = false;

    if (is_client_view())
    {
        m_simulation_player_acknowledged_mask.clear();
    }

    if (is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(183, m_distributed_view);
    }
    else if (is_synchronous())
    {
        m_synchronous_catchup_manager.initialize(this);
    }

    if (m_view_type == _simulation_view_type_synchronous_to_remote_client)
    {
        m_synchronous_received_action_number = NONE;
        m_synchronous_acknowledged_update_number = NONE;
    }
    else if (m_view_type == _simulation_view_type_synchronous_to_remote_authority)
    {
        m_synchronous_next_action_number = 0;
    }
}

void c_simulation_view::destroy_view(void)
{
    assert_tag_debug_untracked_jul_11_2011(211, exists());
    assert_tag_debug_untracked_jul_11_2011(212, m_world==NULL);
    assert_tag_debug_untracked_jul_11_2011(213, m_channel_index==NONE);
    assert_tag_debug_untracked_jul_11_2011(214, m_channel==NULL);
    assert_tag_debug_untracked_jul_11_2011(215, m_channel_connection_identifier==NONE);

    m_view_type = _simulation_view_type_none;
}

char const * c_simulation_view::get_view_description(void) const
{
    char const * description = NULL;
    csnzprintf(m_view_description, sizeof(m_view_description), "v%d/m%d/%s", m_world_view_index, m_remote_machine_index, m_machine_name);
    description = m_view_description;
    return description;
}

void c_simulation_view::attach_to_world(c_simulation_world * world)
{
    assert_tag_debug_untracked_jul_11_2011(243, exists());
    assert_tag_debug_untracked_jul_11_2011(244, world);
    assert_tag_debug_untracked_jul_11_2011(245, m_world==NULL);
    assert_tag_debug_untracked_jul_11_2011(246, m_world_view_index==NONE);

    m_world_view_index = world->attach_view(this);
    assert_tag_debug_untracked_jul_11_2011(249, m_world_view_index!=NONE);
    m_world = world;

    s_halt_configuration const * halt_configuration = m_world->get_halt_configuration();
    m_synchronous_halt_countdown_ms = halt_configuration->initial_countdown_ms;
    m_synchronous_halt_count = 0.0f;
}

void c_simulation_view::detach_from_world(void)
{
    assert_tag_debug_untracked_jul_11_2011(267, exists());
    assert_tag_debug_untracked_jul_11_2011(268, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(269, m_world_view_index!=NONE);

    m_world->detach_view(this, m_world_view_index);
    m_world_view_index = NONE;
    m_world = NULL;
}

void c_simulation_view::attach_channel(c_network_channel_manager * channel_manager, long channel_index, s_transport_secure_address const * remote_address)
{
    assert_tag_debug_untracked_jul_11_2011(288, exists());
    assert_tag_debug_untracked_jul_11_2011(289, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(290, m_channel_manager==NULL);
    assert_tag_debug_untracked_jul_11_2011(291, m_channel_index==NONE);
    assert_tag_debug_untracked_jul_11_2011(292, m_channel==NULL);
    assert_tag_debug_untracked_jul_11_2011(293, m_channel_connection_identifier==NONE);
    assert_tag_debug_untracked_jul_11_2011(295, channel_manager);
    assert_tag_debug_untracked_jul_11_2011(296, channel_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(297, remote_address);

    long found_channel_index = channel_manager->channel_acquire(_network_channel_manager_owner_simulation, remote_address);
    assert_tag_debug_untracked_jul_11_2011(301, found_channel_index==channel_index);

    generate_event(_event_message, "networking:simulation:view: view %s, setting owner %d in channel %d", get_view_description(), _network_channel_manager_owner_simulation, found_channel_index);

    c_network_channel * channel = channel_manager->channel_get_network_channel(_network_channel_manager_owner_simulation, channel_index);
    assert_tag_debug_untracked_jul_11_2011(310, channel->connected());
    assert_tag_debug_untracked_jul_11_2011(311, channel->get_identifier()!=NONE);

    m_channel_manager = channel_manager;
    m_channel_index = channel_index;
    m_channel = channel;
    m_channel_connection_identifier = channel->get_identifier();
    m_view_death_reason = _simulation_view_reason_none;

    if (is_distributed())
    {
        c_replication_event_manager * event_manager = m_world->get_event_manager();
        c_replication_entity_manager * entity_manager = m_world->get_entity_manager();

        assert_tag_debug_untracked_jul_11_2011(328, event_manager);
        assert_tag_debug_untracked_jul_11_2011(329, entity_manager);
        assert_tag_debug_untracked_jul_11_2011(330, m_distributed_view);

        m_distributed_view->m_replication_scheduler.initialize(m_world_view_index, get_view_description());
        m_distributed_view->m_telemetry_provider.initialize(this);
        m_distributed_view->m_replication_scheduler.register_telemetry_provider(&m_distributed_view->m_telemetry_provider);
        m_distributed_view->m_event_view.initialize(m_world_view_index, event_manager);
        m_distributed_view->m_replication_scheduler.register_client(_replication_scheduler_client_index_event_manager_view, &m_distributed_view->m_event_view);
        event_manager->register_view(m_world_view_index, &m_distributed_view->m_event_view);
        m_distributed_view->m_entity_view.initialize(m_world_view_index, entity_manager);
        m_distributed_view->m_replication_scheduler.register_client(_replication_scheduler_client_index_entity_manager_view, &m_distributed_view->m_entity_view);
        entity_manager->register_view(m_world_view_index, &m_distributed_view->m_entity_view);
        m_distributed_view->m_control_view.initialize(&m_distributed_view->m_telemetry_provider);
        m_distributed_view->m_replication_scheduler.register_client(_replication_scheduler_client_index_control_view, &m_distributed_view->m_control_view);
        m_distributed_view->m_game_results_replicator.initialize(this);

        if (m_view_type == _simulation_view_type_distributed_to_remote_authority && !m_distributed_view->m_entity_view.is_replicating())
        {
            m_distributed_view->m_entity_view.start_replication();
            m_distributed_view->m_event_view.start_replication();
        }
    }

    {
        unsigned long client_flags[4];
        long client_count = 0;
        c_network_channel_client * clients[4];

        if (is_distributed())
        {
            assert_tag_debug_untracked_jul_11_2011(376, m_distributed_view);
            client_flags[client_count] =
                FLAG(_network_channel_client_simulation_client_bit) |
                FLAG(_network_channel_client_wants_retired_events_bit) |
                FLAG(_network_channel_client_can_lose_connection_bit);
            clients[client_count] = &m_distributed_view->m_replication_scheduler;
            client_count++;
        }

        m_channel_interface.initialize(m_world->is_authority(), is_distributed(), this, simulation_notify_channel_closure, client_count, client_flags, clients);
    }

    channel->attach_simulation(&m_channel_interface);
    m_simulation_active = false;

    generate_event(_event_message, "networking:simulation:view:attach_channel: view %s connected, sending current mode(%d/%d)", get_view_description(), m_view_establishment_mode, m_view_establishment_identifier);
    set_view_establishment(m_view_establishment_mode, m_view_establishment_identifier);
}

void c_simulation_view::detach_channel(void)
{
    assert_tag_debug_untracked_jul_11_2011(406, exists());
    assert_tag_debug_untracked_jul_11_2011(407, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(409, m_channel_manager);
    assert_tag_debug_untracked_jul_11_2011(410, m_channel_index!=NONE);
    assert_tag_debug_untracked_jul_11_2011(411, m_channel!=NULL);
    assert_tag_debug_untracked_jul_11_2011(412, m_channel_connection_identifier!=NONE);

    if (get_view_establishment_mode() != _simulation_view_establishment_mode_none)
    {
        generate_event(_event_message, "networking:simulation:view: view %s detaching from channel, setting mode to none(%d/%d)", get_view_description(), _simulation_view_establishment_mode_none, NONE);
        set_view_establishment(_simulation_view_establishment_mode_none, NONE);
    }
    assert_tag_debug_untracked_jul_11_2011(424, !established());

    m_channel->detach_simulation(&m_channel_interface);
    m_channel_interface.dispose();

    if (is_distributed())
    {
        c_replication_event_manager * event_manager = m_world->get_event_manager();
        c_replication_entity_manager * entity_manager = m_world->get_entity_manager();

        assert_tag_debug_untracked_jul_11_2011(438, event_manager);
        assert_tag_debug_untracked_jul_11_2011(439, entity_manager);
        assert_tag_debug_untracked_jul_11_2011(440, m_distributed_view);

        m_distributed_view->m_replication_scheduler.deregister_client(_replication_scheduler_client_index_entity_manager_view);
        m_distributed_view->m_replication_scheduler.deregister_client(_replication_scheduler_client_index_event_manager_view);
        m_distributed_view->m_replication_scheduler.deregister_telemetry_provider();
        entity_manager->deregister_view(m_world_view_index);
        event_manager->deregister_view(m_world_view_index);
        m_distributed_view->m_control_view.destroy();
        m_distributed_view->m_event_view.destroy();
        m_distributed_view->m_entity_view.destroy();
        m_distributed_view->m_replication_scheduler.destroy();
        m_distributed_view->m_game_results_replicator.destroy();
    }
    else if (is_synchronous())
    {
        m_synchronous_catchup_manager.destroy();
    }

    generate_event(_event_message, "networking:simulation:view: view %s, releasing observer %d from observer channel %d", get_view_description(), _network_channel_manager_owner_simulation, m_channel_index);
    m_channel_manager->channel_release(_network_channel_manager_owner_simulation, m_channel_index);

    m_channel_connection_identifier = NONE;
    m_channel = NULL;
    m_channel_index = NONE;
    m_channel_manager = NULL;
}

bool c_simulation_view::observer_channel_get_bandwidth_events(long bandwidth_event_type_count, long * bandwidth_event_counters) const
{
    bool success = false;
    if (m_channel_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(487, m_channel_manager!=NULL);
        m_channel_manager->channel_get_bandwidth_events(_network_channel_manager_owner_simulation, m_channel_index, bandwidth_event_type_count, bandwidth_event_counters);
        success = true;
    }
    return success;
}

void c_simulation_view::send_message(e_network_message_type message_type, long message_size, void const * message_payload, bool check_for_backlog, bool low_priority) const
{
    if (!m_world->is_out_of_sync())
    {
        if (m_channel_index != NONE)
        {
            assert_tag_debug_untracked_jul_11_2011(513, m_channel_manager!=NULL);
            if (check_for_backlog && m_channel_manager->channel_backlogged(_network_channel_manager_owner_simulation, m_channel_index, message_type, low_priority))
            {
                m_channel_manager->channel_set_waiting_on_backlog(_network_channel_manager_owner_simulation, m_channel_index, message_type, low_priority);
            }
            else
            {
                m_channel_manager->channel_send_message(_network_channel_manager_owner_simulation, m_channel_index, false, low_priority, message_type, message_size, message_payload);
            }
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(533, is_dead(NULL));
        }
    }
}

void c_simulation_view::no_longer_authority(void)
{
    assert_tag_debug_untracked_jul_11_2011(544, exists());
    generate_event(_event_warning, "networking:simulation:view: view %s is no longer the authority", get_view_description());
    kill_view(_simulation_view_reason_no_longer_authority);
}

long c_simulation_view::get_channel_average_rtt(void) const
{
    s_network_managed_channel_status channel_status;
    m_channel_manager->get_channel_status(get_channel_index(), &channel_status);
    return static_cast<long>(channel_status.average_rtt_ms);
}

void c_simulation_view::go_out_of_sync(void)
{
    assert_tag_debug_untracked_jul_11_2011(568, exists());
    assert_tag_debug_untracked_jul_11_2011(569, m_view_type==_simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(570, m_world!=NULL);
    generate_event(_event_error, "networking:simulation:view: view %s is OUT OF SYNC at update/time [#%d]/[#%d]", get_view_description(), m_world->get_next_update_number(), m_world->get_time_safe());
    kill_view(_simulation_view_reason_out_of_sync);
    determinism_debug_manager_notify_client_out_of_sync(get_machine_index());
}

void c_simulation_view::failed_to_join(void)
{
    assert_tag_debug_untracked_jul_11_2011(588, exists());
    assert_tag_debug_untracked_jul_11_2011(589, is_client_view());
    assert_tag_debug_untracked_jul_11_2011(590, m_world!=NULL);
    generate_event(_event_message, "networking:simulation:view: view %s failed to join remote authority, dying", get_view_description());
    kill_view(_simulation_view_reason_failed_to_join);
}

void c_simulation_view::update(void)
{
    assert_tag_debug_untracked_jul_11_2011(603, exists());
    assert_tag_debug_untracked_jul_11_2011(604, m_world!=NULL);

    if (!is_dead(NULL) && is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(609, m_distributed_view);
        if (m_distributed_view->m_entity_view.has_fatal_error())
        {
            generate_event(_event_error, "networking:simulation:view: fatal entity replication error raised, dying");
            kill_view(_simulation_view_reason_replication_entity_error);
        }
        else if (m_distributed_view->m_event_view.has_fatal_error())
        {
            generate_event(_event_error, "networking:simulation:view: fatal event replication error raised, dying");
            kill_view(_simulation_view_reason_replication_event_error);
        }
        else if (m_distributed_view->m_game_results_replicator.has_fatal_error())
        {
            generate_event(_event_error, "networking:simulation:view: fatal game results replication error raised, dying");
            kill_view(_simulation_view_reason_replication_game_results_error);
        }
    }

    if (!is_dead(NULL) && is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(632, m_distributed_view);
        m_distributed_view->m_game_results_replicator.update();
    }

    if (!is_dead(NULL) && is_synchronous() && get_view_establishment_mode() == _simulation_view_establishment_mode_joining)
    {
        if (!m_synchronous_catchup_manager.update())
        {
            generate_event(_event_error, "networking:simulation:view: failed to update sync join catchup manager");
            kill_view(_simulation_view_reason_synchronous_join_catchup);
        }
    }
}

void c_simulation_view::set_view_establishment(e_simulation_view_establishment_mode establishment_mode, long establishment_identifier)
{
    assert_tag_debug_untracked_jul_11_2011(659, exists());
    assert_tag_debug_untracked_jul_11_2011(660, establishment_mode>=0 && establishment_mode<k_simulation_view_establishment_mode_count);
    assert_tag_debug_untracked_jul_11_2011(663, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(664, m_channel!=NULL);

    if (is_dead(NULL))
    {
        assert_tag_debug_untracked_jul_11_2011(669, establishment_mode==_simulation_view_establishment_mode_none);
    }

    bool valid_mode;
    if (establishment_mode < _simulation_view_establishment_mode_established)
    {
        valid_mode = establishment_identifier == NONE;
    }
    else if (establishment_mode == _simulation_view_establishment_mode_established)
    {
        valid_mode = establishment_identifier >= 0 && establishment_identifier != m_illegal_view_establishment_identifier;
    }
    else if (m_view_establishment_mode == _simulation_view_establishment_mode_active && establishment_mode == _simulation_view_establishment_mode_joining)
    {
        generate_event(_event_message, "networking:simulation:view: we are currently active, but are going back to joining (this is allowed)");
        valid_mode = establishment_identifier >= 0 && establishment_identifier != m_illegal_view_establishment_identifier;
    }
    else
    {
        valid_mode = establishment_identifier == m_view_establishment_identifier &&
            establishment_identifier != m_illegal_view_establishment_identifier &&
            establishment_mode == m_view_establishment_mode + 1;
    }

    if (!valid_mode)
    {
        generate_event(_event_error, "networking:simulation:view: view %s mode logic error: not uniformly ascending while above established (%d/%d -> %d/%d)", get_view_description(), m_view_establishment_mode, m_view_establishment_identifier, establishment_mode, establishment_identifier);
        kill_view(_simulation_view_reason_mode_error);
    }
    else if (m_view_establishment_mode == establishment_mode && m_view_establishment_identifier == establishment_identifier)
    {
        generate_event(_event_status, "networking:simulation:view: view %s suppressing duplicate mode %d/%d", get_view_description(), m_view_establishment_mode, m_view_establishment_identifier);
    }
    else
    {
        generate_event(_event_status, "networking:simulation:view: view %s mode change %d/%d -> %d/%d", get_view_description(), m_view_establishment_mode, m_view_establishment_identifier, establishment_mode, establishment_identifier);
        if (establishment_mode == _simulation_view_establishment_mode_none && m_view_establishment_identifier != NONE)
        {
            m_last_valid_view_establishment_identifier = m_view_establishment_identifier;
        }
        m_view_establishment_mode = establishment_mode;
        m_view_establishment_identifier = establishment_identifier;
        send_establishment_message();
        update_view_activation_state();
    }
}

void c_simulation_view::send_establishment_message(void)
{
    s_network_message_view_establishment message;
    memset(&message, 0, sizeof(message));
    message.establishment_mode = m_view_establishment_mode;
    message.establishment_identifier = m_view_establishment_identifier;

    if (m_view_establishment_mode == _simulation_view_establishment_mode_established)
    {
        message.signature_exists = establishment_add_cache_file_signature(&message.signature_size_bytes, sizeof(message.signature_data), message.signature_data);
        message.game_options_checksum_exists = game_options_build_checksum(game_options_get(), &message.game_options_checksum);
        if (g_dump_game_options_on_establish_fail)
        {
            write_buffer_to_file("game_options_crc.bin", game_options_get(), sizeof(s_game_options));
        }
    }

    send_message(_network_message_type_view_establishment, sizeof(message), &message, false, false);
}

void write_buffer_to_file(char const * file_name, void const * buffer, long buffer_size)
{
    c_debug_output_path output_path;
    unsigned long error_code = 0;
    s_file_reference file_reference;
    file_reference_create_from_path(&file_reference, output_path.get_path(file_name), false);
    if (file_exists(&file_reference))
    {
        file_delete(&file_reference);
    }
    if (file_create(&file_reference) && file_open(&file_reference, 2, &error_code))
    {
        file_write(&file_reference, buffer_size, buffer);
    }
    file_close(&file_reference);
}

bool c_simulation_view::handle_remote_establishment(
    e_simulation_view_establishment_mode establishment_mode,
    long establishment_identifier,
    long signature_size_bytes,
    unsigned char const * signature_data,
    bool game_options_checksum_exists,
    unsigned long game_options_checksum)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(809, exists());
    assert_tag_debug_untracked_jul_11_2011(810, establishment_mode>=0 && establishment_mode<k_simulation_view_establishment_mode_count);

    if (m_world != NULL && m_channel != NULL)
    {
        bool send_current_mode = false;
        long previous_mode = m_view_establishment_mode;
        long previous_identifier = m_view_establishment_identifier;
        long previous_remote_mode = m_remote_establishment_mode;
        long previous_remote_identifier = m_remote_establishment_identifier;

        m_remote_establishment_mode = establishment_mode;
        m_remote_establishment_identifier = establishment_identifier;

        if (is_dead(NULL))
        {
            generate_event(_event_message, "networking:simulation:view: view %s remote %s mode %d/%d -> %d/%d but we are dead (currently %d/%d)", get_view_description(), is_client_view() ? "client" : "authority", previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
        }
        else if (is_client_view())
        {
            if (m_view_establishment_mode < _simulation_view_establishment_mode_established)
            {
                assert_tag_debug_untracked_jul_11_2011(848, m_view_establishment_identifier==NONE);
                if (m_remote_establishment_mode < _simulation_view_establishment_mode_established && m_remote_establishment_identifier == NONE)
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d is non-established (authority %d/%d)", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                }
                else
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d is erroneously established (authority %d/%d), resending", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                    send_current_mode = true;
                }
            }
            else if (m_view_establishment_mode == _simulation_view_establishment_mode_established)
            {
                assert_tag_debug_untracked_jul_11_2011(872, m_view_establishment_identifier>=0);
                if (m_remote_establishment_mode == _simulation_view_establishment_mode_established && m_remote_establishment_identifier == m_view_establishment_identifier)
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d acknowledging establishment (authority %d/%d)", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                }
                else if (previous_remote_mode == _simulation_view_establishment_mode_established && previous_remote_identifier == m_view_establishment_identifier)
                {
                    generate_event(_event_warning, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d abort establishment (authority %d/%d), dying", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                    kill_view(_simulation_view_reason_mode_error);
                }
                else if (m_remote_establishment_mode < _simulation_view_establishment_mode_connected)
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d disconnects client (authority %d/%d), disconnecting", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                    set_view_establishment(_simulation_view_establishment_mode_connected, NONE);
                }
                else
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d does not establish (authority %d/%d), waiting", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                    send_current_mode = true;
                }
            }
            else
            {
                assert_tag_debug_untracked_jul_11_2011(926, m_view_establishment_identifier>=0);
                if (m_remote_establishment_mode == _simulation_view_establishment_mode_none)
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d died (authority %d/%d), dying", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                    kill_view(_simulation_view_reason_remote_ended);
                }
                else if (m_remote_establishment_identifier == m_view_establishment_identifier &&
                    m_remote_establishment_mode == _simulation_view_establishment_mode_joining &&
                    previous_remote_mode == _simulation_view_establishment_mode_active)
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d acknowledged (active to join) (authority %d/%d)", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                }
                else if (m_remote_establishment_identifier == m_view_establishment_identifier &&
                    m_remote_establishment_mode > _simulation_view_establishment_mode_established &&
                    m_remote_establishment_mode <= m_view_establishment_mode &&
                    m_remote_establishment_mode == previous_remote_mode + 1)
                {
                    generate_event(_event_message, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d acknowledged (authority %d/%d)", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                }
                else
                {
                    generate_event(_event_error, "networking:simulation:view: view %s remote client mode %d/%d -> %d/%d establishment error (authority %d/%d), dying", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
                    kill_view(_simulation_view_reason_mode_error);
                }
            }
        }
        else if (establishment_mode == _simulation_view_establishment_mode_established && m_view_establishment_identifier == NONE)
        {
            generate_event(_event_message, "networking:simulation:view: view %s remote authority mode %d/%d -> %d/%d initiating establishment (currently %d/%d)", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
            set_view_establishment(establishment_mode, establishment_identifier);
        }
        else if (establishment_mode >= _simulation_view_establishment_mode_established && m_view_establishment_identifier == establishment_identifier)
        {
            generate_event(_event_message, "networking:simulation:view: view %s remote authority mode %d/%d -> %d/%d continuing establishment (currently %d/%d)", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
            set_view_establishment(establishment_mode, establishment_identifier);
        }
        else if (m_view_establishment_mode >= _simulation_view_establishment_mode_established)
        {
            generate_event(_event_message, "networking:simulation:view: view %s remote authority mode %d/%d -> %d/%d disconnects us (currently %d/%d), dying", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
            kill_view(_simulation_view_reason_remote_ended);
        }
        else if (previous_remote_mode == _simulation_view_establishment_mode_none && establishment_mode > _simulation_view_establishment_mode_none)
        {
            generate_event(_event_message, "networking:simulation:view: view %s remote authority mode %d/%d -> %d/%d newly created, resending local mode %d/%d", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
            send_current_mode = true;
        }
        else
        {
            generate_event(_event_message, "networking:simulation:view: view %s remote authority mode %d/%d -> %d/%d ignored as unestablished/unrecognized (currently %d/%d)", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier, m_view_establishment_mode, m_view_establishment_identifier);
        }

        if (!is_dead(NULL))
        {
            if (signature_size_bytes != NONE)
            {
                if (establishment_verify_cache_file_signature(signature_size_bytes, signature_data))
                {
                    generate_event(_event_message, "networking:simulation:view: view %s signature check succeeded", get_view_description());
                }
                else
                {
                    generate_event(_event_error, "networking:simulation:view: view %s remote mode %d/%d -> %d/%d signature was not valid, dying", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier);
                    kill_view(_simulation_view_reason_signature_invalid);
                }
            }

            if (game_options_checksum_exists)
            {
                unsigned long local_game_options_checksum = 0;
                if (game_options_build_checksum(game_options_get(), &local_game_options_checksum))
                {
                    if (local_game_options_checksum == game_options_checksum)
                    {
                        generate_event(_event_message, "networking:simulation:view: view %s game options checksum succeeded", get_view_description());
                    }
                    else
                    {
                        generate_event(_event_error, "networking:simulation:view: view %s remote mode %d/%d -> %d/%d game options checksum did not match, dying", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier);
                        if (g_dump_game_options_on_establish_fail)
                        {
                            write_buffer_to_file("game_options_crc_fail.bin", game_options_get(), sizeof(s_game_options));
                        }
                        kill_view(_simulation_view_reason_game_options_mismatch);
                    }
                }
            }

            if (establishment_mode == _simulation_view_establishment_mode_established && (signature_size_bytes == NONE || !game_options_checksum_exists))
            {
                generate_event(_event_error, "networking:simulation:view: view %s remote mode %d/%d -> %d/%d did not provide signature when it should have, dying", get_view_description(), previous_remote_mode, previous_remote_identifier, m_remote_establishment_mode, m_remote_establishment_identifier);
                kill_view(_simulation_view_reason_mode_error);
            }
        }

        if (send_current_mode)
        {
            send_establishment_message();
        }
        update_view_activation_state();
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:view: view %s ignoring mode %d/%d, not attached to a channel", get_view_description(), establishment_mode, establishment_identifier);
    }

    return success;
}

bool c_simulation_view::establishment_add_cache_file_signature(long * signature_size_bytes, long signature_data_maximum_size, unsigned char * signature_data) const
{
    long local_signature_size = 0;
    unsigned char const * local_signature = NULL;

    assert_tag_debug_untracked_jul_11_2011(1120, signature_size_bytes);
    assert_tag_debug_untracked_jul_11_2011(1121, signature_data);

    if (cache_file_get_content_signature(&local_signature_size, &local_signature))
    {
        assert_tag_debug_untracked_jul_11_2011(1125, local_signature_size>=0 && local_signature_size<=signature_data_maximum_size);
        *signature_size_bytes = local_signature_size;
        if (local_signature_size > 0)
        {
            memcpy(signature_data, local_signature, local_signature_size);
        }
    }
    else
    {
        generate_event(_event_message, "networking:simulation:view: unable to get the cache file signature");
        *signature_size_bytes = 0;
    }

    return true;
}

bool cache_file_get_content_signature(long * signature_size, unsigned char const ** signature)
{
    *signature_size = 0;
    *signature = NULL;
    return true;
}

bool c_simulation_view::establishment_verify_cache_file_signature(long foreign_signature_size, unsigned char const * foreign_signature_bytes) const
{
    bool success = false;
    long local_signature_size = 0;
    unsigned char const * local_signature_bytes = NULL;

    if (cache_file_get_content_signature(&local_signature_size, &local_signature_bytes))
    {
        bool use_full_language_dependent_signature = !game_options_valid() || !game_is_campaign_or_survival();
        if (cache_file_content_signatures_match(foreign_signature_size, foreign_signature_bytes, local_signature_size, local_signature_bytes, use_full_language_dependent_signature))
        {
            generate_event(_event_message, "networking:simulation:view: signature match (%s), received signature that matches our local one (%s)",
                use_full_language_dependent_signature ? "full language dependent" : "language neutral only",
                cache_file_signature_summary(local_signature_size, local_signature_bytes).get_string());
            success = true;
        }
        else
        {
            generate_event(_event_error, "networking:simulation:view: signature MISMATCH (%s), received signature (%s) does not match our local one (%s)",
                use_full_language_dependent_signature ? "full language dependent" : "language neutral only",
                cache_file_signature_summary(foreign_signature_size, foreign_signature_bytes).get_string(),
                cache_file_signature_summary(local_signature_size, local_signature_bytes).get_string());
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation:view: signature MISMATCH, failed to get local signature");
    }

    return success;
}

bool cache_file_content_signatures_match(long signature_size_a, unsigned char const * signature_a, long signature_size_b, unsigned char const * signature_b, bool full_language_dependent)
{
    return true;
}

c_string_builder cache_file_signature_summary(long signature_size, unsigned char const * signature)
{
    return c_string_builder(
        "%d bytes, %02X:%02X:%02X:%02X:...",
        signature_size,
        signature_size > 0 ? signature[0] : 0,
        signature_size > 1 ? signature[1] : 0,
        signature_size > 2 ? signature[2] : 0,
        signature_size > 3 ? signature[3] : 0);
}

void c_simulation_view::notify_closed(void)
{
    assert_tag_debug_untracked_jul_11_2011(1187, exists());
    assert_tag_debug_untracked_jul_11_2011(1188, m_channel!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1189, m_channel_connection_identifier!=NONE);
    generate_event(_event_message, "networking:simulation:view: view %s channel closed at update/time [#%d]/[#%d]", get_view_description(), m_world->get_next_update_number(), m_world->get_time_safe());
    kill_view(_simulation_view_reason_channel_disconnect);
    detach_channel();
}

bool c_simulation_view::client_join_is_finished(void) const
{
    bool join_finished = false;
    assert_tag_debug_untracked_jul_11_2011(1208, exists());
    assert_tag_debug_untracked_jul_11_2011(1209, is_client_view());
    assert_tag_debug_untracked_jul_11_2011(1210, m_view_establishment_mode==_simulation_view_establishment_mode_joining);

    if (is_distributed())
    {
        if (distributed_join_in_progress())
        {
            // still replicating the entities that are required to join
        }
        else
        {
            join_finished = true;
        }
    }
    else if (is_synchronous())
    {
        join_finished = m_synchronous_catchup_manager.is_ready();
    }
    else
    {
        join_finished = true;
    }

    return join_finished;
}

c_flags_no_init<long, unsigned long, 16> c_simulation_view::get_acknowledged_player_mask(void) const
{
    assert_tag_debug_untracked_jul_11_2011(1239, exists());
    assert_tag_debug_untracked_jul_11_2011(1240, is_client_view());
    assert_tag_debug_untracked_jul_11_2011(1241, established());
    return m_simulation_player_acknowledged_mask;
}

void c_simulation_view::force_unacknowledge_player(long player_index)
{
    assert_tag_debug_untracked_jul_11_2011(1250, exists());
    assert_tag_debug_untracked_jul_11_2011(1251, is_client_view());
    assert_tag_debug_untracked_jul_11_2011(1252, established());
    assert_tag_debug_untracked_jul_11_2011(1256, m_world);
    assert_tag_debug_untracked_jul_11_2011(1257, !m_world->get_player_active_mask().test(player_index));
    assert_tag_debug_untracked_jul_11_2011(1259, player_index>=0 && player_index<k_maximum_players);
    m_simulation_player_acknowledged_mask.set(player_index, false);
    m_world->verify_player_activation();
}

bool c_simulation_view::handle_player_acknowledge(
    c_flags_no_init<long, unsigned long, 16> player_valid_mask,
    c_flags_no_init<long, unsigned long, 16> player_in_game_mask,
    s_player_identifier const * player_identifiers)
{
    bool handled = false;
    assert_tag_debug_untracked_jul_11_2011(1275, player_identifiers);
    assert_tag_debug_untracked_jul_11_2011(1276, exists());
    assert_tag_debug_untracked_jul_11_2011(1277, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1278, is_client_view());

    if (established())
    {
        c_flags_no_init<long, unsigned long, 16> previous_acknowledged_mask = m_simulation_player_acknowledged_mask;
        c_flags_no_init<long, unsigned long, 16> acknowledged_mask;
        acknowledged_mask.clear();

        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            if (player_valid_mask.test(player_index) &&
                player_in_game_mask.test(player_index) &&
                m_world->player_is_in_game(player_index, &player_identifiers[player_index]))
            {
                acknowledged_mask.set(player_index, true);
            }
        }

        if (client_in_game())
        {
            c_flags_no_init<long, unsigned long, 16> player_active_mask = m_world->get_player_active_mask();
            if (!(player_active_mask & ~acknowledged_mask).is_clear())
            {
                generate_event(_event_error, "networking:simulation:view: view [%s] player-acknowledge exists/ingame [0x%04X]/[0x%04X]: ack [0x%04X] -> [0x%04X] unacknowledges active players (host exists/ingame/active [0x%04X]/[0x%04X]/[0x%04X]), view must die",
                    get_view_description(),
                    player_valid_mask.get_unsafe(),
                    player_in_game_mask.get_unsafe(),
                    previous_acknowledged_mask.get_unsafe(),
                    acknowledged_mask.get_unsafe(),
                    m_world->get_player_exists_mask(),
                    m_world->get_player_in_game_mask(),
                    m_world->get_player_active_mask());
                kill_view(_simulation_view_reason_player_activation_error);
            }
        }

        m_simulation_player_acknowledged_mask = acknowledged_mask;
        m_world->verify_player_activation();

        generate_event(_event_message, "networking:simulation:view: view %s player-acknowledge exists/ingame 0x%04X/0x%04X: ack %s/0x%04X -> %s/0x%04X (host exists/ingame/active 0x%04X/0x%04X/0x%04X)",
            get_view_description(),
            player_valid_mask.get_unsafe(),
            player_in_game_mask.get_unsafe(),
            client_in_game() ? "ingame" : "joining",
            previous_acknowledged_mask.get_unsafe(),
            !established() ? "dying" : (m_world->view_has_acknowledged_active_players(this) ? "ready" : "pending"),
            acknowledged_mask.get_unsafe(),
            m_world->get_player_exists_mask(),
            m_world->get_player_in_game_mask(),
            m_world->get_player_active_mask());
        handled = true;
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:view: view %s ignoring player-acknowledge 0x%04X/0x%04X, not established (mode %d/%d remote %d/%d)",
            get_view_description(),
            player_valid_mask,
            player_in_game_mask,
            m_view_establishment_mode,
            m_view_establishment_identifier,
            m_remote_establishment_mode,
            m_remote_establishment_identifier);
    }

    return handled;
}

bool c_simulation_view::handle_synchronous_update(simulation_update const * update, s_simulation_update_metadata const * metadata, unsigned long a3, bool * a4)
{
    assert_tag_debug_untracked_jul_11_2011(1350, exists());
    assert_tag_debug_untracked_jul_11_2011(1351, m_view_type==_simulation_view_type_synchronous_to_remote_authority);
    assert_tag_debug_untracked_jul_11_2011(1352, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1353, update);
    assert_tag_debug_untracked_jul_11_2011(1354, metadata);

    bool success = false;
    *a4 = false;
    if (m_world->get_state() == _simulation_world_state_active)
    {
        if (!m_world->handle_synchronous_update(update, metadata, a3, a4))
        {
            generate_event(_event_error, "networking:simulation_view: View %s failed to handle simulation update %d World state: %d", get_view_description(), update->update_number, m_world->get_state());
        }
        else
        {
            success = true;
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation_view: View %s rejecting update %d because its world is not in the active state. World state: %d", get_view_description(), update->update_number, m_world->get_state());
    }
    return success;
}

bool c_simulation_view::handle_synchronous_playback_control(e_network_synchronous_playback_control type, long identifier, long update_number, unsigned long a4)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1394, exists());
    assert_tag_debug_untracked_jul_11_2011(1395, m_view_type==_simulation_view_type_synchronous_to_remote_authority);
    assert_tag_debug_untracked_jul_11_2011(1396, m_world!=NULL);

    if (m_world->is_playback() && !m_world->is_authority())
    {
        success = m_world->handle_synchronous_playback_control(type, identifier, update_number, a4);
    }
    else
    {
        generate_event(_event_error, "networking:simulation:view: synchronous-playback-control rejected, we are not a playback client");
    }
    return success;
}

bool c_simulation_view::handle_distributed_game_results(long establishment_identifier, long update_number, s_game_results_incremental_update const * incremental_update)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1418, exists());
    assert_tag_debug_untracked_jul_11_2011(1419, m_view_type==_simulation_view_type_distributed_to_remote_authority);
    assert_tag_debug_untracked_jul_11_2011(1420, m_distributed_view);

    if (establishment_identifier == m_view_establishment_identifier)
    {
        success = m_distributed_view->m_game_results_replicator.handle_update(update_number, incremental_update);
    }
    else if (establishment_identifier < m_view_establishment_identifier)
    {
        generate_event(_event_message, "networking:simulation:view: ignoring incremental game results (message establishment identifier %d < current %d)", establishment_identifier, m_view_establishment_identifier);
        success = true;
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:view: failing to handle incremental game results (message establishment identifier [%d] > current [%d])", establishment_identifier, m_view_establishment_identifier);
    }
    return success;
}

c_simulation_view_synchronous_catchup_manager * c_simulation_view::get_synchronous_catchup_manager(void)
{
    return &m_synchronous_catchup_manager;
}

bool c_simulation_view::handle_synchronous_actions(long action_number, long client_update_number, unsigned long valid_user_mask, s_static_array<s_player_action, 4> const & user_actions, unsigned long a5)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1463, exists());
    assert_tag_debug_untracked_jul_11_2011(1464, m_view_type==_simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(1465, m_world!=NULL);

    if (m_world->is_playback())
    {
        generate_event(_event_warning, "networking:simulation:view: view %s synchronous-actions discarded, we are a playback view not a game view", get_view_description());
    }
    else if (action_number < m_synchronous_received_action_number || client_update_number < m_synchronous_acknowledged_update_number)
    {
        generate_event(_event_warning, "networking:simulation:view: view %s synchronous-actions discarded action/update [#%d]/[#%d] < most recent [#%d]/[#%d]", get_view_description(), action_number, client_update_number, m_synchronous_received_action_number, m_synchronous_acknowledged_update_number);
    }
    else if (client_update_number >= m_world->get_next_update_number())
    {
        generate_event(_event_warning, "networking:simulation:view: view [%s] synchronous-actions discarded action/update [#%d]/[#%d] in the future (update/time [#%d]/[#%d])", get_view_description(), action_number, client_update_number, m_world->get_next_update_number(), m_world->get_time_safe());
    }
    else if (m_world->get_state() == _simulation_world_state_active)
    {
        m_synchronous_received_action_number = action_number;
        m_synchronous_acknowledged_update_number = client_update_number;
        m_world->handle_synchronous_client_actions(&m_machine_identifier, valid_user_mask, user_actions, a5);
        success = true;
    }
    else
    {
        generate_event(_event_message, "networking:simulation:view: view %s synchronous-actions discarded action/update [#%d]/[#%d], world not active", get_view_description(), action_number, client_update_number);
        success = true;
    }
    return success;
}

bool c_simulation_view::handle_synchronous_acknowledge(long client_update_number)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1523, exists());
    assert_tag_debug_untracked_jul_11_2011(1524, m_view_type==_simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(1525, m_world!=NULL);

    if (m_world->get_state() == _simulation_world_state_active)
    {
        m_synchronous_acknowledged_update_number = client_update_number;
        success = true;
    }
    else
    {
        generate_event(_event_message, "networking:simulation:view: view %s synchronous-acknowledge discarded update [#%d], world not active", get_view_description(), client_update_number);
        success = true;
    }
    return success;
}

bool c_simulation_view::handle_synchronous_join_catchup(s_network_message_synchronous_join_catchup const * message)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(1553, exists());
    assert_tag_debug_untracked_jul_11_2011(1554, is_synchronous());
    assert_tag_debug_untracked_jul_11_2011(1555, m_world!=NULL);

    if (m_world->get_state() == _simulation_world_state_joining)
    {
        if (m_synchronous_catchup_manager.handle_message(message))
        {
            success = true;
        }
        else
        {
            generate_event(_event_warning, "networking:simulation:view: view %s synchronous-join-catchup discarded [source %s type %s] for view", get_view_description(), k_simulation_view_synchronous_catchup_message_source_strings[message->m_source], k_simulation_view_synchronous_catchup_message_type_strings[message->m_type]);
        }
    }
    else
    {
        generate_event(_event_warning, "networking:simulation:view: view %s synchronous-join-catchup discarded [source %s type %s], world not joining", get_view_description(), k_simulation_view_synchronous_catchup_message_source_strings[message->m_source], k_simulation_view_synchronous_catchup_message_type_strings[message->m_type]);
    }
    return success;
}

void c_simulation_view::dispatch_synchronous_actions(unsigned long valid_user_mask, s_static_array<s_player_action, 4> const & user_actions)
{
    s_network_message_synchronous_actions message;
    assert_tag_debug_untracked_jul_11_2011(1589, exists());
    assert_tag_debug_untracked_jul_11_2011(1590, m_view_type==_simulation_view_type_synchronous_to_remote_authority);
    assert_tag_debug_untracked_jul_11_2011(1591, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1592, !m_world->is_playback());

    if (active())
    {
        memset(&message, 0, sizeof(message));
        message.action_number = m_synchronous_next_action_number;
        m_synchronous_next_action_number++;
        message.current_update_number = m_world->get_next_update_number() - 1;
        message.valid_user_mask = valid_user_mask;

        for (e_input_user_index user_index = first_input_user(); user_index != k_input_user_none; user_index = next_input_user(user_index))
        {
            if (TEST_BIT(valid_user_mask, user_index))
            {
                message.actions[user_index] = user_actions[user_index];

                unsigned char action_buffer[sizeof(s_player_action)];
                c_bitstream temporary_stream(action_buffer, sizeof(action_buffer));
                temporary_stream.begin_writing(1);
                player_action_encode(&temporary_stream, &message.actions[user_index]);
                temporary_stream.finish_writing(NULL);
                temporary_stream.begin_reading();
                bool decode_success = player_action_decode(&temporary_stream, &message.actions[user_index]);
                assert_tag_debug_untracked_jul_11_2011(1625, !temporary_stream.error_occurred());
                temporary_stream.finish_reading();
                assert_tag_debug_untracked_jul_11_2011(1629, decode_success);
            }
        }

        send_message(_network_message_type_synchronous_actions, sizeof(message), &message, true, false);
    }
}

void c_simulation_view::dispatch_synchronous_update(simulation_update const * update, s_simulation_update_metadata const * metadata)
{
    assert_tag_debug_untracked_jul_11_2011(1651, exists());
    assert_tag_debug_untracked_jul_11_2011(1652, m_view_type==_simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(1653, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1654, update);
    assert_tag_debug_untracked_jul_11_2011(1655, metadata);

    if (m_view_establishment_mode == _simulation_view_establishment_mode_active)
    {
        s_network_message_synchronous_update message;
        memset(&message, 0, sizeof(message));
        message.update = *update;
        message.metadata = *metadata;

        for (long player_index = 0; player_index < k_maximum_players; player_index++)
        {
            if (TEST_BIT(message.update.player_flags, player_index))
            {
                message.update.player_actions[player_index].m_unknown_B4 = network_time_since(message.update.player_actions[player_index].creation_time);
            }
        }

        send_message(_network_message_type_synchronous_update, sizeof(message), &message, false, false);
    }
    else
    {
        generate_event(_event_message, "networking:simulation:view: view %s not yet in game, skipping synchronous-update [#%d]", get_view_description(), update->update_number);
    }
}

long network_time_since(unsigned long timestamp)
{
    return network_time_difference_msec(timestamp, network_time_get());
}

unsigned long network_time_get(void)
{
    return network_time_globals.clock_paused ? network_time_globals.time : network_time_get_exact();
}

unsigned long network_time_get_exact(void)
{
    return system_milliseconds();
}

long network_time_difference_msec(unsigned long start_time, unsigned long end_time)
{
    return end_time - start_time;
}

void c_simulation_view::dispatch_synchronous_playback_control(e_network_synchronous_playback_control type, long identifier, long update_number)
{
    assert_tag_debug_untracked_jul_11_2011(1697, exists());
    assert_tag_debug_untracked_jul_11_2011(1698, m_view_type==_simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(1699, m_world!=NULL);

    s_network_message_synchronous_playback_control message;
    memset(&message, 0, sizeof(message));
    message.type = type;
    message.identifier = identifier;
    message.update_number = update_number;
    send_message(_network_message_type_synchronous_playback_control, sizeof(message), &message, false, false);
}

long c_simulation_view::synchronous_client_get_acknowledged_update_number(void)
{
    assert_tag_debug_untracked_jul_11_2011(1714, exists());
    assert_tag_debug_untracked_jul_11_2011(1715, m_view_type==_simulation_view_type_synchronous_to_remote_client);
    return m_synchronous_acknowledged_update_number;
}

bool c_simulation_view::synchronous_client_get_implied_queue_length(long update_number, long * queue_length)
{
    long acknowledged_update_number = synchronous_client_get_acknowledged_update_number();
    *queue_length = 0;
    bool success = false;
    if (acknowledged_update_number != NONE)
    {
        *queue_length = update_number - 1 - acknowledged_update_number;
        long average_rtt_msec = get_channel_average_rtt();
        float tick_length_msec = game_tick_length() * 1000.0f;
        *queue_length -= static_cast<long>(
            ceil(static_cast<float>(average_rtt_msec) / tick_length_msec) +
            real_sgn(ceil(static_cast<float>(average_rtt_msec) / tick_length_msec)) * 0.5f);
        *queue_length = int_floor(*queue_length, 0);
        success = true;
    }
    return success;
}

void c_simulation_view::update_view_activation_state(void)
{
    bool simulation_established = false;
    bool simulation_active = false;

    if (m_world != NULL && m_channel != NULL && m_view_establishment_identifier == m_remote_establishment_identifier)
    {
        simulation_established = m_view_establishment_mode >= _simulation_view_establishment_mode_established &&
            m_remote_establishment_mode >= _simulation_view_establishment_mode_established;
        simulation_active = m_view_establishment_mode >= _simulation_view_establishment_mode_active &&
            m_remote_establishment_mode >= _simulation_view_establishment_mode_active;
    }
    assert_tag_debug_untracked_jul_11_2011(1774, !(simulation_active && !simulation_established));

    if (simulation_established != established())
    {
        generate_event(_event_message, "networking:simulation:view: view %s simulation is now %s", get_view_description(), simulation_established ? "ESTABLISHED" : "NON-ESTABLISHED");
        m_channel_interface.set_established(simulation_established);

        if (!simulation_established)
        {
            if (is_client_view())
            {
                m_simulation_player_acknowledged_mask.clear();
                if (m_view_type == _simulation_view_type_synchronous_to_remote_client)
                {
                    m_synchronous_received_action_number = NONE;
                    m_synchronous_acknowledged_update_number = NONE;
                    generate_event(_event_message, "networking:simulation:view: NO synchronous catchup in progress on server");
                }
                else if (m_view_type == _simulation_view_type_distributed_to_remote_client)
                {
                    distributed_join_abort();
                }
            }
            else if (m_view_type == _simulation_view_type_synchronous_to_remote_authority)
            {
                m_synchronous_next_action_number = 0;
                generate_event(_event_message, "networking:simulation:view: NO synchronous catchup in progress on client");
            }
        }

        if (is_distributed())
        {
            m_distributed_view->m_game_results_replicator.handle_view_establishment(simulation_established);
        }
        m_world->handle_view_establishment(this, simulation_established);
    }

    if (m_simulation_active != simulation_active)
    {
        generate_event(_event_message, "networking:simulation:view: view %s simulation is now %s", get_view_description(), simulation_active ? "ACTIVE" : "INACTIVE");
        m_simulation_active = simulation_active;
        m_world->handle_view_activation(this, m_simulation_active);
    }
}

void c_simulation_view::kill_view(e_simulation_view_reason death_reason)
{
    if (!is_dead(NULL))
    {
        generate_event(_event_message, "networking:simulation:view: view %s dying (%s) in mode %d/%d", get_view_description(), get_death_reason_string(death_reason), m_view_establishment_mode, m_view_establishment_identifier);
        set_view_establishment(_simulation_view_establishment_mode_none, NONE);
        m_view_death_reason = death_reason;
    }
}

bool c_simulation_view::distributed_join_initiate(void)
{
    assert_tag_debug_untracked_jul_11_2011(1861, is_distributed());
    assert_tag_debug_untracked_jul_11_2011(1862, m_distributed_view);
    generate_event(_event_message, "networking:simulation:view: view %s distributed-join initiated", get_view_description());
    m_distributed_view->m_entity_view.start_replication();
    m_distributed_view->m_event_view.start_replication();
    return true;
}

bool c_simulation_view::distributed_join_in_progress(void) const
{
    bool in_progress = false;
    assert_tag_debug_untracked_jul_11_2011(1877, m_world!=NULL);
    assert_tag_debug_untracked_jul_11_2011(1878, is_distributed());
    assert_tag_debug_untracked_jul_11_2011(1879, m_distributed_view);

    if (m_distributed_view->m_entity_view.is_replicating())
    {
        c_simulation_entity_database const * entity_database = m_world->get_entity_database();
        c_replication_entity_manager const * entity_manager = m_world->get_entity_manager();
        long entity_index = NONE;
        do
        {
            entity_index = m_distributed_view->m_entity_view.pending_creations_iterate(entity_index);
            if (entity_index != NONE && !entity_manager->is_entity_being_deleted(entity_index) && entity_database->entity_is_required_to_join(entity_index))
            {
                in_progress = true;
                break;
            }
        }
        while (entity_index != NONE);
    }

    generate_event(_event_verbose, "networking:simulation:view: view %s join in-progress %s", get_view_description(), in_progress ? "true" : "false");

    if (in_progress)
    {
        static unsigned long x_last_replication_log_time = network_time_get();
        if (network_time_since(x_last_replication_log_time) > 5000)
        {
            c_simulation_entity_database * entity_database = m_world->get_entity_database();
            c_replication_entity_manager const * entity_manager = m_world->get_entity_manager();
            long entity_index = NONE;
            s_static_array<long, k_simulation_entity_type_count> replicating_type_count;
            s_static_array<long, k_replication_entity_view_state_count> replicating_view_state_count;

            x_last_replication_log_time = network_time_get();
            replicating_type_count.set_all(0);
            replicating_view_state_count.set_all(0);
            do
            {
                entity_index = m_distributed_view->m_entity_view.pending_creations_iterate(entity_index);
                if (entity_index != NONE && !entity_manager->is_entity_being_deleted(entity_index) && entity_database->entity_is_required_to_join(entity_index))
                {
                    s_simulation_entity const * entity = entity_database->entity_get(entity_index);
                    replicating_type_count[entity->entity_type]++;
                    replicating_view_state_count[m_distributed_view->m_entity_view.get_entity_view_state(entity_index)]++;
                }
            }
            while (entity_index != NONE);

            for (long entity_type_index = 0; entity_type_index < k_simulation_entity_type_count; entity_type_index++)
            {
                if (replicating_type_count[entity_type_index] > 0)
                {
                    generate_event(_event_message, "networking:simulation:view: entity type %d/%s %d remaining", entity_type_index, entity_database->get_entity_type_name(static_cast<e_simulation_entity_type>(entity_type_index)), replicating_type_count[entity_type_index]);
                }
            }

            for (long replicating_view_state_type = 0; replicating_view_state_type < k_replication_entity_view_state_count; replicating_view_state_type++)
            {
                if (replicating_view_state_count[replicating_view_state_type] > 0)
                {
                    generate_event(_event_message, "networking:simulation:view: entity view state type %d count %d", replicating_view_state_type, replicating_view_state_count[replicating_view_state_type]);
                }
            }
        }
    }

    return in_progress;
}

void c_simulation_view::distributed_join_complete(void)
{
}

void c_simulation_view::distributed_join_abort(void)
{
    assert_tag_debug_untracked_jul_11_2011(1977, is_distributed());
    assert_tag_debug_untracked_jul_11_2011(1978, m_distributed_view);

    if (m_distributed_view->m_entity_view.is_replicating())
    {
        generate_event(_event_message, "networking:simulation:view: view %s distributed-join terminated", get_view_description());
        m_distributed_view->m_entity_view.stop_replication();
        m_distributed_view->m_event_view.stop_replication();
    }
}

c_replication_control_view * c_simulation_view::get_control_view(void)
{
    assert_tag_debug_untracked_jul_11_2011(1995, exists());
    assert_tag_debug_untracked_jul_11_2011(1997, m_view_type==_simulation_view_type_distributed_to_remote_authority || m_view_type==_simulation_view_type_distributed_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(1998, m_distributed_view);
    return &m_distributed_view->m_control_view;
}

void c_simulation_view::get_statistics(s_simulation_view_statistics * statistics)
{
    memset(statistics, 0, sizeof(*statistics));
    if (is_distributed())
    {
        assert_tag_debug_untracked_jul_11_2011(2012, m_distributed_view);
        m_distributed_view->m_entity_view.get_statistics(&statistics->entity);
        m_distributed_view->m_event_view.get_statistics(&statistics->event);
    }
}

void c_game_results_replicator::initialize(c_simulation_view * view)
{
    generate_event(_event_message, "networking:simulation:view: game results replicator being initialized");
    assert_tag_debug_untracked_jul_11_2011(2027, view!=NULL);
    m_view = view;
    m_receiving_updates = false;
    m_sending_updates = false;
    m_fatal_error = false;
}

void c_game_results_replicator::destroy(void)
{
    generate_event(_event_message, "networking:simulation:view: game results replicator being destroyed");
    assert_tag_debug_untracked_jul_11_2011(2042, !m_sending_updates);
    assert_tag_debug_untracked_jul_11_2011(2043, !m_receiving_updates);
}

void c_game_results_replicator::handle_view_establishment(bool simulation_established)
{
    assert_tag_debug_untracked_jul_11_2011(2051, m_view);
    assert_tag_debug_untracked_jul_11_2011(2052, m_view->is_distributed());

    if (simulation_established)
    {
        assert_tag_debug_untracked_jul_11_2011(2057, !m_sending_updates);
        assert_tag_debug_untracked_jul_11_2011(2058, !m_receiving_updates);
        if (m_view->is_client_view())
        {
            start_sending_updates();
        }
        else
        {
            start_receiving_updates();
        }
    }
    else
    {
        if (m_sending_updates)
        {
            stop_sending_updates();
        }
        if (m_receiving_updates)
        {
            stop_receiving_updates();
        }
        assert_tag_debug_untracked_jul_11_2011(2083, !m_sending_updates);
        assert_tag_debug_untracked_jul_11_2011(2084, !m_receiving_updates);
    }
}

void c_game_results_replicator::update(void)
{
    if (m_view->is_distributed() && m_view->established())
    {
        if (m_view->is_client_view())
        {
            assert_tag_debug_untracked_jul_11_2011(2100, m_sending_updates);
            assert_tag_debug_untracked_jul_11_2011(2101, !game_results_get_game_updating());
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(2106, m_receiving_updates);
            assert_tag_debug_untracked_jul_11_2011(2107, !game_results_get_game_recording());
            assert_tag_debug_untracked_jul_11_2011(2108, game_results_get_game_updating());
        }

        if (m_sending_updates && game_results_get_game_recording())
        {
            if (m_update_timestamp == NONE ||
                (!m_game_results_incremental.finalized && game_results_get_game_finalized()) ||
                network_time_since(m_update_timestamp) > get_network_configuration().simulation.sub_0714.m_u32_0714)
            {
                bool low_priority = true;
                if (m_game_results_incremental.finalized)
                {
                    low_priority = false;
                }

                if (!m_view->observer_channel_backlogged(_network_message_type_distributed_game_results, low_priority))
                {
                    send_game_results_update();
                }
                else
                {
                    m_view->observer_channel_set_waiting_on_backlog(_network_message_type_distributed_game_results, low_priority);
                }
            }
        }
    }
}

void c_game_results_replicator::start_sending_updates(void)
{
    generate_event(_event_status, "networking:simulation:view: starting to send game result updates");
    assert_tag_debug_untracked_jul_11_2011(2153, !m_sending_updates);
    memset(&m_game_results_incremental, 0, sizeof(m_game_results_incremental));
    m_update_timestamp = NONE;
    m_update_number = 0;
    m_sending_updates = true;
}

void c_game_results_replicator::stop_sending_updates(void)
{
    generate_event(_event_message, "networking:simulation:view: stopping the sending of game result updates");
    assert_tag_debug_untracked_jul_11_2011(2172, m_sending_updates);
    m_sending_updates = false;
}

void c_game_results_replicator::start_receiving_updates(void)
{
    generate_event(_event_message, "networking:simulation:view: starting to receive game result updates");
    assert_tag_debug_untracked_jul_11_2011(2183, !m_receiving_updates);
    memset(&m_game_results_incremental, 0, sizeof(m_game_results_incremental));
    m_update_number = 0;
    game_results_start_updating();
    m_receiving_updates = true;
}

void c_game_results_replicator::stop_receiving_updates(void)
{
    generate_event(_event_message, "networking:simulation:view: stoping the reception of game result updates");
    game_results_stop_updating();
    assert_tag_debug_untracked_jul_11_2011(2203, m_receiving_updates);
    m_receiving_updates = false;
}

bool c_game_results_replicator::handle_update(long update_number, s_game_results_incremental_update const * update)
{
    bool success = false;
    if (m_receiving_updates)
    {
        if (m_game_results_incremental.finalized)
        {
            assert_tag_debug_untracked_jul_11_2011(2219, game_results_get_game_finalized());
            generate_event(_event_message, "networking:simulation:view:handle_update: view [%s] ignoring game results update %d as we are already finalized", m_view->get_view_description(), update_number);
        }
        else if (update_number == 0 || update_number == m_update_number || update->finalized)
        {
            generate_event(_event_message, "networking:simulation:view:handle_update: view %s handling game result incremental update %d (finalized - %s)", m_view->get_view_description(), update_number, update->finalized ? "YES" : "NO");
            game_results_apply_incremental_update(&m_game_results_incremental, update);
            game_results_set_incremental(&m_game_results_incremental);
            m_update_number = update_number + 1;
            success = true;
        }
        else
        {
            generate_event(_event_error, "networking:simulation:view:handle_update: view [%s] can not handle game result incremental update, expected update [%d] but received [%d]", m_view->get_view_description(), m_update_number, update_number);
            m_fatal_error = true;
        }
    }
    else
    {
        generate_event(_event_error, "networking:simulation:view:game-results:handle_update: view [%s] not receiving updates", m_view->get_view_description());
    }
    return success;
}

void c_game_results_replicator::send_game_results_update(void)
{
    s_network_message_distributed_game_results message;
    assert_tag_debug_untracked_jul_11_2011(2268, game_results_get_game_recording());
    assert_tag_debug_untracked_jul_11_2011(2269, m_sending_updates);
    assert_tag_debug_untracked_jul_11_2011(2270, m_view->is_distributed());
    assert_tag_debug_untracked_jul_11_2011(2271, m_view->is_client_view());

    if (sizeof(message) >= 64 || (sizeof(message) % sizeof(unsigned long)) != 0)
    {
        memset_big_crossplatform_internal(&message, 0, sizeof(message));
    }
    else if (!(pointer_is_aligned(&message, 2) && (sizeof(message) % sizeof(unsigned long)) == 0))
    {
        memset_big_crossplatform_internal(&message, 0, sizeof(message));
    }
    else
    {
        unsigned long byte_val;
        unsigned long fill_word;
        unsigned long word_count = sizeof(message) / sizeof(unsigned long);
        byte_val = 0;
        fill_word = 0;
        for (unsigned long word_index = 0; word_index < sizeof(message) / sizeof(unsigned long); word_index++)
        {
            reinterpret_cast<unsigned long *>(&message)[word_index] = 0;
        }
    }

    if (game_results_get_game_finalized() && !m_game_results_incremental.finalized)
    {
        generate_event(_event_message, "networking:simulation:view:send_game_results_update: view %s preparing finalized game results update [update %d]", m_view->get_view_description(), m_update_number);
        memset(&m_game_results_incremental, 0, sizeof(m_game_results_incremental));
    }

    bool has_update = game_results_calculate_incremental_update(&m_game_results_incremental, &message.incremental_update);
    if (has_update)
    {
        if (m_game_results_incremental.finalized)
        {
            generate_event(_event_error, "networking:simulation:view:send_game_results_update: view %s attempting to send game result update when results are finalized", m_view->get_view_description());
        }
        else
        {
            generate_event(_event_verbose, "networking:simulation:view:send_game_results_update: view %s sending game result incremental update %d", m_view->get_view_description(), m_update_number);
            message.establishment_identifier = m_view->get_view_establishment_identifier();
            message.update_number = m_update_number;

            {
                bool low_priority = true;
                if (message.incremental_update.finalized)
                {
                    low_priority = false;
                }
                m_view->send_message(_network_message_type_distributed_game_results, sizeof(message), &message, false, low_priority);
            }
            game_results_get_incremental(&m_game_results_incremental);
            m_update_number++;
        }
    }

    m_update_timestamp = network_time_get();
}

bool c_simulation_view::observer_channel_backlogged(e_network_message_type message_type, bool low_priority) const
{
    bool backlogged = false;
    if (m_channel_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2348, m_channel_manager!=NULL);
        backlogged = m_channel_manager->channel_backlogged(_network_channel_manager_owner_simulation, m_channel_index, message_type, low_priority);
    }
    else
    {
        assert_tag_debug_untracked_jul_11_2011(2355, is_dead(NULL));
        backlogged = true;
    }
    return backlogged;
}

void c_simulation_view::observer_channel_set_waiting_on_backlog(e_network_message_type message_type, bool low_priority)
{
    if (m_channel_index != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2371, m_channel_manager!=NULL);
        m_channel_manager->channel_set_waiting_on_backlog(_network_channel_manager_owner_simulation, m_channel_index, message_type, low_priority);
    }
}

void c_simulation_view_synchronous_catchup_manager::initialize(c_simulation_view * view)
{
    reset_member_state();
    m_view = view;
}

void c_simulation_view_synchronous_catchup_manager::destroy(void)
{
    reset_member_state();
    m_view = NULL;
}

bool c_simulation_view_synchronous_catchup_manager::update(void)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(2403, m_view->is_synchronous());
    switch (m_state)
    {
    case _sending_simulation_updates:
        success = update_sending_simulation_updates();
        break;
    }
    return success;
}

bool c_simulation_view_synchronous_catchup_manager::handle_message(s_network_message_synchronous_join_catchup const * join_catchup)
{
    bool success = false;
    generate_event(_event_message, "networking:simulation:view: %s handling sync join catchup message %s %s [%d/%d]",
        m_view->get_view_description(),
        k_simulation_view_synchronous_catchup_message_type_strings[join_catchup->m_type],
        k_simulation_view_synchronous_catchup_message_source_strings[join_catchup->m_source],
        join_catchup->simulation_update_range.lower_bound,
        join_catchup->simulation_update_range.upper_bound);

    if (m_view->view_type() == _simulation_view_type_synchronous_to_remote_client)
    {
        success = handle_message_from_client(join_catchup);
    }
    else if (m_view->view_type() == _simulation_view_type_synchronous_to_remote_authority)
    {
        success = handle_message_from_host(join_catchup);
    }
    else
    {
        generate_event(_event_error, "networking:simulation:view: view type %d/%s can't handle catchup message", m_view->view_type(), m_view->get_view_description());
    }
    return success;
}

void c_simulation_view_synchronous_catchup_manager::request_simulation_update_history_range(void)
{
    assert_tag_debug_untracked_jul_11_2011(2448, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(2449, get_state() == _idle);
    assert_tag_debug_untracked_jul_11_2011(2450, !m_flags.test(_received_simulation_update_history_range_bit));
    assert_tag_debug_untracked_jul_11_2011(2451, !m_flags.test(_sent_simulation_update_history_range_bit));
    assert_tag_debug_untracked_jul_11_2011(2452, !m_flags.test(_ready_bit));

    generate_event(_event_message, "networking:simulation:view: sync catchup over %s requesting update history", m_view->get_view_description());

    {
        s_network_message_synchronous_join_catchup catchup_message;
        memset(&catchup_message, 0, sizeof(catchup_message));
        catchup_message.m_source = _network_message_synchronous_join_catchup_source_from_host;
        catchup_message.m_type = _network_message_synchronous_join_catchup_type_request_simulation_update_history_range;
        m_view->send_message(_network_message_type_synchronous_join_catchup, sizeof(catchup_message), &catchup_message, false, false);
        set_state(_waiting_for_simulation_update_history_range, NULL);
    }
}

void c_simulation_view_synchronous_catchup_manager::request_simulation_updates(s_simulation_update_range const * range)
{
    assert_tag_debug_untracked_jul_11_2011(2481, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(2482, get_state() == _idle);
    assert_tag_debug_untracked_jul_11_2011(2483, !m_flags.test(_received_expected_simulation_updates_bit));
    assert_tag_debug_untracked_jul_11_2011(2484, !m_flags.test(_ready_bit));
    assert_tag_debug_untracked_jul_11_2011(2485, range->valid());

    generate_event(_event_message, "networking:simulation:view: sync catchup over %s requesting simulation updates [%d - %d]", m_view->get_view_description(), range->lower_bound, range->upper_bound);

    {
        s_network_message_synchronous_join_catchup catchup_message;
        memset(&catchup_message, 0, sizeof(catchup_message));
        catchup_message.m_source = _network_message_synchronous_join_catchup_source_from_host;
        catchup_message.m_type = _network_message_synchronous_join_catchup_type_request_simulation_updates;
        catchup_message.simulation_update_range = *range;
        m_view->send_message(_network_message_type_synchronous_join_catchup, sizeof(catchup_message), &catchup_message, false, false);
        set_state(_receiving_simulation_updates, range);
    }
}

void c_simulation_view_synchronous_catchup_manager::send_simulation_updates(s_simulation_update_range const * range)
{
    assert_tag_debug_untracked_jul_11_2011(2517, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(2518, get_state() == _idle);
    assert_tag_debug_untracked_jul_11_2011(2519, !m_flags.test(_sent_requested_simulation_updates_bit));
    assert_tag_debug_untracked_jul_11_2011(2520, !m_flags.test(_ready_bit));
    assert_tag_debug_untracked_jul_11_2011(2521, range->valid());

    generate_event(_event_message, "networking:simulation:view: sync catchup over %s sending simulation updates [%d - %d]", m_view->get_view_description(), range->lower_bound, range->upper_bound);

    {
        s_network_message_synchronous_join_catchup catchup_message;
        memset(&catchup_message, 0, sizeof(catchup_message));
        catchup_message.m_source = _network_message_synchronous_join_catchup_source_from_host;
        catchup_message.m_type = _network_message_synchronous_join_catchup_type_notify_expected_simulation_updates;
        catchup_message.simulation_update_range = *range;
        m_view->send_message(_network_message_type_synchronous_join_catchup, sizeof(catchup_message), &catchup_message, false, false);
        set_state(_sending_simulation_updates, range);
    }
}

void c_simulation_view_synchronous_catchup_manager::reset_local_and_remote(void)
{
    reset_member_state();

    generate_event(_event_message, "networking:simulation:view: sync catchup over %s resetting local and remote state", m_view->get_view_description());

    {
        s_network_message_synchronous_join_catchup catchup_message;
        memset(&catchup_message, 0, sizeof(catchup_message));
        catchup_message.m_source = _network_message_synchronous_join_catchup_source_from_host;
        catchup_message.m_type = _network_message_synchronous_join_catchup_type_reset;
        m_view->send_message(_network_message_type_synchronous_join_catchup, sizeof(catchup_message), &catchup_message, false, false);
    }
}

void c_simulation_view_synchronous_catchup_manager::set_ready(bool ready)
{
    assert_tag_debug_untracked_jul_11_2011(2580, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    generate_event(_event_message, "networking:simulation:view: sync catchup over %s flagged as %s", m_view->get_view_description(), ready ? "READY" : "NOT READY");
    m_flags.set(_ready_bit, ready);
}

void c_simulation_view_synchronous_catchup_manager::set_simulation_updates_synchronized(bool synchronized)
{
    assert_tag_debug_untracked_jul_11_2011(2594, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    generate_event(_event_message, "networking:simulation:view: sync catchup over %s flagged as simulation updates %s", m_view->get_view_description(), synchronized ? "SYNCHRONIZED" : "NOT SYNCHRONIZED");
    m_flags.set(_simulation_updates_synchronized_bit, synchronized);
}

c_simulation_view_synchronous_catchup_manager::e_state c_simulation_view_synchronous_catchup_manager::get_state(void) const
{
    return m_state;
}

s_simulation_update_range const * c_simulation_view_synchronous_catchup_manager::get_remote_simulation_update_history_range(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2614, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    assert_tag_debug_untracked_jul_11_2011(2615, m_flags.test(_received_simulation_update_history_range_bit));
    return &m_remote_simulation_update_history_range;
}

bool c_simulation_view_synchronous_catchup_manager::sent_requested_simulation_updates(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2623, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    return m_flags.test(_sent_requested_simulation_updates_bit);
}

bool c_simulation_view_synchronous_catchup_manager::received_expected_simulation_updates(void) const
{
    return m_flags.test(_received_expected_simulation_updates_bit);
}

bool c_simulation_view_synchronous_catchup_manager::is_ready(void) const
{
    return m_flags.test(_ready_bit);
}

bool c_simulation_view_synchronous_catchup_manager::is_remote_simulation_update_history_range_available(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2643, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    return m_flags.test(_received_simulation_update_history_range_bit);
}

bool c_simulation_view_synchronous_catchup_manager::is_simulation_updates_synchronized(void) const
{
    assert_tag_debug_untracked_jul_11_2011(2651, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);
    return m_flags.test(_simulation_updates_synchronized_bit);
}

bool c_simulation_view_synchronous_catchup_manager::handle_message_from_host(s_network_message_synchronous_join_catchup const * join_catchup)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(2661, m_view);
    assert_tag_debug_untracked_jul_11_2011(2662, m_view->view_type() == _simulation_view_type_synchronous_to_remote_authority);

    if (join_catchup->m_source != _network_message_synchronous_join_catchup_source_from_host)
    {
        generate_event(_event_error, "networking:simulation:view: %s wrong catchup message source %s", m_view->get_view_description(), k_simulation_view_synchronous_catchup_message_source_strings[join_catchup->m_source]);
    }
    else if (join_catchup->m_type == _network_message_synchronous_join_catchup_type_reset)
    {
        reset_member_state();
        success = true;
    }
    else if (get_state() == _idle)
    {
        switch (join_catchup->m_type)
        {
        case _network_message_synchronous_join_catchup_type_request_simulation_update_history_range:
            send_simulation_update_history_range();
            success = true;
            break;
        case _network_message_synchronous_join_catchup_type_request_simulation_updates:
            set_state(_sending_simulation_updates, &join_catchup->simulation_update_range);
            success = true;
            break;
        case _network_message_synchronous_join_catchup_type_notify_expected_simulation_updates:
            set_state(_receiving_simulation_updates, &join_catchup->simulation_update_range);
            success = true;
            break;
        }
    }
    else if (get_state() == _receiving_simulation_updates)
    {
        switch (join_catchup->m_type)
        {
        case _network_message_synchronous_join_catchup_type_simulation_update:
            success = handle_simulation_update_message(join_catchup);
            break;
        }
    }
    return success;
}

bool c_simulation_view_synchronous_catchup_manager::handle_message_from_client(s_network_message_synchronous_join_catchup const * join_catchup)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(2717, m_view);
    assert_tag_debug_untracked_jul_11_2011(2718, m_view->view_type() == _simulation_view_type_synchronous_to_remote_client);

    if (join_catchup->m_source != _network_message_synchronous_join_catchup_source_from_client)
    {
        generate_event(_event_error, "networking:simulation:view: %s wrong catchup message source %s", m_view->get_view_description(), k_simulation_view_synchronous_catchup_message_source_strings[join_catchup->m_source]);
    }
    else if (get_state() == _waiting_for_simulation_update_history_range)
    {
        assert_tag_debug_untracked_jul_11_2011(2730, !m_flags.test(_received_simulation_update_history_range_bit));
        if (join_catchup->m_type == _network_message_synchronous_join_catchup_type_response_simulation_update_history_range)
        {
            m_remote_simulation_update_history_range = join_catchup->simulation_update_range;
            assert_tag_debug_untracked_jul_11_2011(2735, m_remote_simulation_update_history_range.valid());
            m_flags.set(_received_simulation_update_history_range_bit, true);
            set_state(_idle, NULL);
            success = true;
        }
    }
    else if (get_state() == _receiving_simulation_updates)
    {
        if (join_catchup->m_type == _network_message_synchronous_join_catchup_type_simulation_update)
        {
            handle_simulation_update_message(join_catchup);
            success = true;
        }
    }
    return success;
}

bool c_simulation_view_synchronous_catchup_manager::handle_simulation_update_message(s_network_message_synchronous_join_catchup const * join_catchup)
{
    bool success = false;
    assert_tag_debug_untracked_jul_11_2011(2759, !m_flags.test(_received_expected_simulation_updates_bit));
    assert_tag_debug_untracked_jul_11_2011(2760, m_state == _receiving_simulation_updates);
    assert_tag_debug_untracked_jul_11_2011(2761, m_working_simulation_update_range.valid());
    assert_tag_debug_untracked_jul_11_2011(2762, m_working_simulation_update_range.equal(&join_catchup->simulation_update_range));

    if (m_working_simulation_update_number == NONE)
    {
        m_working_simulation_update_number = m_working_simulation_update_range.lower_bound;
    }
    else
    {
        m_working_simulation_update_number++;
    }
    assert_tag_debug_untracked_jul_11_2011(2776, IN_RANGE_INCLUSIVE( m_working_simulation_update_number, m_working_simulation_update_range.lower_bound, m_working_simulation_update_range.upper_bound));
    assert_tag_debug_untracked_jul_11_2011(2778, m_working_simulation_update_number == join_catchup->simulation_update_number);

    {
        simulation_update simulation_update;
        c_bitstream bitstream(static_cast<unsigned char *>(join_catchup->m_buffer), join_catchup->m_encoded_size);
        bitstream.begin_reading();
        success = simulation_update_decode(&bitstream, &simulation_update, true);
        bitstream.finish_reading();

        if (!success)
        {
            generate_event(_event_critical, "networking:simulation:view: failed to decode simulation update %d for join catchup", join_catchup->simulation_update_number);
        }
        else
        {
            bool destroy_update = false;
            assert_tag_debug_untracked_jul_11_2011(2796, join_catchup->simulation_update_number == simulation_update.update_number);
            success = m_view->get_world()->handle_synchronous_join_catchup_synchronous_update(&simulation_update, &destroy_update);
            if (!success)
            {
                generate_event(_event_error, "networking:simulation:view: failed to handle join catchup simulation update, destroying it");
            }
            if (!success || destroy_update)
            {
                simulation_destroy_update(&simulation_update);
            }
        }
    }

    if (m_working_simulation_update_number == m_working_simulation_update_range.upper_bound)
    {
        m_flags.set(_received_expected_simulation_updates_bit, true);
        set_state(_idle, NULL);
    }
    return success;
}

bool s_simulation_update_range::equal(s_simulation_update_range const * other) const
{
    return lower_bound == other->lower_bound && upper_bound == other->upper_bound;
}

void c_simulation_view_synchronous_catchup_manager::reset_member_state(void)
{
    set_state(_idle, NULL);
    m_flags.clear();
    m_remote_simulation_update_history_range.initialize();
    m_working_simulation_update_range.initialize();
    m_working_simulation_update_number = NONE;
}

void c_simulation_view_synchronous_catchup_manager::set_state(e_state state, s_simulation_update_range const * optional_range)
{
    assert_tag_debug_untracked_jul_11_2011(2840, optional_range == NULL || optional_range->valid());

    if (state != m_state)
    {
        generate_event(_event_message, "networking:simulation:view: %s catchup manager changing state %s->%s [%d/%d]",
            m_view->get_view_description(),
            k_simulation_view_synchronous_catchup_manager_state_strings[m_state],
            k_simulation_view_synchronous_catchup_manager_state_strings[state],
            optional_range ? optional_range->lower_bound : NONE,
            optional_range ? optional_range->upper_bound : NONE);

        m_state = state;
        switch (state)
        {
        case _sending_simulation_updates:
            m_working_simulation_update_range = *optional_range;
            m_working_simulation_update_number = NONE;
            break;
        case _receiving_simulation_updates:
            m_working_simulation_update_range = *optional_range;
            m_working_simulation_update_number = NONE;
            break;
        default:
            m_working_simulation_update_range.initialize();
            m_working_simulation_update_number = NONE;
            break;
        }
    }
}

void c_simulation_view_synchronous_catchup_manager::send_simulation_update_history_range(void)
{
    s_network_message_synchronous_join_catchup catchup_message;
    assert_tag_debug_untracked_jul_11_2011(2878, !m_flags.test(_sent_simulation_update_history_range_bit));

    memset(&catchup_message, 0, sizeof(catchup_message));
    catchup_message.m_source = _network_message_synchronous_join_catchup_source_from_client;
    catchup_message.m_type = _network_message_synchronous_join_catchup_type_response_simulation_update_history_range;
    m_view->get_world()->get_simulation_update_history_range(&catchup_message.simulation_update_range);
    m_view->send_message(_network_message_type_synchronous_join_catchup, sizeof(catchup_message), &catchup_message, false, false);
    m_flags.set(_sent_simulation_update_history_range_bit, true);
}

bool c_simulation_view_synchronous_catchup_manager::update_sending_simulation_updates(void)
{
    bool success = true;
    assert_tag_debug_untracked_jul_11_2011(2903, m_working_simulation_update_range.valid());
    if (m_working_simulation_update_number != NONE)
    {
        assert_tag_debug_untracked_jul_11_2011(2910, IN_RANGE_INCLUSIVE( m_working_simulation_update_number, m_working_simulation_update_range.lower_bound, m_working_simulation_update_range.upper_bound));
    }

    if (!m_view->observer_channel_backlogged(_network_message_type_synchronous_join_catchup, false))
    {
        s_network_message_synchronous_join_catchup catchup_message;
        memset(&catchup_message, 0, sizeof(catchup_message));

        if (m_view->view_type() == _simulation_view_type_synchronous_to_remote_client)
        {
            catchup_message.m_source = _network_message_synchronous_join_catchup_source_from_host;
        }
        else if (m_view->view_type() == _simulation_view_type_synchronous_to_remote_authority)
        {
            catchup_message.m_source = _network_message_synchronous_join_catchup_source_from_client;
        }
        else
        {
            halt_tag_debug_untracked_jul_11_2011(2931, "unexpected view type");
        }
        catchup_message.m_type = _network_message_synchronous_join_catchup_type_simulation_update;

        long next_simulation_update_number = m_working_simulation_update_number == NONE ? m_working_simulation_update_range.lower_bound : m_working_simulation_update_number + 1;
        assert_tag_debug_untracked_jul_11_2011(2939, next_simulation_update_number <= m_working_simulation_update_range.upper_bound);

        s_simulation_update_history_element const * next_simulation_update_history_element = m_view->get_world()->get_simulation_update_history_element(next_simulation_update_number);
        if (next_simulation_update_history_element == NULL)
        {
            generate_event(_event_error, "networking:simulation:view: %s catchup manager failed to get simulation update %d to send", m_view->get_view_description(), next_simulation_update_number);
            success = false;
        }
        else
        {
            assert_tag_debug_untracked_jul_11_2011(2954, next_simulation_update_history_element->update_number == next_simulation_update_number);
            catchup_message.simulation_update_range = m_working_simulation_update_range;
            catchup_message.simulation_update_number = next_simulation_update_number;
            catchup_message.m_encoded_size = next_simulation_update_history_element->encoded_size;
            catchup_message.m_buffer = network_heap_allocate_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2967, 13, next_simulation_update_history_element->encoded_size);
            if (catchup_message.m_buffer == NULL)
            {
                generate_event(_event_critical, "networking:simulation:view: failed to allocate for catchup %d", next_simulation_update_history_element->encoded_size);
            }
            else
            {
                memcpy(catchup_message.m_buffer, next_simulation_update_history_element->encoded_update, next_simulation_update_history_element->encoded_size);
                m_view->send_message(_network_message_type_synchronous_join_catchup, sizeof(catchup_message), &catchup_message, false, false);
                m_working_simulation_update_number = next_simulation_update_number;
                if (m_working_simulation_update_number == m_working_simulation_update_range.upper_bound)
                {
                    m_flags.set(_sent_requested_simulation_updates_bit, true);
                    set_state(_idle, NULL);
                }
                network_heap_free_block(__FILE_TAG_DEBUG_UNTRACKED_JUL_11_2011__, 2999, 13, catchup_message.m_buffer);
            }
        }
    }
    return success;
}

char const * c_simulation_view::get_death_reason_string(long death_reason)
{
    char const * reason_string = "<unknown>";
    if (death_reason >= 0 && death_reason < k_simulation_view_reason_count)
    {
        reason_string = g_simulation_view_reason_strings[death_reason];
    }
    return reason_string;
}

char const * c_simulation_view::get_type_string(long view_type)
{
    char const * type_string = "<unknown>";
    switch (view_type)
    {
    case _simulation_view_type_none:
        type_string = "none";
        break;
    case _simulation_view_type_synchronous_to_remote_authority:
        type_string = "sync-to-server";
        break;
    case _simulation_view_type_synchronous_to_remote_client:
        type_string = "sync-to-client";
        break;
    case _simulation_view_type_distributed_to_remote_authority:
        type_string = "dist-to-server";
        break;
    case _simulation_view_type_distributed_to_remote_client:
        type_string = "dist-to-client";
        break;
    }
    return type_string;
}

/* ---------- private code */
