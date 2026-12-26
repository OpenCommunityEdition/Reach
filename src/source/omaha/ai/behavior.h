#pragma once
#ifndef __BEHAVIOR_H__
#define __BEHAVIOR_H__

/* ---------- headers */

/* ---------- constants */

enum e_behavior_type
{
    _null_behavior = 2,
    _null_discrete_behavior = 3,
    _interruptable_control_behavior = 4,
    _presearch_behavior = 52,
    _enter_vehicle_behavior = 101,
    _bugger_group_uncover_behavior = 140,
    _go_to_behavior = 173,
    _activity_behavior = 175,
    _posture_behavior = 176,
    _activity_default_behavior = 177,
    _cure_isolation_behavior = 181,
    _arrange_sync_action_behavior = 184,
    k_behavior_count = 185,
};

/* ---------- definitions */

struct behavior_info
{
    unsigned char pad_00[0x08];
    bool default_enabled;
    unsigned char pad_09[0x10 - 0x09];
};

class c_behavior_state
{
public:
    unsigned char m_data[0x28];
};

struct actor_datum;
struct s_behavior_input;
struct s_behavior_arguments;

class Behavior
{
protected:
    unsigned char m_data[0x44];
};

class Primitive_behavior : public Behavior
{
public:
    Primitive_behavior(short type, long flags,
        short (*get_desire)(long, s_behavior_input const *, s_behavior_arguments const *),
        short (*next)(long, c_behavior_state *, c_behavior_state *),
        bool (*activate)(long, c_behavior_state *),
        void (*deactivate)(long, c_behavior_state *), short parent,
        bool (*check)(long, c_behavior_state *),
        void (*update)(long, c_behavior_state *),
        void (*initialize)(c_behavior_state *));

private:
    bool (*m_check)(long, c_behavior_state *);
    void (*m_update)(long, c_behavior_state *);
};

/* ---------- prototypes */

extern c_behavior_state * actor_behavior_state_get(actor_datum const * actor, short layer);

extern bool actor_executing(long actor_index, short behavior_index);
extern short actor_executing_layer(long actor_index, short behavior_index);
extern bool behavior_change(long actor_index, short layer_index, short behavior_index, c_behavior_state * state);

/* ---------- globals */

extern behavior_info global_behavior_info[];
extern char const * behavior_names[];

/* ---------- public code */

#endif // __BEHAVIOR_H__
