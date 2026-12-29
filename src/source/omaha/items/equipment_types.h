#pragma once
#ifndef __EQUIPMENT_TYPES_H__
#define __EQUIPMENT_TYPES_H__

/* ---------- headers */

/* ---------- constants */

enum e_equipment_type
{
    _equipment_type_daddy = 11,
    _equipment_type_multiplayer_powerup = 0,
    _equipment_type_spawner = 1,
    _equipment_type_proximity_mine = 2,
    _equipment_type_motion_tracker_noise = 3,
    _equipment_type_showme = 4,
    _equipment_type_invincibility_mode = 5,
    _equipment_type_treeoflife = 6,
    _equipment_type_shapeshifter = 7,
    _equipment_type_player_trait_field = 8,
    _equipment_type_ai_trait_field = 9,
    _equipment_type_repulsor_field = 10,
    _equipment_type_laser_designation = 12
    ,
    _equipment_type_super_jump = 13,
    _equipment_type_ammo_pack = 14,
    _equipment_type_power_fist = 15,
    _equipment_type_health_pack = 16,
    _equipment_type_jet_pack = 17,
    _equipment_type_hologram = 18,
    _equipment_type_special_weapon = 19,
    _equipment_type_special_move = 20,
    _equipment_type_engineer_shields = 21,
    _equipment_type_sprint = 22,
    k_equipment_type_count = 23
};

/* ---------- definitions */

union real_point3d;
union vector3d;

class c_equipment_type
{
public:
    virtual void equipment_new(long equipment_index) const;
    virtual void create_children(long equipment_index) const;
    virtual bool can_activate(long equipment_index) const;
    virtual bool compute_function_value(long equipment_index, long function_name, long object_index, float * value, bool * deterministic, bool * valid) const;
    virtual void activate_local_predicted(long equipment_index) const;
    virtual void deactivate_local_predicted(long equipment_index) const;
    virtual void activate_local_authoritative(long equipment_index) const;
    virtual void deactivate_local_authoritative(long equipment_index) const;
    virtual void handle_activation_request(long equipment_index) const;
    virtual void handle_deactivation_request(long equipment_index) const;
    virtual void apply_activation_message_remote(long equipment_index) const;
    virtual void apply_deactivation_message_remote(long equipment_index) const;
    virtual void apply_activation_message_local(long equipment_index) const;
    virtual void apply_deactivation_message_local(long equipment_index) const;
    virtual bool update(long equipment_index) const;
    virtual void notify_child_took_shield_damage(long equipment_index) const;
    virtual bool can_be_thrown(long equipment_index) const;
    virtual void handle_client_key_frame_request(long equipment_index) const;
};

class c_equipment_type_authoritative : public c_equipment_type
{
public:
    virtual void activate_local_predicted(long equipment_index) const;
    virtual void activate_local_authoritative(long equipment_index) const;
    virtual void handle_activation_request(long equipment_index) const;
    virtual void apply_activation_message_remote(long equipment_index) const;
    virtual void apply_activation_message_local(long equipment_index) const;
    virtual void deactivate_local_predicted(long equipment_index) const;
    virtual void deactivate_local_authoritative(long equipment_index) const;
    virtual void handle_deactivation_request(long equipment_index) const;
    virtual void apply_deactivation_message_remote(long equipment_index) const;
    virtual void apply_deactivation_message_local(long equipment_index) const;
protected:
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
};

class c_equipment_type_predicted : public c_equipment_type
{
public:
    virtual void activate_local_predicted(long equipment_index) const;
    virtual void deactivate_local_predicted(long equipment_index) const;
    virtual void activate_local_authoritative(long equipment_index) const;
    virtual void deactivate_local_authoritative(long equipment_index) const;
    virtual void handle_activation_request(long equipment_index) const;
    virtual void handle_deactivation_request(long equipment_index) const;
    virtual void apply_activation_message_remote(long equipment_index) const;
    virtual void apply_deactivation_message_remote(long equipment_index) const;
    virtual void apply_activation_message_local(long equipment_index) const;
    virtual void apply_deactivation_message_local(long equipment_index) const;
protected:
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
};

class c_equipment_type_fire_and_forget : public c_equipment_type
{
public:
    virtual void activate_local_authoritative(long equipment_index) const;
    virtual void deactivate_local_authoritative(long equipment_index) const;
    virtual void handle_activation_request(long equipment_index) const;
    virtual void handle_deactivation_request(long equipment_index) const;
    virtual void activate_local_predicted(long equipment_index) const;
    virtual void deactivate_local_predicted(long equipment_index) const;
protected:
    void request_activation_change(long equipment_index, bool active) const;
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
};

class c_equipment_type_multiplayer_powerup : public c_equipment_type
{
};

class c_equipment_type_spawner : public c_equipment_type
{
public:
    virtual bool update(long equipment_index) const;
    virtual void handle_client_key_frame_request(long equipment_index) const;
    virtual void activate_local_predicted(long equipment_index) const;
    virtual void activate_local_authoritative(long equipment_index) const;
protected:
    void activate(long equipment_index) const;
private:
    void spawn_equipment(long equipment_index) const;
};

class c_equipment_type_engineer_shields : public c_equipment_type_fire_and_forget
{
protected:
    virtual void activate(long equipment_index) const;
};

class c_equipment_type_proximity_mine : public c_equipment_type
{
public:
    virtual bool compute_function_value(long equipment_index, long function_name, long object_index, float * value, bool * deterministic, bool * valid) const;
    virtual bool update(long equipment_index) const;
};

class c_equipment_type_motion_tracker_noise : public c_equipment_type
{
public:
    virtual bool update(long equipment_index) const;
};

class c_equipment_type_invincibility_mode : public c_equipment_type_authoritative
{
public:
    virtual bool update(long equipment_index) const;
    virtual void deactivate_local_predicted(long equipment_index) const;
    virtual void deactivate_local_authoritative(long equipment_index) const;
    virtual void handle_deactivation_request(long equipment_index) const;
    virtual void apply_deactivation_message_remote(long equipment_index) const;
    virtual void apply_deactivation_message_local(long equipment_index) const;
protected:
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
private:
    void play_threshold_effects(long equipment_index) const;
    void put_unit_in_armor_lock(long equipment_index) const;
    void detach_projectiles_recursive(long object_index, real_point3d const * origin) const;
};

class c_equipment_type_treeoflife : public c_equipment_type
{
public:
    virtual void equipment_new(long equipment_index) const;
    virtual bool update(long equipment_index) const;
};

class c_equipment_type_shapeshifter : public c_equipment_type_predicted
{
protected:
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
};

class c_equipment_type_repulsor_field : public c_equipment_type
{
public:
    virtual bool update(long equipment_index) const;
};

class c_equipment_type_daddy : public c_equipment_type
{
public:
    virtual void create_children(long equipment_index) const;
    virtual bool update(long equipment_index) const;
private:
    void update_child_visibility(long equipment_index) const;
};

class c_equipment_type_super_jump : public c_equipment_type_predicted
{
protected:
    virtual void deactivate(long equipment_index) const;
};

class c_equipment_type_ammo_pack : public c_equipment_type_predicted
{
public:
    virtual void activate(long equipment_index) const;
private:
    void give_ammo_to_weapon(long equipment_index, long weapon_index) const;
};

class c_equipment_type_health_pack : public c_equipment_type_authoritative
{
protected:
    virtual bool update(long equipment_index) const;
};

class c_equipment_type_jet_pack : public c_equipment_type_predicted
{
protected:
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
    virtual bool update(long equipment_index) const;
};

class c_equipment_type_hologram : public c_equipment_type_fire_and_forget
{
protected:
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
};

class c_equipment_type_special_weapon : public c_equipment_type_fire_and_forget
{
public:
    virtual bool update(long equipment_index) const;
protected:
    virtual void activate(long equipment_index) const;
    virtual void deactivate(long equipment_index) const;
};

class c_equipment_type_special_move : public c_equipment_type_predicted
{
protected:
    virtual bool can_activate(long equipment_index) const;
    virtual void activate(long equipment_index) const;
private:
    long get_direction_index(vector3d const * forward, vector3d const * direction, vector3d * move_direction) const;
};

class c_equipment_type_sprint : public c_equipment_type
{
protected:
    virtual bool can_activate(long equipment_index) const;
};

/* ---------- prototypes */

extern bool equipment_definition_has_type(long equipment_definition_index, e_equipment_type type);

extern long equipment_effect_new_on_object(long equipment_index, long effect_definition_index, float velocity);
extern float equipment_get_energy_burned(long equipment_index);
extern long equipment_get_warmup_ticks(long equipment_index);
extern void engineer_shields_activate(long damage_section_name, struct s_location * location, real_point3d * position, float radius, long owner_index, bool include_owner);
extern void apply_repulsor_field(long object_type_mask, real_point3d const * center, s_location const * location, float radius, float strength, long owner_object_index);
extern long weapon_try_and_get_definition_index(long weapon_index);
extern void delete_old_hologram(long equipment_index);

/* ---------- globals */

extern c_equipment_type * g_equipment_type_multiplayer_powerup;
extern c_equipment_type * g_equipment_type_spawner;
extern c_equipment_type * g_equipment_type_engineer_shields;
extern c_equipment_type * g_equipment_type_proximity_mine;
extern c_equipment_type * g_equipment_type_motion_tracker_noise;
extern c_equipment_type * g_equipment_type_showme;
extern c_equipment_type * g_equipment_type_invincibility_mode;
extern c_equipment_type * g_equipment_type_treeoflife;
extern c_equipment_type * g_equipment_type_shapeshifter;
extern c_equipment_type * g_equipment_type_player_trait_field;
extern c_equipment_type * g_equipment_type_ai_trait_field;
extern c_equipment_type * g_equipment_type_repulsor_field;
extern c_equipment_type * g_equipment_type_daddy;
extern c_equipment_type * g_equipment_type_laser_designation;
extern c_equipment_type * g_equipment_type_super_jump;
extern c_equipment_type * g_equipment_type_ammo_pack;
extern c_equipment_type * g_equipment_type_power_fist;
extern c_equipment_type * g_equipment_type_health_pack;
extern c_equipment_type * g_equipment_type_jet_pack;
extern c_equipment_type * g_equipment_type_hologram;
extern c_equipment_type * g_equipment_type_special_weapon;
extern c_equipment_type * g_equipment_type_special_move;
extern c_equipment_type * g_equipment_type_sprint;
extern c_equipment_type * g_equipment_types[];

/* ---------- public code */

#endif // __EQUIPMENT_TYPES_H__

