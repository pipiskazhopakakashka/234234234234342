#pragma once
#include <cstdint>

struct offsetiki {
    uintptr_t basenetworkable;
    uintptr_t localplayer;
    uintptr_t maincamera;
    uintptr_t tod_sky;
    
    uintptr_t health;
    uintptr_t displayname;
    uintptr_t userid;
    uintptr_t teamid;
    uintptr_t playerflags;
    uintptr_t modelstate;
    uintptr_t lifestate;
    uintptr_t playermodel;
    uintptr_t playereyes;
    uintptr_t playerinventory;
    uintptr_t movement;
    
    uintptr_t container_main;
    uintptr_t container_belt;
    uintptr_t container_wear;
    uintptr_t item_list;
    uintptr_t item_uid;
    uintptr_t item_amount;
    uintptr_t item_info;
    uintptr_t held_entity;
    
    uintptr_t base_projectile;
    uintptr_t recoil_properties;
    uintptr_t successive_shot_delay;
    uintptr_t base_spread;
    uintptr_t spread_cone;
    uintptr_t projectile_velocity_scale;
    uintptr_t recoil_yaw_min;
    uintptr_t recoil_yaw_max;
    uintptr_t recoil_pitch_min;
    uintptr_t recoil_pitch_max;
    
    uintptr_t admin_flag;
    uintptr_t flyhack_distance;
    uintptr_t gravity_multiplier;
    uintptr_t jump_time;
    uintptr_t land_time;
    uintptr_t ground_angle;
    uintptr_t fov;
    
    uintptr_t position;
    uintptr_t velocity;
    uintptr_t is_npc;
    uintptr_t is_visible;
    uintptr_t bonetransforms;
    
    uintptr_t item_definition;
    uintptr_t item_name;
    uintptr_t item_shortname;
    uintptr_t weapon_repeat_delay;
    uintptr_t weapon_automatic;
};

extern offsetiki g_offsets;
